#include "main.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"
#include "stm32f4xx_hal.h"
#include "RC.h"

extern uint8_t recieve_data[];
extern uint8_t connected;
RC dji(&huart3,HAL_GetTick());
uint16_t global_size;
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
    if (huart->Instance == USART3) {
        global_size = Size;
        dji.last_tick_ = HAL_GetTick();
        memcpy(dji.rx_buf_, recieve_data, 32);
        memcpy(dji.rx_data_,dji.rx_buf_,32);
        dji.handle();
        HAL_UARTEx_ReceiveToIdle_DMA(&huart3,recieve_data,32);
    }
}

extern "C" bool RC_IsConnected(void)
{
    return dji.is_connected();
}

