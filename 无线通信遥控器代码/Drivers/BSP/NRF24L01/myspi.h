#ifndef __MYSPI_H
#define __MYSPI_H

#include "SYSTEM/sys/sys.h"

#define NRF_CSN_LOW() (GPIOB->BRR = GPIO_PIN_12)   // CSN = 0
#define NRF_CSN_HIGH() (GPIOB->BSRR = GPIO_PIN_12) // CSN = 1

#define NRF_CE_LOW() (GPIOB->BRR = GPIO_PIN_11)   // CE = 0
#define NRF_CE_HIGH() (GPIOB->BSRR = GPIO_PIN_11) // CE = 1

#define NRF_SCK_LOW() (GPIOB->BRR = GPIO_PIN_13)   // SCK = 0
#define NRF_SCK_HIGH() (GPIOB->BSRR = GPIO_PIN_13) // SCK = 1

#define NRF_MOSI_LOW() (GPIOB->BRR = GPIO_PIN_15)   // MOSI = 0
#define NRF_MOSI_HIGH() (GPIOB->BSRR = GPIO_PIN_15) // MOSI = 1

#define NRF_MISO_READ() ((GPIOB->IDR & GPIO_PIN_14) ? 1 : 0) // 读取 MISO

/*--------------------------- 微秒延时 --------------------------------*/
static inline void soft_spi_delay_us(uint32_t us)
{
    /* DWT（Data Watchpoint & Trace）计数器是最省时的微秒延时方式，
       只要在启动函数里打开它：
           CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;   // 使能 DWT
           DWT->CYCCNT = 0;
           DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
       下面的实现基于 CPU 主频 (SystemCoreClock) */
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000);
    while ((DWT->CYCCNT - start) < ticks)
        __NOP();
}
void myspi_init(void);
void DWT_Init(void);
uint8_t myspi_exchange(uint8_t output);
void myspi_write(uint8_t *buf, uint8_t len);
void myspi_read(uint8_t *buf, uint8_t len);

#endif
