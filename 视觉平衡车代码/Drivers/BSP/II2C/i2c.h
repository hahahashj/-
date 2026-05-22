#ifndef __I2C_H
#define __I2C_H

#include "./SYSTEM/sys/sys.h"

extern I2C_HandleTypeDef hi2c1;  // 声明外部变量
extern I2C_HandleTypeDef hi2c2;

void i2c_init(void);

#endif
