#ifndef __I2C_H
#define __I2C_H

#include "stm32f1xx_hal.h"

extern I2C_HandleTypeDef hi2c1;  // 声明外部变量

void MX_I2C1_Init(void);  // I2C初始化函数

#endif
