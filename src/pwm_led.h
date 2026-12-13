/*
 * pwm_led.h
 *
 *  Created on: Dec 13, 2026
 *      Author: Marina Agavriloaei
 */

#ifndef PWM_LED_H_
#define PWM_LED_H_

extern volatile boolean pwmTick100Hz;

void PwmLed_Init(void);
void PwmLed_SetBrightness(uint32 currentOffset, uint32 activeRange);

#endif /* PWM_LED_H_ */
