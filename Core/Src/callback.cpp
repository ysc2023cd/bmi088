#include "main.h"
#include "stm32f4xx_hal.h"

extern uint8_t timIT;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        timIT = 1;
    }
}