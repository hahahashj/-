#ifndef __MPU6050_H
#define __MPU6050_H

#include "./SYSTEM/sys/sys.h"
#include "./BSP/II2C/i2c.h"
#include "math.h"

#define MPU6050_ADDR (0x68 << 1)

#define MPU6050_RA_SMPLRT_DIV 0x19
#define MPU6050_RA_CONFIG 0x1A
#define MPU6050_RA_GYRO_CONFIG 0x1B
#define MPU6050_RA_ACCEL_CONFIG 0x1C
#define MPU6050_RA_INT_PIN_CFG 0x37
#define MPU6050_RA_ACCEL_XOUT_H 0x3B
#define MPU6050_RA_PWR_MGMT_1 0x6B
#define MPU6050_RA_WHO_AM_I 0x75

typedef struct
{
    int16_t acc_x;
    int16_t acc_y;
    int16_t acc_z;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
    float ax;
    float ay;
    float az;
    float gx;
    float gy;
    float gz;
    float temp;
} MPU6050_Data_t;

typedef struct
{
    float angle;
} MPU6050_Filter_t;

uint8_t mpu6050_init(void);
uint8_t mpu6050_read_id(void);
uint8_t mpu6050_read_raw(MPU6050_Data_t *mpu);
void mpu6050_get_angle(MPU6050_Data_t *mpu, MPU6050_Filter_t *filt, float dt);

#endif
