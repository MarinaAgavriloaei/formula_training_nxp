/*
 * pwm_led.c
 *
 *  Created on: Dec 13, 2026
 *      Author: Marina Agavriloaei
 */


#include "Mcal.h"
#include "Pwm.h"
#include "pwm_led.h"

volatile boolean pwmTick100Hz = FALSE;
static uint16 lastDutyCycle = 0xFFFFU;

void Pwm_Notification_Ch0(void)
{
    /* Functie ceruta de AUTOSAR cand PwmNotificationSupported e activ */
    /* Activeaza flag-ul eMIOS pentru trigger-ul BCTU la 100 Hz */
    pwmTick100Hz = TRUE;
}

void PwmLed_Init(void)
{
    Pwm_Init(NULL_PTR);
    Pwm_EnableNotification(PwmChannel_0, PWM_RISING_EDGE);
    lastDutyCycle = 0xFFFFU;
}

void PwmLed_SetBrightness(uint32 currentOffset, uint32 activeRange)
{
    /* 0x7FF0 - 0x0010 = 32752 - 16 = 32736 unitati = margine de siguranta */
    /* Pwm sa nu devina linie continua si sa continue sa transmita impulsuri de trigger catre bctu */
    uint16 dutyCycle = (uint16)(0x0010U + ((currentOffset * (0x7FF0U - 0x0010U)) / activeRange));

    /* Update pta29 brightness */
    if (dutyCycle != lastDutyCycle)
    {
        lastDutyCycle = dutyCycle;
        Pwm_SetDutyCycle(PwmChannel_0, dutyCycle);
    }
}
