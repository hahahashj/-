#ifndef __PID_H__
#define __PID_H__

#include "./BSP/NRF24L01/nrf24l01.h"
#include "./BSP/MPU6050/mpu6050.h"
#include "./SYSTEM/usart/usart.h"
#include "./BSP/MOTOR/encoder.h"
#include "./BSP/MOTOR/motor.h"
#include "./BSP/KEY/key.h"
#include "FreeRTOS.h"
#include "task.h"
#include "recv.h"

typedef struct
{
    float kp;
    float ki;
    float kd;

    float err;
    float err_last;

    float integral;
    float integral_limit;

    float output;
    float output_limit;
} PID_t;

#define VISION_TIMEOUT_MS 150

// 这些显示在OLED上的变量
extern MPU6050_Data_t mpu;
extern MPU6050_Filter_t mpu_filt;
extern volatile uint8_t mpu_data_ready;
extern volatile float left_speed;
extern volatile float right_speed;
extern volatile float dx, width;

// 让OLED可以控制运行标志位
extern volatile uint8_t run_flag;
extern volatile float angle_target;

// 这些是蓝牙要传过来的参数
extern PID_t angle_pid;
extern PID_t speed_pid;
extern PID_t turn_pid;

void tim_pid_Init(uint16_t arr, uint16_t psc);
void pid_init(PID_t *pid, float kp, float ki, float kd, float integral_limit, float output_limit);

#endif
