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
#include "Dio.h"
#include "Pwm.h"
#include "CDD_Mcl.h"
#include "Adc.h"
#include "CDD_Uart.h"
#include "Bctu_Ip.h"

//buffer in ram pentru transferul DMA
__attribute__((aligned(4))) volatile uint16 AdcDmaBuffer[1] = {0};
uint8 UartMsg[64];
//extern volatile uint32 BctuDmaFifo1[1];

void Pwm_Notification_Ch0(void)
{
	/* Functie ceruta de AUTOSAR cand PwmNotificationSupported e activ*/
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

		Adc_SetupResultBuffer(AdcGroup_0, (Adc_ValueGroupType*)AdcDmaBuffer);
		//porneste declansarea hardware pwm->bctu->Adc0_s8->dma
		Adc_EnableHardwareTrigger(AdcGroup_0);
		Adc_EnableCTUTrigger(AdcGroup_0, AdcHwTrigger_0);
		Adc_EnableCtuControlMode(0U);





		//12 biti pe adc0 deci de la 0 la 4095
		while(1){
			/* Citeste direct rezultatul convertit de ADC0 din BCTU (instanta 0, ADC 0) */
			uint16 value = Bctu_Ip_GetConvData(0U, 0U) & 0x0FFFU;//0-4096
			//mapare adc 0..4096 pe pwm autosar 0 0x8000
			uint16 dutyCycle = (uint16)(value * 8U);
			if(dutyCycle < 0x0010U)
			{
				dutyCycle = 0x0010U;
			}
			else if(dutyCycle >0x7FF0U)
			{
				dutyCycle=0x7FF0U;
			}
			Pwm_SetDutyCycle(PwmChannel_0, dutyCycle);

				//AdcDmaBuffer[0] actualizat de Dma la 100HZ
				uint32 voltage_mv = ((uint32)value * 5000U) / 4095U;
				uint16 len=0;
				len= AppendText(UartMsg, len,"ADC0:");
				len= AppendUint(UartMsg, len, value);
				len= AppendText(UartMsg, len," din 4095 =");
				len= AppendUint(UartMsg, len, voltage_mv);
				len= AppendText(UartMsg, len," mV\r\n");
				//mesaj pe LPUART6 PTA16->USB OpenSDA
				Uart_AsyncSend(0U, UartMsg, len);
				//asteapta finalizare intrerupere LPUART6_IRQn
				uint32 bytesRemaining = 0U;
				while(Uart_GetStatus(0U, &bytesRemaining, UART_SEND) == UART_STATUS_OPERATION_ONGOING){};
				for (volatile uint32 delay = 0U; delay < 1500000U; delay++) {}
		}
}

#ifdef __cplusplus
}
#endif

/** @} */
