#include "myspi.h"

void myspi_init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();
    __HAL_AFIO_REMAP_SWJ_NOJTAG();

    GPIO_InitTypeDef GPIO_InitStruct;

    /* 2. CE (PA8)  - 输出，默认低电平 (RX/TX 关闭)          */
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET); // CE = 0

    /* 3. CSN (PA15) - 输出，默认高电平 (不选中)               */
    GPIO_InitStruct.Pin = GPIO_PIN_15;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET); // CSN = 1

    /* 4. SCK (PB3) - 输出，默认低电平                         */
    GPIO_InitStruct.Pin = GPIO_PIN_3;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_RESET); // SCK = 0

    /* 5. MOSI (PB5) - 输出，默认低电平                        */
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET); // MOSI = 0

    /* 6. MISO (PB4) - 输入，开启内部上拉（防止悬空）          */
    GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk; // 打开追踪单元
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk; // 开启计数器
}

uint8_t myspi_exchange(uint8_t output)
{
    uint8_t input = 0;

    for (int8_t bit = 7; bit >= 0; bit--)
    {
        if (output & (1 << bit))
            NRF_MOSI_HIGH();
        else
            NRF_MOSI_LOW();

        soft_spi_delay_us(1);
        NRF_SCK_HIGH();
        soft_spi_delay_us(1); // 短暂延时，确保数据稳定

        input <<= 1;
        if (NRF_MISO_READ())
            input |= 0x01; // 读取 MISO 的当前位

        NRF_SCK_LOW();
        soft_spi_delay_us(1); // 短暂延时，确保时钟
    }

    return input;
}

void myspi_write(uint8_t *buf, uint8_t len)
{
    while (len--)
        (void)myspi_exchange(*buf++);
}

void myspi_read(uint8_t *buf, uint8_t len)
{
    while (len--)
        *buf++ = myspi_exchange(0xFF);
}
