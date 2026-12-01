/*
 * l9965t_test.c
 *
 *  Created on: Nov 30, 2026
 *      Author: quikc
 */



#include "l9965t_test.h"
#include "l9965t_wrapper.h"

void L9965T_RunTest(void)
{
    HAL_StatusTypeDef status;

    status = L9965T_Init();

    if (status != HAL_OK)
    {
        Error_Handler();
    }

    status = L9965T_TestConnection();

    if (status != HAL_OK)
    {
        Error_Handler();
    }

    while (1)
    {
        HAL_Delay(1000);
    }
}
