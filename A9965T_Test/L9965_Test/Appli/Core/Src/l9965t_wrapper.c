
#include "l9965t_wrapper.h"
#include "main.h"
#include <stdint.h>

/* Change hspi5 if you configure a different SPI peripheral */
extern SPI_HandleTypeDef hspi5;

/* SPI timeout */
#define L9965T_SPI_TIMEOUT 100

/* Initialize communication */
HAL_StatusTypeDef L9965T_Init(void)
{
    if (HAL_SPI_GetState(&hspi5) != HAL_SPI_STATE_READY)
    {
        return HAL_BUSY;
    }

    return HAL_OK;
}

/* Transmit data */
HAL_StatusTypeDef L9965T_Transmit(uint8_t *data, uint16_t size)
{
    return HAL_SPI_Transmit(
        &hspi5,
        data,
        size,
        L9965T_SPI_TIMEOUT
    );
}

/* Receive data */
HAL_StatusTypeDef L9965T_Receive(uint8_t *data, uint16_t size)
{
    return HAL_SPI_Receive(
        &hspi5,
        data,
        size,
        L9965T_SPI_TIMEOUT
    );
}

/* Transmit and receive data simultaneously */
HAL_StatusTypeDef L9965T_TransmitReceive(
    uint8_t *txData,
    uint8_t *rxData,
    uint16_t size)
{
    return HAL_SPI_TransmitReceive(
        &hspi5,
        txData,
        rxData,
        size,
        L9965T_SPI_TIMEOUT
    );
}

/* Reset the device
   GPIO reset pin must be configured separately */
HAL_StatusTypeDef L9965T_Reset(void)
{
    return HAL_OK;
}

/* Register operations are not implemented yet.
   The actual L9965T communication protocol is required. */
HAL_StatusTypeDef L9965T_ReadRegister(
    uint16_t address,
    uint32_t *data)
{
    (void)address;
    (void)data;

    return HAL_ERROR;
}

HAL_StatusTypeDef L9965T_WriteRegister(
    uint16_t address,
    uint32_t data)
{
    (void)address;
    (void)data;

    return HAL_ERROR;
}

/* Basic SPI peripheral test */
HAL_StatusTypeDef L9965T_TestConnection(void)
{
    if (HAL_SPI_GetState(&hspi5) != HAL_SPI_STATE_READY)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}
