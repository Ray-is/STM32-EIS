/*
 * L9965C / EVL9965C-L 40-bit SPI Frame Packer & CRC-6 Test Sketch
 *
 * Hardware setup (see UM3668 & L9965C Datasheet DS15109):
 *   - Move solder jumpers J_NCS0, J_SDI, J_SDO, J_SCLK from 2-3 to 1-2.
 *   - Set J_VIO to 1-2 (5V from V5V) for a 5V Arduino, or 2-3 (VCC_MICRO) for 3.3V/5V.
 *   - Power C_BATT (BATT_PLUS / GND) with 6V - 18V.
 *   - Connect CONN_GPIO:
 *       Pin 2 (NCS_SLAVE)  -> Arduino D10 (CS)
 *       Pin 3 (SDI_SLAVE)  -> Arduino D11 (MOSI)
 *       Pin 4 (SDO_SLAVE)  -> Arduino D12 (MISO)
 *       Pin 5 (SCLK_SLAVE) -> Arduino D13 (SCK)
 *       Pin 10 (DGND)      -> Arduino GND
 *
 * Register addresses:
 *   Per DS15109 Section 7, exact register hex addresses are provided in ST's
 *   STSW-L9965FW firmware package. Replace the TODO values below before
 *   uncommenting ENABLE_REGISTER_DEMO.
 */

#include <SPI.h>

// Uncomment once you fill in the exact register addresses from STSW-L9965FW:
// #define ENABLE_REGISTER_DEMO

static const uint8_t PIN_CS = 10;

// TODO: Replace with exact 7-bit register addresses from STSW-L9965FW
static const uint8_t REG_SPECIAL_KEY   = 0x00;
static const uint8_t REG_VIF_ID_CFG    = 0x00;
static const uint8_t REG_DEV_GEN_CFG_1 = 0x00;
static const uint8_t REG_AIN_CMD_CFG   = 0x00;
static const uint8_t REG_AIN_MEAS      = 0x00;
static const uint8_t REG_CHIPID        = 0x00; // NAME_ID = 0x1C for L9965C

// SPI Mode 1 (CPOL = 0, CPHA = 1), max 2 MHz (using 1 MHz for clean margin)
SPISettings l9965cSpiSettings(1000000, MSBFIRST, SPI_MODE1);

struct L9965CResponse {
  uint8_t  pa;
  uint8_t  compressed;
  uint8_t  dev_id;
  uint8_t  addr_fb;
  uint8_t  fault;
  uint32_t data18;
  uint8_t  crc;
  bool     crc_ok;
};

/*
 * Compute 6-bit CRC over the upper 34 bits (bits 39..6) of a 40-bit frame.
 * Polynomial: x^6 + x^5 + x^2 + x + 1 -> 0x27 (omitting x^6 term)
 * Seed: 0x38 (DS15109 Table 67)
 */
uint8_t l9965c_crc6(uint64_t frame_40bit) {
  uint8_t crc = 0x38;
  // Feed bits 39 down to 6 (34 bits total), MSB first
  for (int8_t bit = 39; bit >= 6; bit--) {
    uint8_t in_bit = (uint8_t)((frame_40bit >> bit) & 0x01ULL);
    uint8_t msb    = (crc >> 5) & 0x01U;
    crc = (uint8_t)((crc << 1) & 0x3FU);
    if (msb ^ in_bit) {
      crc ^= 0x27U;
    }
  }
  return crc & 0x3FU;
}

/*
 * Pack a 40-bit MOSI frame (DS15109 Table 60):
 *   [39]    PA = 1 (Command from MCU)
 *   [38]    RW (0 = Read, 1 = Write)
 *   [37:32] DEV_ID (6 bits, 0x00 = global broadcast)
 *   [31:25] Address (7 bits)
 *   [24]    RSVD = 0
 *   [23:6]  Data write (18 bits)
 *   [5:0]   CRC (6 bits)
 */
uint64_t l9965c_pack_frame(bool write_op, uint8_t dev_id, uint8_t addr, uint32_t data18) {
  uint64_t frame = 0;
  frame |= (1ULL << 39);                                  // PA = 1
  frame |= ((uint64_t)(write_op ? 1 : 0) << 38);          // RW
  frame |= ((uint64_t)(dev_id & 0x3FU) << 32);            // DEV_ID
  frame |= ((uint64_t)(addr & 0x7FU) << 25);              // Address
  // Bit 24 (RSVD) = 0
  frame |= ((uint64_t)(data18 & 0x3FFFFUL) << 6);         // 18-bit Data

  uint8_t crc = l9965c_crc6(frame);
  frame |= (uint64_t)crc;                                 // 6-bit CRC
  return frame;
}

L9965CResponse l9965c_unpack_frame(uint64_t miso) {
  L9965CResponse r;
  r.pa         = (uint8_t)((miso >> 39) & 0x01ULL);
  r.compressed = (uint8_t)((miso >> 38) & 0x01ULL);
  r.dev_id     = (uint8_t)((miso >> 32) & 0x3FULL);
  r.addr_fb    = (uint8_t)((miso >> 25) & 0x7FULL);
  r.fault      = (uint8_t)((miso >> 24) & 0x01ULL);
  r.data18     = (uint32_t)((miso >> 6) & 0x3FFFFULL);
  r.crc        = (uint8_t)(miso & 0x3FULL);
  r.crc_ok     = (l9965c_crc6(miso) == r.crc);
  return r;
}

/*
 * Shift out a 40-bit MOSI frame (5 bytes, MSB first) and capture 40-bit MISO.
 * Enforces DS15109 Table 55 timings: t_CLK_LEAD >= 200ns, t_CLK_LAG >= 200ns,
 * T_NO_DATA >= 8.25us.
 */
uint64_t l9965c_transfer(uint64_t mosi_frame) {
  uint64_t miso_frame = 0;

  SPI.beginTransaction(l9965cSpiSettings);
  digitalWrite(PIN_CS, LOW);
  delayMicroseconds(1); // t_CLK_LEAD >= 200 ns

  for (int8_t byte_idx = 4; byte_idx >= 0; byte_idx--) {
    uint8_t tx_byte = (uint8_t)((mosi_frame >> (byte_idx * 8)) & 0xFFULL);
    uint8_t rx_byte = SPI.transfer(tx_byte);
    miso_frame = (miso_frame << 8) | rx_byte;
  }

  delayMicroseconds(1); // t_CLK_LAG >= 200 ns
  digitalWrite(PIN_CS, HIGH);
  SPI.endTransaction();

  delayMicroseconds(10); // T_NO_DATA >= 8.25 us
  return miso_frame;
}

void print_hex40(uint64_t val) {
  Serial.print("0x");
  for (int8_t i = 36; i >= 0; i -= 4) {
    Serial.print((uint8_t)((val >> i) & 0xFULL), HEX);
  }
}

void print_response(const L9965CResponse &r, uint64_t raw) {
  Serial.print("MISO=");
  print_hex40(raw);
  Serial.print(" | PA="); Serial.print(r.pa);
  Serial.print(" DEV="); Serial.print(r.dev_id);
  Serial.print(" ADDR=0x"); Serial.print(r.addr_fb, HEX);
  Serial.print(" FLT="); Serial.print(r.fault);
  Serial.print(" DATA=0x"); Serial.print(r.data18, HEX);
  Serial.print(" CRC_OK="); Serial.println(r.crc_ok ? "YES" : "NO");

  // Check for SPI Error Frame (DS15109 Table 65: DEV_ID=0, Address feedback=0x7F)
  if (r.dev_id == 0 && r.addr_fb == 0x7F) {
    Serial.print("  [SPI ERROR FRAME] Flags:");
    if (r.data18 & (1UL << 4)) Serial.print(" WRONG_VIF_ID");
    if (r.data18 & (1UL << 3)) Serial.print(" WRONG_ADDR");
    if (r.data18 & (1UL << 2)) Serial.print(" LONG_FRAME");
    if (r.data18 & (1UL << 1)) Serial.print(" SHORT_FRAME");
    if (r.data18 & (1UL << 0)) Serial.print(" CRC_ERROR");
    Serial.println();
  }
}

uint64_t l9965c_write(uint8_t dev_id, uint8_t addr, uint32_t data18) {
  uint64_t mosi = l9965c_pack_frame(true, dev_id, addr, data18);
  return l9965c_transfer(mosi);
}

uint64_t l9965c_read(uint8_t dev_id, uint8_t addr) {
  uint64_t mosi = l9965c_pack_frame(false, dev_id, addr, 0);
  return l9965c_transfer(mosi);
}

void l9965c_wakeup() {
  // DS15109 Section 5.13.5.3: 40 clock pulses with CS low wakes the device.
  // Use a READ command to avoid accidental writes if already awake.
  l9965c_read(0x00, REG_CHIPID);
  delay(2); // T_SPI_WAKEUP <= 2 ms (Table 71)
}

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }

  pinMode(PIN_CS, OUTPUT);
  digitalWrite(PIN_CS, HIGH);
  SPI.begin();

  Serial.println("L9965C 40-bit SPI + CRC-6 Test");

  // Verify CRC-6 packer output before talking to hardware
  uint64_t test_frame = l9965c_pack_frame(false, 0x00, REG_CHIPID, 0x00000);
  Serial.print("Sample packed MOSI frame: ");
  print_hex40(test_frame);
  Serial.println();

  // Wake up L9965C from DEEP SLEEP
  l9965c_wakeup();

#ifdef ENABLE_REGISTER_DEMO
  // 1. Unlock protected registers (DS15109 Procedure 11: 0x55 then 0x33)
  l9965c_write(0x00, REG_SPECIAL_KEY, 0x55);
  l9965c_write(0x00, REG_SPECIAL_KEY, 0x33);

  // 2. Assign VIF_ID = 1 via global broadcast (DEV_ID = 0x00) before 2s timeout
  l9965c_write(0x00, REG_VIF_ID_CFG, 0x01);

  // 3. Re-lock configuration (0xAA)
  l9965c_write(0x00, REG_SPECIAL_KEY, 0xAA);

  // 4. Read CHIPID (out-of-frame: reply arrives on the following SPI transfer)
  l9965c_read(0x01, REG_CHIPID);
  uint64_t raw = l9965c_read(0x01, REG_CHIPID);
  print_response(l9965c_unpack_frame(raw), raw);
#else
  Serial.println("Hardware wakeup frame sent. Define ENABLE_REGISTER_DEMO with");
  Serial.println("STSW-L9965FW register addresses to run full AINx readout.");
#endif
}

void loop() {
#ifdef ENABLE_REGISTER_DEMO
  // Example: Trigger single-ended AIN0 vs AGND (AMUXP=0000, AMUXN=1101, ABS_RATIO=1, VCONV=1)
  // Check exact bit positions for AIN_CMD_CFG in STSW-L9965FW before running.
  l9965c_read(0x01, REG_AIN_MEAS);
  uint64_t raw = l9965c_read(0x01, REG_AIN_MEAS);
  L9965CResponse resp = l9965c_unpack_frame(raw);
  print_response(resp, raw);

  // 16-bit signed/unsigned conversion at 198.4 uV/LSB (Table 43, ABS_RATIO = 1)
  int16_t adc_raw = (int16_t)(resp.data18 & 0xFFFFU);
  float volts = adc_raw * 0.0001984f;
  Serial.print("AIN Voltage (V): ");
  Serial.println(volts, 4);
#endif
  delay(1000);
}
