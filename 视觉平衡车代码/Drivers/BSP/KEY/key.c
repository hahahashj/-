#include "key.h"

#define KEY1 HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1)
#define KEY2 HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0)
#define KEY3 HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5)
#define KEY4 HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4)

void key_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    // PB0 PB1
    GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // PA4 PA5
    GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

uint8_t key_scan(void)
{
    static uint8_t key_up = 1;

    if (KEY1 == GPIO_PIN_SET && KEY2 == GPIO_PIN_SET &&
        KEY3 == GPIO_PIN_SET && KEY4 == GPIO_PIN_SET)
        key_up = 1;

    if (key_up)
    {
        if (KEY1 == GPIO_PIN_RESET)
        {
            vTaskDelay(pdMS_TO_TICKS(10));
            if (KEY1 == GPIO_PIN_RESET)
            {
                key_up = 0;
                return 1;
            }
        }

        if (KEY2 == GPIO_PIN_RESET)
        {
            vTaskDelay(pdMS_TO_TICKS(10));
            if (KEY2 == GPIO_PIN_RESET)
            {
                key_up = 0;
                return 2;
            }
        }

        if (KEY3 == GPIO_PIN_RESET)
        {
            vTaskDelay(pdMS_TO_TICKS(10));
            if (KEY3 == GPIO_PIN_RESET)
            {
                key_up = 0;
                return 3;
            }
        }

        if (KEY4 == GPIO_PIN_RESET)
        {
            vTaskDelay(pdMS_TO_TICKS(10));
            if (KEY4 == GPIO_PIN_RESET)
            {
                key_up = 0;
                return 4;
            }
        }
    }

    return 0;
}
