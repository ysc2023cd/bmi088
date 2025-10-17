#include "main.h"
#include "stm32f4xx_hal.h"
#include "bmi088.h"
#include "imu.h"

uint8_t acc_range;
uint8_t gyr_range;
uint8_t acc_data;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        // bmi088_accel_write_single_reg(0x41,0x02);
        bmi088_accel_read_reg(0x12,&acc_data,1);
    }
}