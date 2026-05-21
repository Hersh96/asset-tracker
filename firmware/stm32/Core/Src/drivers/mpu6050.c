#include "drivers/mpu6050.h"
#include <math.h>

static HAL_StatusTypeDef write_reg(Mpu6050Handle_t *dev, uint8_t reg, uint8_t val) {
    uint8_t buf[2] = { reg, val };
    return HAL_I2C_Master_Transmit(dev->hi2c, MPU6050_ADDR, buf, 2, 10);
}

HAL_StatusTypeDef mpu6050_init(Mpu6050Handle_t *dev, I2C_HandleTypeDef *hi2c) {
    dev->hi2c       = hi2c;
    dev->lsb_per_g  = 16384.0f;
    HAL_StatusTypeDef s;
    s = write_reg(dev, MPU6050_REG_PWR_MGMT_1, 0x00); /* wake up */
    if (s != HAL_OK) return s;
    /* SMPLRT_DIV=9 → 100Hz output rate with DLPF (1kHz / (1+9) = 100Hz) */
    s = write_reg(dev, MPU6050_REG_SMPLRT_DIV, 0x09);
    if (s != HAL_OK) return s;
    /* DLPF_CFG=3 → 44Hz bandwidth, reduces aliasing */
    s = write_reg(dev, MPU6050_REG_CONFIG, 0x03);
    return s;
}

HAL_StatusTypeDef mpu6050_read_accel(Mpu6050Handle_t *dev, float *ax, float *ay, float *az) {
    uint8_t buf[6];
    HAL_StatusTypeDef s = HAL_I2C_Mem_Read(dev->hi2c, MPU6050_ADDR,
                                            MPU6050_REG_ACCEL_XOUT_H,
                                            I2C_MEMADD_SIZE_8BIT, buf, 6, 10);
    if (s != HAL_OK) return s;
    int16_t raw_x = (int16_t)((buf[0] << 8) | buf[1]);
    int16_t raw_y = (int16_t)((buf[2] << 8) | buf[3]);
    int16_t raw_z = (int16_t)((buf[4] << 8) | buf[5]);
    *ax = raw_x / dev->lsb_per_g;
    *ay = raw_y / dev->lsb_per_g;
    *az = raw_z / dev->lsb_per_g - 1.0f; /* subtract gravity */
    return HAL_OK;
}
