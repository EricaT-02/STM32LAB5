/*
 * uart_communication.h
 *
 *  Created on: Dec 3, 2025
 *      Author: pc
 */

#ifndef INC_UART_COMMUNICATION_H_
#define INC_UART_COMMUNICATION_H_

#include "command_parser.h"
#include "main.h"

// Communication states
typedef enum { IDLE, WAIT_OK} comm_state_t;
comm_state_t comm_state = IDLE;
//uint32_t ADC_value = 0;
//char tx_packet[20] = "!ADC=0#\r\n";          // gói sẽ gửi đi

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

void send_adc_packet(void);
void uart_communication_fsm(void);

#endif /* INC_UART_COMMUNICATION_H_ */
