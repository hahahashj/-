#include "i2c.h"

I2C_HandleTypeDef hi2c1; // 定义 I2C 句柄

void MX_I2C1_Init(void)
{
    hi2c1.Instance = I2C1;
    hi2c1.Init.ClockSpeed = 100000; // 100kHz 标准模式
    hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
    hi2c1.Init.OwnAddress1 = 0; // 作为主机，从机地址不重要
    hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c1.Init.OwnAddress2 = 0;
    hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

    HAL_I2C_Init(&hi2c1);
}

// 如果需要，还可以添加 GPIO 初始化的回调函数
void HAL_I2C_MspInit(I2C_HandleTypeDef *i2cHandle)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if (i2cHandle->Instance == I2C1)
    {
        __HAL_RCC_AFIO_CLK_ENABLE();  // AFIO
        __HAL_RCC_GPIOB_CLK_ENABLE(); // I2C1 的引脚通常在 PB6(SCL), PB7(SDA)
        __HAL_RCC_I2C1_CLK_ENABLE();  // 使能 I2C1 时钟

        __HAL_AFIO_REMAP_I2C1_ENABLE(); // 把 I2C1 从 PB6/PB7 换到 PB8/PB9

        // 配置 I2C 引脚为复用开漏输出
        GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_OD; // 复用开漏输出
        GPIO_InitStruct.Pull = GPIO_PULLUP;     // 上拉
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
}
