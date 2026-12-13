/*==================================================================================================
* Project : RTD AUTOSAR 4.9
* Platform : CORTEXM
* Peripheral : S32K3XX
* Dependencies : none
*
* Autosar Version : 4.9.0
* Autosar Revision : ASR_REL_4_9_REV_0000
* Autosar Conf.Variant :
* SW Version : 7.0.1
* Build Version : S32K3_RTD_7_0_1_D2602_ASR_REL_4_9_REV_0000_20260206
*
* Copyright 2020 - 2026 NXP
*
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

/**
*   @file main.c
*
*   @addtogroup main_module main module documentation
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

#include "Mcal.h"
#include "general_init.h"
#include "pwm_led.h"
#include "adc_sensor.h"
#include "uart_comm.h"

int main(void)
{
    General_Init();
    PwmLed_Init();
    AdcSensor_Init();
    UartComm_Init();

    SensorData_t sensorData;

    while (1)
    {
        if (pwmTick100Hz == TRUE)
        {
            pwmTick100Hz = FALSE;

            AdcSensor_ReadAndFilter(&sensorData);
            PwmLed_SetBrightness(sensorData.currentOffset, sensorData.activeRange);
            UartComm_SendSensorData(&sensorData);
        }
    }
}

#ifdef __cplusplus
}
#endif


/** @} */
