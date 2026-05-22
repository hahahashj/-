#include "pid.h"

TIM_HandleTypeDef htim1;

PID_t angle_pid;
PID_t speed_pid;
PID_t turn_pid;

MPU6050_Data_t mpu;
MPU6050_Filter_t mpu_filt;
volatile uint8_t mpu_data_ready = 0;

volatile uint8_t run_flag = 0;

volatile float angle_target = -2.5f;
volatile float speed_target = 0.0f;
volatile float speed_diff = 0.0f;
volatile float speed_meas = 0.0f;
volatile float turn_out = 0.0f;

volatile float left_speed = 0.0f;
volatile float right_speed = 0.0f;

uint8_t speed_div = 0;
uint8_t angle_div = 0;
int8_t left_pwm = 0;
int8_t right_pwm = 0;

float x_temp = 0.0f;
float y_temp = 0.0f;

float angle_target_dynamic = 0.0f;

volatile float dx, width;

void pid_init(PID_t *pid, float kp, float ki, float kd, float integral_limit, float output_limit)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;

    pid->err = 0;
    pid->err_last = 0;

    pid->integral = 0;
    pid->integral_limit = integral_limit;

    pid->output = 0;
    pid->output_limit = output_limit;
}

void pid_calc(PID_t *pid, float target, float measure)
{
    pid->err = target - measure;

    pid->integral += pid->err;
    if (pid->integral > pid->integral_limit)
        pid->integral = pid->integral_limit;
    else if (pid->integral < -pid->integral_limit)
        pid->integral = -pid->integral_limit;

    float derivative = pid->err - pid->err_last;

    pid->output = pid->kp * pid->err + pid->ki * pid->integral + pid->kd * derivative;
    if (pid->output > pid->output_limit)
        pid->output = pid->output_limit;
    else if (pid->output < -pid->output_limit)
        pid->output = -pid->output_limit;

    pid->err_last = pid->err;
}

void tim_pid_Init(uint16_t arr, uint16_t psc)
{
    htim1.Instance = TIM1;
    htim1.Init.Prescaler = psc;
    htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim1.Init.Period = arr;
    htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.RepetitionCounter = 0;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    HAL_TIM_Base_Init(&htim1);
    HAL_TIM_Base_Start_IT(&htim1);
}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        __HAL_RCC_TIM1_CLK_ENABLE();

        HAL_NVIC_SetPriority(TIM1_UP_IRQn, 1, 0);
        HAL_NVIC_EnableIRQ(TIM1_UP_IRQn);
    }
}

void TIM1_UP_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim1);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM1)
        return;

    angle_div++;
    if (angle_div >= 10)
    {
        angle_div = 0;
        mpu6050_read_raw(&mpu);
        mpu6050_get_angle(&mpu, &mpu_filt, 0.01f);
        mpu_data_ready = 1;

        pid_calc(&angle_pid, angle_target_dynamic, mpu_filt.angle);

        left_pwm = angle_pid.output + turn_pid.output;
        right_pwm = angle_pid.output - turn_pid.output;

        if (mpu_filt.angle > 50.0f || mpu_filt.angle < -50.0f)
        {
            run_flag = 0;

            angle_pid.integral = 0;
            speed_pid.integral = 0;
            turn_pid.integral = 0;

            angle_pid.output = 0;
            speed_pid.output = 0;
            turn_pid.output = 0;
        }

        if (run_flag)
        {
            motor_set_speed(1, left_pwm);
            motor_set_speed(2, right_pwm);
        }
        else
        {
            motor_set_speed(1, 0);
            motor_set_speed(2, 0);
        }
    }

    speed_div++;
    if (speed_div >= 50)
    {
        float x_speed = 0.0f;
        float y_speed = 0.0f;

        speed_div = 0;

        left_speed = encoder_get(1) / 44.0f / 0.05f / 9.27666f;
        right_speed = encoder_get(2) / 44.0f / 0.05f / 9.27666f;

        speed_meas = (left_speed + right_speed) * 0.5f;
        speed_diff = left_speed - right_speed;

        if (nrf_rx_flag)
        {
            x_speed = x_data * 0.3f + x_temp * 0.7f;
            y_speed = y_data * 0.3f + y_temp * 0.7f;

            x_temp = x_speed;
            y_temp = y_speed;
        }
        else
        {
            x_temp *= 0.9f;
            y_temp *= 0.9f;
        }

        speed_target = y_temp / 75.0f;
        turn_out = x_temp / 25.0f;

        uint8_t vision_alive =
            vision_valid &&
            ((xTaskGetTickCount() - vision_last_tick) < pdMS_TO_TICKS(VISION_TIMEOUT_MS));

        if (vision_alive)
        {
            speed_target = vision_speed_target;
            turn_out = vision_turn_target;
        }
        else
        {
            speed_target *= 0.9f;
            turn_out *= 0.85f;
            vision_valid = 0;
        }

        if (run_flag)
        {
            angle_target_dynamic = angle_target + speed_pid.output;
            pid_calc(&speed_pid, speed_target, speed_meas);

            pid_calc(&turn_pid, turn_out, speed_diff);
        }
    }
}
