#ifndef __NRF24L01_H
#define __NRF24L01_H

#include <stdint.h>
#include "SYSTEM/sys/sys.h"
#include "BSP/JOYSTICK/joystick.h"
#include "./SYSTEM/usart/usart.h"
#include "myspi.h"

/*---------- NRF24L01 registers ----------*/
#define NRF_REG_CONFIG       0x00
#define NRF_REG_EN_AA        0x01
#define NRF_REG_EN_RXADDR    0x02
#define NRF_REG_SETUP_AW     0x03
#define NRF_REG_SETUP_RETR   0x04
#define NRF_REG_RF_CH        0x05
#define NRF_REG_RF_SETUP     0x06
#define NRF_REG_STATUS       0x07
#define NRF_REG_OBSERVE_TX   0x08
#define NRF_REG_RPD          0x09
#define NRF_REG_RX_ADDR_P0   0x0A
#define NRF_REG_TX_ADDR      0x10
#define NRF_REG_RX_PW_P0     0x11
#define NRF_REG_FIFO_STATUS  0x17
#define NRF_REG_DYNPD        0x1C
#define NRF_REG_FEATURE      0x1D

/*---------- SPI commands ----------*/
#define NRF_CMD_R_REGISTER           0x00
#define NRF_CMD_W_REGISTER           0x20
#define NRF_CMD_R_RX_PAYLOAD         0x61
#define NRF_CMD_W_TX_PAYLOAD         0xA0
#define NRF_CMD_FLUSH_TX             0xE1
#define NRF_CMD_FLUSH_RX             0xE2
#define NRF_CMD_REUSE_TX_PL          0xE3
#define NRF_CMD_R_RX_PL_WID          0x60
#define NRF_CMD_W_ACK_PAYLOAD        0xA8
#define NRF_CMD_W_TX_PAYLOAD_NOACK   0xB0
#define NRF_CMD_NOP                  0xFF
#define NRF_CMD_ACTIVATE             0x50
#define NRF_CMD_ACTIVATE_VALUE       0x73

#define NRF_OK       0
#define NRF_ERR      1
#define NRF_MAX_TX   32

uint8_t nrf24l01_transmit(uint8_t *pData, uint8_t len);
uint8_t nrf24l01_receive(uint8_t *pData, uint8_t *plen);
void nrf24l01_init(void);
void nrf24l01_enter_rx_mode(void);
void nrf24l01_enter_tx_mode(void);
void nrf_task(void *pvParameters);

#endif
