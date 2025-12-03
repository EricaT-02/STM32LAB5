/*
 * common_parser.h
 *
 *  Created on: Dec 3, 2025
 *      Author: pc
 */

#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

#include <stdio.h>
#include <string.h>
#include "software_timer.h"

#define MAX_BUFFER_SIZE 30

typedef enum { WAIT_BANG, READ_CMD, WAIT_HASH } parser_state_t;
parser_state_t parser_state = WAIT_BANG;

extern uint8_t  temp;
extern uint8_t  buffer[MAX_BUFFER_SIZE];
extern uint8_t  index_buffer;
extern uint8_t  buffer_flag;
extern uint8_t  command_flag;                   // 0=none, 1=!RST#, 2=!OK#

void command_parser_fsm(void);

#endif /* INC_COMMAND_PARSER_H_ */
