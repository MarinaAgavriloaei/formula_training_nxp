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

/* Including necessary configuration files. */
#include "Mcal.h"
#include "Mcu.h"
#include "Port.h"
#include "Platform.h"
#include "Pwm.h"
#include "CDD_Mcl.h"
#include "Adc.h"
#include "CDD_Uart.h"
#include "Bctu_Ip.h"

volatile uint8 SENSOR_MIN_PERCENT = 10U;//0.5V
volatile uint8 SENSOR_MAX_PERCENT = 90U;//4.5V

#define AVG_WINDOW_SHIFT     (3U)
#define AVG_WINDOW_SIZE      (1U << AVG_WINDOW_SHIFT)
#define UART_HYSTERESIS      (2U)

uint8 UartMsg[80];
volatile boolean pwmTick100Hz = FALSE;
void Pwm_Notification_Ch0(void)
{
	/* Functie ceruta de AUTOSAR cand PwmNotificationSupported e activ*/
	/* Activeaza flag-ul eMIOS pentru trigger-ul BCTU la 100 Hz */
	pwmTick100Hz = TRUE;
}

static uint16 AppendUint(uint8 *buf, uint16 index, uint32 val)
{
	uint8 temp[10];
	uint8 count=0;
	if(val==0U)
	{
		buf[index++] = '0';
		return index;
	}
	while(val > 0U)
	{
		temp[count++] = (uint8)('0' + (val%10U));
		val /=10U;
	}
	while(count > 0U)
	{
		buf[index++] = temp[--count];
	}
	return index;
}

static uint16 AppendText(uint8 *buf, uint16 index, const char *str)
{
	while(*str != '\0')
	{
		buf[index++]= (uint8)(*str++);
	}
	return index;
}


/* User includes */

/*!
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
*/
int main(void)
{
	/* Initialize the Mcu driver */
	Mcu_Init(NULL_PTR);

	/* Initialize the clock tree and apply PLL as system clock */
	Mcu_InitClock(McuClockSettingConfig_0);
	while (Mcu_GetPllStatus() != MCU_PLL_LOCKED){}
	Mcu_DistributePllClock();

	/* Apply a mode configuration */
	Mcu_SetMode(McuModeSettingConf_0);

	Port_Init(NULL_PTR);//NULL-PTR pentru modelul precompile
	Platform_Init(NULL_PTR);
	Mcl_Init(NULL_PTR);
	/*Pwm config, receives configuration pointer*/
	Pwm_Init(NULL_PTR);
	Pwm_EnableNotification(PwmChannel_0, PWM_RISING_EDGE);
	Adc_Init(NULL_PTR);
	Uart_Init(NULL_PTR);

	//porneste declansarea hardware pwm->bctu->Adc0_s8
	Adc_EnableHardwareTrigger(AdcGroup_0);
	Adc_EnableCTUTrigger(AdcGroup_0, AdcHwTrigger_0);

	uint16 sampleBuffer[AVG_WINDOW_SIZE] = {0U};
	uint32 sampleSum = 0U;
	uint8 sampleIndex = 0U;
	boolean isFilterInitialized = FALSE;

	uint16 lastSentValue = 0xFFFFU;
	uint16 lastDutyCycle = 0xFFFFU;

	//12 biti pe adc0 deci de la 0 la 4095
	while(1)
	{
		if (pwmTick100Hz == TRUE)
		{
			pwmTick100Hz = FALSE;
			Bctu_Ip_ClearStatusFlags(0U, BCTU_IP_NOTIF_ADC0);

			/* Citeste direct rezultatul convertit de ADC0 din BCTU (instanta 0, ADC 0) */
			uint16 digitalValue = Bctu_Ip_GetConvData(0U, 0U) & 0x0FFFU;//0-4096

			if (!isFilterInitialized)
			{
				for (uint8 k = 0U; k < AVG_WINDOW_SIZE; k++)
				{
					sampleBuffer[k] = digitalValue;
				}
				sampleSum = (uint32)digitalValue * AVG_WINDOW_SIZE;
				isFilterInitialized = TRUE;
			}
			else
			{
				sampleSum -= sampleBuffer[sampleIndex];
				sampleBuffer[sampleIndex] = digitalValue;
				sampleSum += digitalValue;
				sampleIndex = (uint8)((sampleIndex + 1U) & (AVG_WINDOW_SIZE - 1U));
			}

			uint16 filteredValue = (uint16)(sampleSum >> AVG_WINDOW_SHIFT);

			//caluculare pragurile adc  0...4095 pe baza limitelor in procente
			uint8 minPct = (SENSOR_MIN_PERCENT > 99U) ? 99U : SENSOR_MIN_PERCENT;
			uint8 maxPct = (SENSOR_MAX_PERCENT > 100U) ? 100U : SENSOR_MAX_PERCENT;
			if (maxPct <= minPct)
			{
				maxPct = minPct + 1U;
			}

			uint16 adcMin = (uint16)(((uint32)minPct * 4095U) / 100U);
			uint16 adcMax = (uint16)(((uint32)maxPct * 4095U) / 100U);

			//trunchiere in intervalul acceptat
			uint16 limitedValue = filteredValue;
			if (limitedValue < adcMin)
			{
				limitedValue = adcMin;
			}
			else if (limitedValue > adcMax)
			{
				limitedValue = adcMax;
			}

			//scalare de la 0 la 100% Autosar pwm duty cycle(0x0010 .. 0x7FF0)
			uint32 activeRange = (uint32)(adcMax - adcMin);
			uint32 currentOffset = (uint32)(limitedValue - adcMin);
			uint32 positionPercent = (currentOffset * 100U) / activeRange;
			//0x7FF0-0x0010=32752-16=32732 utitai= margine de siguranta
			//pwm sa nu devina linie continua si sa continue sa transmita impulsuri de trigger catre bctu
			uint16 dutyCycle = (uint16)(0x0010U + ((currentOffset * (0x7FF0U - 0x0010U)) / activeRange));

			//update pta29 brightness
			if (dutyCycle != lastDutyCycle)
			{
				lastDutyCycle = dutyCycle;
				Pwm_SetDutyCycle(PwmChannel_0, dutyCycle);
			}

			uint16 delta = (filteredValue >= lastSentValue)
			               ? (filteredValue - lastSentValue)
			               : (lastSentValue - filteredValue);

			if ((lastSentValue == 0xFFFFU) || (delta > UART_HYSTERESIS))
			{
				lastSentValue = filteredValue;
				uint32 voltageMv = ((uint32)filteredValue * 5000U) / 4095U;
				uint16 len=0;
				len= AppendText(UartMsg, len,"ADC0:");
				len= AppendUint(UartMsg, len, filteredValue);
				len= AppendText(UartMsg, len," din 4095 =");
				len= AppendUint(UartMsg, len, voltageMv);
				len= AppendText(UartMsg, len," mV, percent ");
				len = AppendUint(UartMsg, len, positionPercent);
				len = AppendText(UartMsg, len, "%\r\n");
				//mesaj pe LPUART6 PTA16->USB OpenSDA
				Uart_AsyncSend(0U, UartMsg, len);
				//asteapta finalizare intrerupere LPUART6_IRQn
				uint32 bytesRemaining = 0U;
				while(Uart_GetStatus(0U, &bytesRemaining, UART_SEND) == UART_STATUS_OPERATION_ONGOING){};
			}
		}
	}
}

#ifdef __cplusplus
}
#endif

/** @} */
