/*==================================================================================================
*   Project              : RTD AUTOSAR 4.9
*   Platform             : CORTEXM
*   Peripheral           : ADC_SAR
*   Dependencies         : none
*
*   Autosar Version      : 4.9.0
*   Autosar Revision     : ASR_REL_4_9_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 7.0.1
*   Build Version        : S32K3_RTD_7_0_1_D2602_ASR_REL_4_9_REV_0000_20260206
*
*   Copyright 2020 - 2026 NXP
*
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be 
*   used strictly in accordance with the applicable license terms. By expressly 
*   accepting such terms or by downloading, installing, activating and/or otherwise 
*   using the software, you are agreeing that you have read, and that you agree to 
*   comply with and are bound by, such license terms. If you do not agree to be 
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

/**
*   @file
*
*   @addtogroup bctu_ip_driver_config Bctu IPL Configuration
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Bctu_Ip_PBcfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define BCTU_IP_VENDOR_ID_PBCFG_C                      43
#define BCTU_IP_AR_RELEASE_MAJOR_VERSION_PBCFG_C       4
#define BCTU_IP_AR_RELEASE_MINOR_VERSION_PBCFG_C       9
#define BCTU_IP_AR_RELEASE_REVISION_VERSION_PBCFG_C    0
#define BCTU_IP_SW_MAJOR_VERSION_PBCFG_C               7
#define BCTU_IP_SW_MINOR_VERSION_PBCFG_C               0
#define BCTU_IP_SW_PATCH_VERSION_PBCFG_C               1

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if Bctu_Ip_PBcfg.c file and Bctu_Ip_PBcfg.h file are of the same vendor */
#if (BCTU_IP_VENDOR_ID_PBCFG_C != BCTU_IP_VENDOR_ID_PBCFG)
    #error "Bctu_Ip_PBcfg.c and Bctu_Ip_PBcfg.h have different vendor ids"
#endif

/* Check if Bctu_Ip_PBcfg.c file and Bctu_Ip_PBcfg.h file are of the same Autosar version */
#if ((BCTU_IP_AR_RELEASE_MAJOR_VERSION_PBCFG_C != BCTU_IP_AR_RELEASE_MAJOR_VERSION_PBCFG) || \
     (BCTU_IP_AR_RELEASE_MINOR_VERSION_PBCFG_C != BCTU_IP_AR_RELEASE_MINOR_VERSION_PBCFG) || \
     (BCTU_IP_AR_RELEASE_REVISION_VERSION_PBCFG_C != BCTU_IP_AR_RELEASE_REVISION_VERSION_PBCFG) \
    )
    #error "AutoSar Version Numbers of Bctu_Ip_PBcfg.c and Bctu_Ip_PBcfg.h are different"
#endif

/* Check if Bctu_Ip_PBcfg.c file and Bctu_Ip_PBcfg.h file are of the same Software version */
#if ((BCTU_IP_SW_MAJOR_VERSION_PBCFG_C != BCTU_IP_SW_MAJOR_VERSION_PBCFG) || \
     (BCTU_IP_SW_MINOR_VERSION_PBCFG_C != BCTU_IP_SW_MINOR_VERSION_PBCFG) || \
     (BCTU_IP_SW_PATCH_VERSION_PBCFG_C != BCTU_IP_SW_PATCH_VERSION_PBCFG) \
    )
  #error "Software Version Numbers of Bctu_Ip_PBcfg.c and Bctu_Ip_PBcfg.h are different"
#endif

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#define ADC_START_SEC_VAR_CLEARED_32_NO_CACHEABLE
#include "Adc_MemMap.h"
/*
* @brief        Bctu User Dma Fifo Buffers.
* @details      Dma will transfer data from Fifo to this buffer.
                This is Raw Data from Fifo, user should mask to get expected value.
*/
uint32 BctuDmaFifo1[1]; /* Used to store raw data from BCTU_FIFO1 of BCTU0 */
#define ADC_STOP_SEC_VAR_CLEARED_32_NO_CACHEABLE
#include "Adc_MemMap.h"

#define ADC_START_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Adc_MemMap.h"
/*
* @brief        Internal DMA Buffer for Option 1.
*/
uint32 * DmaBufferBctu0Fifo1 = BctuDmaFifo1; /* Internal DMA buffer for BCTU_FIFO1 of BCTU0 */
#define ADC_STOP_SEC_VAR_INIT_UNSPECIFIED_NO_CACHEABLE
#include "Adc_MemMap.h"
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

#define ADC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Adc_MemMap.h"

/**
* @brief     Bctu Ip Internal Triggers Config for Control Mode configuration logical id 0 variant   .
*/
static const Bctu_Ip_TrigConfigType BctuIpControlModeInternalTriggers_0[] =
{
    {
        36U, /* TrigIndex - AdcHwTrigger_0 */
        (boolean)FALSE, /* LoopEn */
        BCTU_IP_DATA_DEST_FIFO1, /* DataDest */
        (boolean)TRUE, /* HwTriggersEn */
        BCTU_IP_TRIG_TYPE_SINGLE, /* TrigType */
        1U, /* AdcTargetMask */
        32U /* AdcChanOrListStart - Adc channel ID, because trigger is configured in single mode */
    }
};

/**
* @brief     Bctu Ip Bctu Fifos Config for Control Mode configuration logical id 0 variant  .
*/
static const Bctu_Ip_FifoConfigType BctuIpResultFifos_0[] =
{
    /* Configuration for BCTU_FIFO1 */
    {
        0U, /* FifoIndex */
        0U, /* WatermarkValue */
        (boolean)TRUE, /* FifoDmaRawEnable */
        (boolean)TRUE, /* FifoDmaEnable */
        DMA_LOGIC_CH_1, /* FifoDmaChannel */
        &DmaBufferBctu0Fifo1, /* UserFifoBuffer */
        (boolean)FALSE, /* bEnNotif */
        NULL_PTR, /* WatermarkNotification */
        NULL_PTR, /* UnderrunNotification */
        NULL_PTR /* OverrunNotification */
    }
};

#define ADC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Adc_MemMap.h"

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

#define ADC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "Adc_MemMap.h"

/**
* @brief     Bctu Ip Config for Triggered Mode BCTU HW instance 0 variant  .
*/
const Bctu_Ip_ConfigType BctuIpConfigTriggerMode_0 =
{
    (boolean)FALSE, /* LowPowerModeEn */
    (boolean)TRUE, /* GlobalHwTriggersEn */
    0U, /* NewDataDmaEnMask */
    NULL_PTR, /* TriggerNotification */
    { { NULL_PTR, NULL_PTR, NULL_PTR }, { NULL_PTR, NULL_PTR, NULL_PTR } }, /* AdcNotifications */
    1U, /* NumTrigConfigs */
    NULL_PTR, /* TrigConfigs */
    0U, /* NumListItems */
    NULL_PTR, /* ListItemConfigs */
    0U, /* NumFifoConfigs */
    NULL_PTR /* FifoConfigs */
};

/**
* @brief     Bctu Ip Config for Control Mode  configuration logical id 0 variant  .
*/
const Bctu_Ip_ConfigType BctuIpConfigControlMode_0 =
{
    (boolean)FALSE, /* LowPowerModeEn */
    (boolean)TRUE, /* GlobalHwTriggersEn */
    1U, /* NewDataDmaEnMask */
    NULL_PTR, /* TriggerNotification */
    { { NULL_PTR, NULL_PTR, NULL_PTR }, { NULL_PTR, NULL_PTR, NULL_PTR } }, /* AdcNotifications */
    1U, /* NumTrigConfigs */
    BctuIpControlModeInternalTriggers_0, /* TrigConfigs */
    0U, /* NumListItems */
    NULL_PTR, /* ListItemConfigs */
    1U, /* NumFifoConfigs */
    BctuIpResultFifos_0 /* FifoConfigs */
};

#define ADC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "Adc_MemMap.h"

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

