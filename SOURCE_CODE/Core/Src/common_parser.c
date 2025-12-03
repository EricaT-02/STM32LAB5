#include "command_parser.h"

uint8_t  temp = 0;
uint8_t  buffer[MAX_BUFFER_SIZE];
uint8_t  index_buffer = 0;
uint8_t  buffer_flag = 0;
uint8_t  command_flag = 0;

void command_parser_fsm(void)
{
    static char cmd[8] = {0};
    static uint8_t cmd_idx = 0;

    while (index_buffer > 0)                     // xử lý từng ký tự trong buffer
    {
        uint8_t ch = buffer[0];
        for (uint8_t i = 0; i < index_buffer - 1; i++) {
            buffer[i] = buffer[i + 1];
        }
        index_buffer--;

        switch (parser_state)
        {
            case WAIT_BANG:
                if (ch == '!') {
                    parser_state = READ_CMD;
                    cmd_idx = 0;
                    memset(cmd, 0, sizeof(cmd));
                }
                break;

            case READ_CMD:
                if (ch == '#')
                {
                    cmd[cmd_idx] = '\0';  // Null-terminate
                    if (strcmp(cmd, "RST") == 0) {
                        command_flag = 1;
                    }
                    else if (strcmp(cmd, "OK") == 0) {
                        command_flag = 2;
                    }
//                    setTimer(0,300);
                    parser_state = WAIT_BANG;
                    cmd_idx = 0;
                }
                else if (cmd_idx < 6)
                {
                    cmd[cmd_idx++] = ch;
                }
                else
                {
                    // Command quá dài, reset
                    parser_state = WAIT_BANG;
                    cmd_idx = 0;
                }
                break;

            default:
                parser_state = WAIT_BANG;
                break;
        }
    }
}
