#include "mpu6050.h"

static HAL_StatusTypeDef mpu6050_write_byte(uint8_t reg, uint8_t data)
{
    return HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, 100);
}

static HAL_StatusTypeDef mpu6050_read_bytes(uint8_t reg, uint8_t *buf, uint8_t len)
{
    return HAL_I2C_Mem_Read(&hi2c2, MPU6050_ADDR, reg, I2C_MEMADD_SIZE_8BIT, buf, len, 100);
}

uint8_t mpu6050_read_id(void)
{
    uint8_t id = 0;
    if (mpu6050_read_bytes(MPU6050_RA_WHO_AM_I, &id, 1) != HAL_OK)
        return 0xFF;
    return id;
}

uint8_t mpu6050_init(void)
{
    HAL_Delay(500);

    if (mpu6050_write_byte(MPU6050_RA_PWR_MGMT_1, 0x00) != HAL_OK)
        return 1;
    HAL_Delay(10);

    if (mpu6050_write_byte(MPU6050_RA_SMPLRT_DIV, 0x07) != HAL_OK)
        return 2;
    if (mpu6050_write_byte(MPU6050_RA_CONFIG, 0x06) != HAL_OK)
        return 3;

    // 陀螺仪 ±2000 dps
    if (mpu6050_write_byte(MPU6050_RA_GYRO_CONFIG, 0x18) != HAL_OK)
        return 4;

    // 加速度计 ±2g
    if (mpu6050_write_byte(MPU6050_RA_ACCEL_CONFIG, 0x00) != HAL_OK)
        return 5;

    return 0;
}

uint8_t mpu6050_read_raw(MPU6050_Data_t *mpu)
{
    uint8_t buf[14];
    int16_t temp_raw;

    if (mpu6050_read_bytes(MPU6050_RA_ACCEL_XOUT_H, buf, 14) != HAL_OK)
        return 1;

    mpu->acc_x = (int16_t)((buf[0] << 8) | buf[1]);
    mpu->acc_y = (int16_t)((buf[2] << 8) | buf[3]);
    mpu->acc_z = (int16_t)((buf[4] << 8) | buf[5]);
    temp_raw = (int16_t)((buf[6] << 8) | buf[7]);
    mpu->gyro_x = (int16_t)((buf[8] << 8) | buf[9]);
    mpu->gyro_y = (int16_t)((buf[10] << 8) | buf[11]);
    mpu->gyro_z = (int16_t)((buf[12] << 8) | buf[13]);

    // ±2g -> 16384 LSB/g
    mpu->ax = mpu->acc_x / 16384.0f;
    mpu->ay = mpu->acc_y / 16384.0f;
    mpu->az = mpu->acc_z / 16384.0f;

    // ±2000 dps -> 16.4 LSB/(°/s)
    mpu->gx = mpu->gyro_x / 16.4f;
    mpu->gy = mpu->gyro_y / 16.4f;
    mpu->gz = mpu->gyro_z / 16.4f;

    mpu->temp = temp_raw / 340.0f + 36.53f;

    return 0;
}

void mpu6050_get_angle(MPU6050_Data_t *mpu, MPU6050_Filter_t *filt, float dt)
{
    mpu->gy += 3.1f;

    float AngleAcc = -atan2(mpu->ax, mpu->az) / 3.14159 * 180;

    AngleAcc += 3.3f;

    float AngleGyro = filt->angle + mpu->gy * dt;

    float Alpha = 0.01;

    filt->angle = Alpha * AngleAcc + (1 - Alpha) * AngleGyro;
}
