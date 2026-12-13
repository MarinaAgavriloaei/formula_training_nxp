/*
 * uart_comm.c
 *
 *  Created on: Dec 13, 2026
 *      Author: Marina Agavriloaei
 */


#include "Mcal.h"
#include "CDD_Uart.h"
#include "adc_sensor.h"
#include "uart_comm.h"

#define UART_HYSTERESIS (2U)

static uint8 UartMsg[80];
static uint16 lastSentValue;

static uint16 AppendUint(uint8 *buf, uint16 index, uint32 val)
{
    uint8 temp[10];
    uint8 count = 0U;
    if (val == 0U)
    {
        buf[index++] = '0';
        return index;
    }
    while (val > 0U)
    {
        temp[count++] = (uint8)('0' + (val % 10U));
        val /= 10U;
    }
    while (count > 0U)
    {
        buf[index++] = temp[--count];
    }
    return index;
}

static uint16 AppendText(uint8 *buf, uint16 index, const char *str)
{
    while (*str != '\0')
    {
        buf[index++] = (uint8)(*str++);
    }
    return index;
}

void UartComm_Init(void)
{
    Uart_Init(NULL_PTR);
    lastSentValue = 0xFFFFU;
}

void UartComm_SendSensorData(const SensorData_t *data)
{
    uint16 delta = (data->filteredAdc >= lastSentValue)
                   ? (data->filteredAdc - lastSentValue)
                   : (lastSentValue - data->filteredAdc);

    if ((lastSentValue == 0xFFFFU) || (delta > UART_HYSTERESIS))
    {
        lastSentValue = data->filteredAdc;

        uint16 len = 0U;
        len = AppendText(UartMsg, len, "ADC0:");
        len = AppendUint(UartMsg, len, data->filteredAdc);
        len = AppendText(UartMsg, len, " din 4095 =");
        len = AppendUint(UartMsg, len, data->voltageMv);
        len = AppendText(UartMsg, len, " mV, percent ");
        len = AppendUint(UartMsg, len, data->positionPercent);
        len = AppendText(UartMsg, len, "%\r\n");

        /* Mesaj pe LPUART6 PTA16->USB OpenSDA */
        Uart_AsyncSend(0U, UartMsg, len);

        /* Asteapta finalizare intrerupere LPUART6_IRQn */
        uint32 bytesRemaining = 0U;
        while (Uart_GetStatus(0U, &bytesRemaining, UART_SEND) == UART_STATUS_OPERATION_ONGOING) {}
    }
}
