#ifndef __NRF24L01_H
#define __NRF24L01_H

#include "SYSTEM/sys/sys.h"
#include "BSP/NRF24L01/myspi.h"
#include "FreeRTOS.h"
#include "task.h"

/*---------- NRF24L01 基本寄存器 ----------*/
#define NRF_REG_CONFIG 0x00
#define NRF_REG_EN_AA 0x01
#define NRF_REG_EN_RXADDR 0x02
#define NRF_REG_SETUP_AW 0x03
#define NRF_REG_SETUP_RETR 0x04
#define NRF_REG_RF_CH 0x05
#define NRF_REG_RF_SETUP 0x06
#define NRF_REG_STATUS 0x07
#define NRF_REG_OBSERVE_TX 0x08
#define NRF_REG_RPD 0x09
#define NRF_REG_RX_ADDR_P0 0x0A
#define NRF_REG_TX_ADDR 0x10
#define NRF_REG_RX_PW_P0 0x11
#define NRF_REG_FIFO_STATUS 0x17
#define NRF_REG_DYNPD 0x1C
#define NRF_REG_FEATURE 0x1D

/*---------- 指令 ----------*/
#define NRF_CMD_R_REGISTER 0x00 // 读寄存器  0b000AAAAA(需要附加地址)
#define NRF_CMD_W_REGISTER 0x20 // 写寄存器 0b001AAAAA(需要附加地址)
#define NRF_CMD_R_RX_PAYLOAD 0x61
#define NRF_CMD_W_TX_PAYLOAD 0xA0
#define NRF_CMD_FLUSH_TX 0xE1
#define NRF_CMD_FLUSH_RX 0xE2
#define NRF_CMD_REUSE_TX_PL 0xE3
#define NRF_CMD_R_RX_PL_WID 0x60
#define NRF_CMD_W_ACK_PAYLOAD 0xA8 // + pipe #
#define NRF_CMD_W_TX_PAYLOAD_NOACK 0xB0
#define NRF_CMD_NOP 0xFF
#define NRF_CMD_ACTIVATE 0x50
#define NRF_CMD_ACTIVATE_VALUE 0x73

#pragma pack(1)
typedef struct
{
    uint8_t head;
    int16_t x;
    int16_t y;
    uint8_t tail;
} NRF_Recv_Packet_t;
#pragma pack()

extern volatile float x_data;
extern volatile float y_data;
extern volatile uint8_t nrf_rx_flag;

uint8_t nrf24l01_transmit(uint8_t *pData, uint8_t len);
uint8_t nrf24l01_receive(uint8_t *pData, uint8_t *plen);
void nrf24l01_init(void);
void nrf24l01_enter_rx_mode(void);
void nrf_task(void *pvParameters);

/*---------- 返回值 ----------*/
#define NRF_OK 0
#define NRF_ERR 1
#define NRF_MAX_TX 32 // NRF24L01 最大负载 32 字节

#endif
