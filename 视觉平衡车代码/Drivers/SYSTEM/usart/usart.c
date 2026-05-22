#include "usart.h"

#if 1

#if (__ARMCC_VERSION >= 6010050)
__asm(".global __use_no_semihosting\n\t");
__asm(".global __ARM_use_no_argv \n\t");
#else
#pragma import(__use_no_semihosting)

struct __FILE
{
    int handle;
};
#endif

int _ttywrch(int ch)
{
    ch = ch;
    return ch;
}

void _sys_exit(int x)
{
    x = x;
}

char *_sys_command_string(char *cmd, int len)
{
    return NULL;
}

FILE __stdout;

int fputc(int ch, FILE *f)
{
    while ((USART1->SR & 0X40) == 0)
        ;
    USART1->DR = (uint8_t)ch;
    return ch;
}
#endif

UART_HandleTypeDef g_uart1_handle;
UART_HandleTypeDef g_uart2_handle;

uint8_t g_usart1_rx_byte = 0;
uint8_t g_usart2_rx_byte = 0;

char usart1_buf[64];
volatile uint8_t usart1_index = 0;
volatile uint8_t usart1_line_ready = 0;

char g_usart2_cmd_buf[64];
volatile uint8_t g_usart2_cmd_ready = 0;
static uint8_t g_usart2_cmd_index = 0;

#define USART1_RX_BUF_SIZE 128

void usart_init(uint32_t baudrate)
{
    g_uart1_handle.Instance = USART1;
    g_uart1_handle.Init.BaudRate = baudrate;
    g_uart1_handle.Init.WordLength = UART_WORDLENGTH_8B;
    g_uart1_handle.Init.StopBits = UART_STOPBITS_1;
    g_uart1_handle.Init.Parity = UART_PARITY_NONE;
    g_uart1_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    g_uart1_handle.Init.Mode = UART_MODE_TX_RX;
    HAL_UART_Init(&g_uart1_handle);

    HAL_UART_Receive_IT(&g_uart1_handle, &g_usart1_rx_byte, 1);
}

void usart2_init(uint32_t baudrate)
{
    g_uart2_handle.Instance = USART2;
    g_uart2_handle.Init.BaudRate = baudrate;
    g_uart2_handle.Init.WordLength = UART_WORDLENGTH_8B;
    g_uart2_handle.Init.StopBits = UART_STOPBITS_1;
    g_uart2_handle.Init.Parity = UART_PARITY_NONE;
    g_uart2_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    g_uart2_handle.Init.Mode = UART_MODE_TX_RX;
    HAL_UART_Init(&g_uart2_handle);

    HAL_UART_Receive_IT(&g_uart2_handle, &g_usart2_rx_byte, 1);
}

void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    if (huart->Instance == USART1)
    {
        __HAL_RCC_USART1_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();

        gpio_init_struct.Pin = GPIO_PIN_9;
        gpio_init_struct.Mode = GPIO_MODE_AF_PP;
        gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOA, &gpio_init_struct);

        gpio_init_struct.Pin = GPIO_PIN_10;
        gpio_init_struct.Mode = GPIO_MODE_AF_INPUT;
        gpio_init_struct.Pull = GPIO_PULLUP;
        HAL_GPIO_Init(GPIOA, &gpio_init_struct);

        HAL_NVIC_SetPriority(USART1_IRQn, 3, 3);
        HAL_NVIC_EnableIRQ(USART1_IRQn);
    }
    else if (huart->Instance == USART2)
    {
        __HAL_RCC_USART2_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();

        /* PA2 TX */
        gpio_init_struct.Pin = GPIO_PIN_2;
        gpio_init_struct.Mode = GPIO_MODE_AF_PP;
        gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOA, &gpio_init_struct);

        /* PA3 RX */
        gpio_init_struct.Pin = GPIO_PIN_3;
        gpio_init_struct.Mode = GPIO_MODE_AF_INPUT;
        gpio_init_struct.Pull = GPIO_PULLUP;
        HAL_GPIO_Init(GPIOA, &gpio_init_struct);

        HAL_NVIC_SetPriority(USART2_IRQn, 3, 3);
        HAL_NVIC_EnableIRQ(USART2_IRQn);
    }
}

void USART1_IRQHandler(void)
{
    HAL_UART_IRQHandler(&g_uart1_handle);
}

void USART2_IRQHandler(void)
{
    HAL_UART_IRQHandler(&g_uart2_handle);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        uint8_t ch = g_usart1_rx_byte;

        if (usart1_line_ready == 0)
        {
            if (ch == '\r' || ch == '\n')
            {
                if (usart1_index > 0)
                {
                    usart1_buf[usart1_index] = '\0';
                    usart1_line_ready = 1;
                    usart1_index = 0;
                }
            }
            else
            {
                if (usart1_index < sizeof(usart1_buf) - 1)
                {
                    usart1_buf[usart1_index++] = ch;
                }
                else
                {
                    usart1_index = 0;
                }
            }
        }

        HAL_UART_Receive_IT(&g_uart1_handle, &g_usart1_rx_byte, 1);
    }
    else if (huart->Instance == USART2)
    {
        uint8_t ch = g_usart2_rx_byte;

        if (g_usart2_cmd_ready == 0)
        {
            if (ch == '\r' || ch == '\n')
            {
                if (g_usart2_cmd_index > 0)
                {
                    g_usart2_cmd_buf[g_usart2_cmd_index] = '\0';
                    g_usart2_cmd_ready = 1;
                    g_usart2_cmd_index = 0;
                }
            }
            else
            {
                if (g_usart2_cmd_index < sizeof(g_usart2_cmd_buf) - 1)
                {
                    g_usart2_cmd_buf[g_usart2_cmd_index++] = ch;
                }
                else
                {
                    g_usart2_cmd_index = 0; // 溢出后清零
                }
            }
        }

        HAL_UART_Receive_IT(&g_uart2_handle, &g_usart2_rx_byte, 1);
    }
}

void usart1_send_string(char *str)
{
    HAL_UART_Transmit(&g_uart1_handle, (uint8_t *)str, strlen(str), 100);
}

void usart2_send_string(char *str)
{
    HAL_UART_Transmit(&g_uart2_handle, (uint8_t *)str, strlen(str), 100);
}
