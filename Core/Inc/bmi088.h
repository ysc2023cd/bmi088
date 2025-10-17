//
// Created by Lenovo on 2025/10/12.
//

#ifndef IMU_BMI088_H
#define IMU_BMI088_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#include "spi.h"

//data T/R
void bmi088_write_byte(uint8_t tx_data);
void bmi088_read_byte(uint8_t *rx_data, uint8_t length);
void bmi088_write_reg(uint8_t reg, uint8_t data) ;

//Chip Selection
void BMI088_ACCEL_NS_L(void) ;
void BMI088_ACCEL_NS_H(void);
void BMI088_GYRO_NS_L(void) ;
void BMI088_GYRO_NS_H(void);

//Acc/Gyro R/W
void bmi088_accel_write_single_reg(uint8_t reg, uint8_t data) ;
void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length) ;
void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length);
void bmi088_gyro_write_single_reg(uint8_t reg, uint8_t tx_data) ;

//bmi088 Initialize
void bmi088_init(void) ;

#ifdef __cplusplus
}
#endif

#endif //IMU_BMI088_H