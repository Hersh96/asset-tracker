#pragma once
#include "stm32f4xx_hal.h"
#include <stdbool.h>

#define MPU6050_ADDR             (0x68 << 1)
#define MPU6050_REG_PWR_MGMT_1   0x6B
#define MPU6050_REG_SMPLRT_DIV   0x19
#define MPU6050_REG_CONFIG        0x1A
#define MPU6050_REG_ACCEL_XOUT_H  0x3B
#define MPU6050_REG_WHO_AM_I      0x75

typedef struct {
    I2C_HandleTypeDef *hi2c;
    float              lsb_per_g;   /* 16384.0 for ±2g range */
} Mpu6050Handle_t;

HAL_StatusTypeDef mpu6050_init(Mpu6050Handle_t *dev, I2C_HandleTypeDef *hi2c);
/* Reads accel X/Y/Z in g, subtracts 1g from Z (gravity removal) */
HAL_StatusTypeDef mpu6050_read_accel(Mpu6050Handle_t *dev, float *ax, float *ay, float *az);
