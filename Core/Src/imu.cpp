#include "imu.h"

    static void IMU_ReadRaw(IMU *imu)
    {
        bmi088_accel_read_reg(0x12, imu->acc_raw, 6);
        bmi088_gyro_read_reg(0x02, imu->gyro_raw, 6);
    }

    static void IMU_RawToFloat(IMU *imu)
    {
        for (int i = 0; i < 3; i++) {
            int16_t acc_tmp = (int16_t)((imu->acc_raw[2 * i + 1] << 8) | imu->acc_raw[2 * i]);
            int16_t gyro_tmp = (int16_t)((imu->gyro_raw[2 * i + 1] << 8) | imu->gyro_raw[2 * i]);
            imu->acc[i] = (float)acc_tmp;
            imu->gyro[i] = (float)gyro_tmp;
        }
    }

    static void IMU_ApplyScale(IMU *imu)
    {
        for (int i = 0; i < 3; i++) {
            imu->acc[i]  *= imu->acc_factor;
            imu->gyro[i] *= imu->gyro_factor;
        }
    }

    void IMU_Init(IMU *imu, uint8_t acc_r, uint8_t gyro_r)
    {
        imu->acc_range  = acc_r;
        imu->gyro_range = gyro_r;

        bmi088_accel_write_single_reg(0x41, acc_r);
        bmi088_gyro_write_single_reg(0x0F, gyro_r);

        switch (acc_r) {
            case 0x00: imu->acc_factor = 9.80665f / 10922.0f; break;
            case 0x01: imu->acc_factor = 9.80665f / 5461.0f;  break;
            case 0x02: imu->acc_factor = 9.80665f / 2730.0f;  break;
            case 0x03: imu->acc_factor = 9.80665f / 1365.0f;  break;
            default:   imu->acc_factor = 9.80665f / 10922.0f; break;
        }

        switch (gyro_r) {
            case 0x00: imu->gyro_factor = 1.0f / 262.4f; break;
            case 0x01: imu->gyro_factor = 1.0f / 131.2f; break;
            case 0x02: imu->gyro_factor = 1.0f / 65.6f;  break;
            case 0x03: imu->gyro_factor = 1.0f / 32.8f;  break;
            case 0x04: imu->gyro_factor = 1.0f / 16.4f;  break;
            default:   imu->gyro_factor = 1.0f / 32.8f;  break;
        }
    }

    void IMU_Update(IMU *imu)
    {
        IMU_ReadRaw(imu);
        IMU_RawToFloat(imu);
        IMU_ApplyScale(imu);
    }

