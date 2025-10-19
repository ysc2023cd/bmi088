#ifndef IMU_IMU_H
#define IMU_IMU_H

#include "bmi088.h"

#ifdef __cplusplus
extern "C"{
#endif

typedef struct {
    // 原始寄存器数据
    uint8_t acc_raw[6];
    uint8_t gyro_raw[6];

    // 转换后的结果
    float acc[3];   // m/s²
    float gyro[3];  // °/s

    // 当前配置
    uint8_t acc_range;
    uint8_t gyro_range;

    // 比例系数
    float acc_factor;
    float gyro_factor;
} IMU;

// 初始化IMU并配置量程
void IMU_Init(IMU *imu, uint8_t acc_r, uint8_t gyro_r);

// 读取原始寄存器数据并计算实际值
void IMU_Update(IMU *imu);

#ifdef __cplusplus
    }
#endif

#endif // IMU_IMU_H