/*
 * uart_comm.h
 *
 *  Created on: Dec 13, 2026
 *      Author: Marina Agavriloaei
 */

#ifndef UART_COMM_H_
#define UART_COMM_H_


void UartComm_Init(void);
void UartComm_SendSensorData(const SensorData_t *data);


#endif /* UART_COMM_H_ */
