#include "uart_communication.h"

uint32_t ADC_value = 0;
char tx_packet[20] = "!ADC=0#\r\n";
uint8_t command_flag = 0;

void send_adc_packet(void)
{
    HAL_UART_Transmit(&huart2, (uint8_t*)tx_packet, strlen(tx_packet), 1000);
}


void uart_communication_fsm(void)
{

    switch (comm_state)
    {
        case IDLE:
            if (command_flag == 1)                    // nhận được !RST#
            {
                command_flag = 0;
                HAL_ADC_Start(&hadc1);
                if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
                    ADC_value = HAL_ADC_GetValue(&hadc1);
                }
                HAL_ADC_Stop(&hadc1);
                sprintf(tx_packet, "!ADC=%lu#\r\n", ADC_value);

                // Gửi lần đầu
                send_adc_packet();
                setTimer(0,300);
                comm_state = WAIT_OK;
            }
            break;

        case WAIT_OK:
            // Nhận được !OK#
            if (command_flag == 2)
            {
                command_flag = 0;
                comm_state = IDLE;
                 HAL_UART_Transmit(&huart2, (uint8_t*)"[END]\r\n", 7, 100);
                return;  // Thoát ngay để xử lý ở lần sau
            }

            // Timeout 3s → gửi lại gói cũ (giữ nguyên giá trị ADC cũ)
            if (isTimerExpired(0) == 1)
            {
            	setTimer(0,300);
            	send_adc_packet();
				 HAL_UART_Transmit(&huart2, (uint8_t*)"[TIMEOUT - Retry]\r\n", 19, 100);
            }
            break;

        default:
            break;
    }
}
