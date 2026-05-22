#ifndef __USART_H
#define __USART_H

#include "./SYSTEM/sys/sys.h"
#include "stdio.h"
#include "string.h"

extern UART_HandleTypeDef g_uart1_handle;
extern UART_HandleTypeDef g_uart2_handle;

extern uint8_t g_usart1_rx_byte;
extern uint8_t g_usart2_rx_byte;

extern volatile uint8_t g_usart1_rx_flag;

/* 蓝牙命令接收缓冲 */
extern char g_usart2_cmd_buf[64];
extern volatile uint8_t g_usart2_cmd_ready;

extern char usart1_buf[64];
extern volatile uint8_t usart1_line_ready;

void usart_init(uint32_t bound);
void usart2_init(uint32_t bound);

void usart1_send_string(char *str);
void usart2_send_string(char *str);

int usart1_read_byte(uint8_t *ch);

#endif
