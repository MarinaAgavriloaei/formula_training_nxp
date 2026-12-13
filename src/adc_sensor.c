/*
 * adc_sensor.c
 *
 *  Created on: Dec 13, 2026
 *      Author: Marina Agavriloaei
 */


#include "Mcal.h"
#include "Adc.h"
#include "Bctu_Ip.h"
#include "adc_sensor.h"

#define AVG_WINDOW_SHIFT     (3U)
#define AVG_WINDOW_SIZE      (1U << AVG_WINDOW_SHIFT)

volatile uint8 SENSOR_MIN_PERCENT = 10U; // 0.5V
volatile uint8 SENSOR_MAX_PERCENT = 90U; // 4.5V

static uint16 sampleBuffer[AVG_WINDOW_SIZE];
static uint32 sampleSum;
static uint8 sampleIndex;
static boolean isFilterInitialized;

void AdcSensor_Init(void)
{
    Adc_Init(NULL_PTR);

    /* Porneste declansarea hardware pwm -> bctu -> Adc0_s8 */
    Adc_EnableHardwareTrigger(AdcGroup_0);
    Adc_EnableCTUTrigger(AdcGroup_0, AdcHwTrigger_0);

    for (uint8 i = 0U; i < AVG_WINDOW_SIZE; i++)
    {
        sampleBuffer[i] = 0U;
    }
    sampleSum = 0U;
    sampleIndex = 0U;
    isFilterInitialized = FALSE;
}

void AdcSensor_ReadAndFilter(SensorData_t *outData)
{
    Bctu_Ip_ClearStatusFlags(0U, BCTU_IP_NOTIF_ADC0);

    /* Citeste direct rezultatul convertit de ADC0 din BCTU (instanta 0, ADC 0) */
    uint16 digitalValue = Bctu_Ip_GetConvData(0U, 0U) & 0x0FFFU;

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

    /* Calculare praguri adc 0...4095 pe baza limitelor in procente */
    uint8 minPct = (SENSOR_MIN_PERCENT > 99U) ? 99U : SENSOR_MIN_PERCENT;
    uint8 maxPct = (SENSOR_MAX_PERCENT > 100U) ? 100U : SENSOR_MAX_PERCENT;
    if (maxPct <= minPct)
    {
        maxPct = minPct + 1U;
    }

    uint16 adcMin = (uint16)(((uint32)minPct * 4095U) / 100U);
    uint16 adcMax = (uint16)(((uint32)maxPct * 4095U) / 100U);

    /* Trunchiere in intervalul acceptat */
    uint16 limitedValue = filteredValue;
    if (limitedValue < adcMin)
    {
        limitedValue = adcMin;
    }
    else if (limitedValue > adcMax)
    {
        limitedValue = adcMax;
    }

    /* Scalare de la 0 la 100% */
    uint32 activeRange = (uint32)(adcMax - adcMin);
    uint32 currentOffset = (uint32)(limitedValue - adcMin);

    outData->filteredAdc = filteredValue;
    outData->voltageMv = ((uint32)filteredValue * 5000U) / 4095U;
    outData->positionPercent = (currentOffset * 100U) / activeRange;
    outData->activeRange = activeRange;
    outData->currentOffset = currentOffset;
}
