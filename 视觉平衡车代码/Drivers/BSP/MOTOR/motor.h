#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "./SYSTEM/sys/sys.h"

#define MOTOR_A_IN1_Pin GPIO_PIN_12
#define MOTOR_A_IN1_GPIO_Port GPIOB
#define MOTOR_A_IN2_Pin GPIO_PIN_13
#define MOTOR_A_IN2_GPIO_Port GPIOB

#define MOTOR_B_IN1_Pin GPIO_PIN_14
#define MOTOR_B_IN1_GPIO_Port GPIOB
#define MOTOR_B_IN2_Pin GPIO_PIN_15
#define MOTOR_B_IN2_GPIO_Port GPIOB

#define MOTOR_LEFT 1
#define MOTOR_RIGHT 2

void tim_pwm_init(uint16_t arr, uint16_t psc);
void motor_set_speed(uint8_t motor, int8_t pwm);

#endif
