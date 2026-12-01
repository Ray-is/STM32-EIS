
#ifndef L9965T_WRAPPER_H
#define L9965T_WRAPPER_H

#include "main.h"
#include <stdint.h>

HAL_StatusTypeDef L9965T_Init(void);
HAL_StatusTypeDef L9965T_Reset(void);

HAL_StatusTypeDef L9965T_Transmit(uint8_t *data, uint16_t size);
HAL_StatusTypeDef L9965T_Receive(uint8_t *data, uint16_t size);

HAL_StatusTypeDef L9965T_TransmitReceive(
    uint8_t *txData,
    uint8_t *rxData,
    uint16_t size);

HAL_StatusTypeDef L9965T_ReadRegister(uint16_t address, uint32_t *data);
HAL_StatusTypeDef L9965T_WriteRegister(uint16_t address, uint32_t data);

HAL_StatusTypeDef L9965T_TestConnection(void);

#endif
