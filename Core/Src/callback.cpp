#include "main.h"
#include "dma.h"
#include "iwdg.h"
#include "usart.h"
#include "gpio.h"
#include "stm32f4xx_hal.h"
#include "RC.h"

extern uint8_t recieve_data[];
extern uint8_t connected;
RC dji(&huart3,HAL_GetTick());

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
    if (huart->Instance == USART3) {
        dji.last_tick_ = HAL_GetTick();
        memcpy(dji.rx_buf_, recieve_data, 18);
        memcpy(dji.rx_data_,dji.rx_buf_,18);
    }
}

extern "C" bool RC_IsConnected(void)
{
    return dji.is_connected();
}

