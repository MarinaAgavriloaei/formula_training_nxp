/*
 * adc_sensor.h
 *
 *  Created on: Dec 13, 2026
 *      Author: Marina Agavriloaei
 */

#ifndef ADC_SENSOR_H_
#define ADC_SENSOR_H_

extern volatile uint8 SENSOR_MIN_PERCENT;
extern volatile uint8 SENSOR_MAX_PERCENT;

typedef struct
{
    uint16 filteredAdc;
    uint32 voltageMv;
    uint32 positionPercent;
    uint32 activeRange;
    uint32 currentOffset;
} SensorData_t;

void AdcSensor_Init(void);
void AdcSensor_ReadAndFilter(SensorData_t *outData);


#endif /* ADC_SENSOR_H_ */
