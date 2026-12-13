/*
 * general_init.c
 *
 *  Created on: Dec 13, 2026
 *      Author: Marina Agavriloaei
 */

#include "general_init.h"
#include "Mcal.h"
#include "Mcu.h"
#include "Port.h"
#include "Platform.h"
#include "CDD_Mcl.h"

void General_Init(void)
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
}
