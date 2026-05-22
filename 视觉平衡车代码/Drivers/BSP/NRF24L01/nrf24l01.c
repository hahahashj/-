#include "nrf24l01.h"

volatile float x_data = 0.0f;
volatile float y_data = 0.0f;
volatile uint8_t nrf_rx_flag = 0;

void nrf24l01_write_reg(uint8_t reg, uint8_t *pData, uint8_t len)
{
    uint8_t cmd = NRF_CMD_W_REGISTER | (reg & 0x1F);

    NRF_CSN_LOW();
    myspi_write(&cmd, 1); // 发送写寄存器命令(命令格式为前三位命令后5位reg地址)
    myspi_write(pData, len);
    NRF_CSN_HIGH();
}

void nrf24l01_read_reg(uint8_t reg, uint8_t *pData, uint8_t len)
{
    uint8_t cmd = NRF_CMD_R_REGISTER | (reg & 0x1F);

    NRF_CSN_LOW();
    myspi_write(&cmd, 1); // 读取寄存器命令
    myspi_read(pData, len);
    NRF_CSN_HIGH();
}

void nrf24l01_write_tx_payload(uint8_t *pData, uint8_t len)
{
    uint8_t cmd = NRF_CMD_W_TX_PAYLOAD;

    NRF_CSN_LOW();
    myspi_write(&cmd, 1); // 读取寄存器命令
    myspi_write(pData, len);
    NRF_CSN_HIGH();
}

void nrf24l01_read_rx_payload(uint8_t *pData, uint8_t len)
{
    uint8_t cmd = NRF_CMD_R_RX_PAYLOAD;
    NRF_CSN_LOW();
    myspi_write(&cmd, 1); // 读取寄存器命令
    myspi_read(pData, len);
    NRF_CSN_HIGH();
}

uint8_t nrf24l01_read_payload_width(void)
{
    uint8_t cmd = NRF_CMD_R_RX_PL_WID;
    uint8_t width;

    NRF_CSN_LOW();
    myspi_write(&cmd, 1);
    myspi_read(&width, 1);
    NRF_CSN_HIGH();

    return width;
}

void nrf24l01_flush_tx(void)
{
    uint8_t cmd = NRF_CMD_FLUSH_TX;

    NRF_CSN_LOW();
    myspi_write(&cmd, 1);
    NRF_CSN_HIGH();
}
void nrf24l01_flush_rx(void)
{
    uint8_t cmd = NRF_CMD_FLUSH_RX;

    NRF_CSN_LOW();
    myspi_write(&cmd, 1);
    NRF_CSN_HIGH();
}

uint8_t nrf24l01_get_status(void)
{
    uint8_t status;

    NRF_CSN_LOW();
    status = myspi_exchange(NRF_CMD_NOP); // nRF24L01 有一个特性：每次 SPI 通信的第一个字节，硬件会自动返回 STATUS 寄存器的值。
    NRF_CSN_HIGH();

    return status;
}

void nrf24l01_activate(void)
{
    uint8_t cmd = NRF_CMD_ACTIVATE;
    uint8_t data = NRF_CMD_ACTIVATE_VALUE;

    NRF_CSN_LOW();
    myspi_write(&cmd, 1);
    myspi_write(&data, 1);
    NRF_CSN_HIGH();
}
void nrf24l01_init(void)
{
    DWT_Init();
    myspi_init();
    nrf24l01_activate();

    NRF_CE_LOW();
    NRF_CSN_HIGH();
    soft_spi_delay_us(150);

    /* 2. 基本寄存器配置（可自行修改） */
    uint8_t cfg = 0x0B; // 0b00001011  : PWR_UP=1, PRIM_RX=0 (PTX), CRC=1 (2‑byte)
    nrf24l01_write_reg(NRF_REG_CONFIG, &cfg, 1);

    uint8_t en_aa = 0x3F; // 使能所有通道的自动应答
    nrf24l01_write_reg(NRF_REG_EN_AA, &en_aa, 1);

    uint8_t en_rxaddr = 0x03; // 只打开 Pipe0、Pipe1
    nrf24l01_write_reg(NRF_REG_EN_RXADDR, &en_rxaddr, 1);

    uint8_t aw = 0x03; // 地址宽度 5 bytes（0=3Byte,1=4Byte,2=5Byte）
    nrf24l01_write_reg(NRF_REG_SETUP_AW, &aw, 1);

    uint8_t setup_retr = 0x2F; // Auto‑Retransmit：等待 750 µs, 重传 15 次
    nrf24l01_write_reg(NRF_REG_SETUP_RETR, &setup_retr, 1);

    uint8_t rf_ch = 0x02; // RF频道 2（2.402 GHz）
    nrf24l01_write_reg(NRF_REG_RF_CH, &rf_ch, 1);

    uint8_t rf_setup = 0x0E; // 250 kbps? 这里设 2 Mbps, 0 dBm (0x0E)
    nrf24l01_write_reg(NRF_REG_RF_SETUP, &rf_setup, 1);

    /* 3. TX / RX 地址（双方必须相同） */
    uint8_t addr[5] = {0xE7, 0xE7, 0xE7, 0xE7, 0xE7};
    nrf24l01_write_reg(NRF_REG_TX_ADDR, addr, 5);
    nrf24l01_write_reg(NRF_REG_RX_ADDR_P0, addr, 5);

    /* 4. Payload 长度（这里使用固定长度 32Byte） */
    //    uint8_t pl_len = 32;
    //    nrf24l01_write_reg(NRF_REG_RX_PW_P0, &pl_len, 1);

    /* 5. 清除中断标志位 */
    uint8_t status_clear = 0x70; // RX_DR | TX_DS | MAX_RT = 1
    nrf24l01_write_reg(NRF_REG_STATUS, &status_clear, 1);

    /* 6. 使能动态负载功能（可选） */
    uint8_t feature = 0x04; // EN_DYN_ACK + EN_ACK_PAY + EN_DPL
    nrf24l01_write_reg(NRF_REG_FEATURE, &feature, 1);
    uint8_t dynpd = 0x01; // 只对 Pipe0 开启 DPL
    nrf24l01_write_reg(NRF_REG_DYNPD, &dynpd, 1);

    nrf24l01_flush_tx();
    nrf24l01_flush_rx();
    /* 7. 进入待机 (CE 仍保持低) */
    soft_spi_delay_us(150); // 再等几百微秒确保上电完成
}

void nrf24l01_enter_rx_mode(void)
{
    uint8_t cfg;
    nrf24l01_read_reg(NRF_REG_CONFIG, &cfg, 1);
    cfg |= (1 << 0); // PRIM_RX = 1 (0发1接)
    cfg |= (1 << 1); // PWR_UP = 1 (防止意外掉电后恢复到停机)
    nrf24l01_write_reg(NRF_REG_CONFIG, &cfg, 1);

    NRF_CE_HIGH();          // CE 拉高后设备进入 RX
    soft_spi_delay_us(130); // CE 高保持 >130 µs（进入 RX）
}

void nrf24l01_enter_tx_mode(void)
{
    uint8_t cfg;
    nrf24l01_read_reg(NRF_REG_CONFIG, &cfg, 1);
    cfg &= ~(1 << 0); // PRIM_RX = 0 (0发1接)
    cfg |= (1 << 1);  // PWR_UP = 1 (防止意外掉电后恢复到停机)
    nrf24l01_write_reg(NRF_REG_CONFIG, &cfg, 1);

    NRF_CE_LOW(); // CE 拉低后设备进入 TX
}

uint8_t nrf24l01_transmit(uint8_t *pData, uint8_t len)
{
    if (len > NRF_MAX_TX)
        len = NRF_MAX_TX;

    nrf24l01_enter_tx_mode();

    nrf24l01_flush_tx();

    /* 把负载写入 TX FIFO */
    nrf24l01_write_tx_payload(pData, len);

    NRF_CE_HIGH();
    soft_spi_delay_us(15); // CE 高保持 >10 µs
    NRF_CE_LOW();

    uint32_t timeout = HAL_GetTick() + 30;

    while (HAL_GetTick() < timeout)
    {
        uint8_t status = nrf24l01_get_status();

        if (status & (1 << 5))
        {
            uint8_t clr = (1 << 5); // TX_DS
            nrf24l01_write_reg(NRF_REG_STATUS, &clr, 1);
            return NRF_OK;
        }

        if (status & (1 << 4)) // MAX_RT (达到最大重传次数)
        {
            /* 清除 MAX_RT 标志并 Flush TX */
            uint8_t clr = (1 << 4);
            nrf24l01_write_reg(NRF_REG_STATUS, &clr, 1);
            nrf24l01_flush_tx();
            return NRF_ERR;
        }
    }

    nrf24l01_flush_tx();
    return NRF_ERR; // 超时
}

uint8_t nrf24l01_receive(uint8_t *pData, uint8_t *plen)
{
    uint8_t status = nrf24l01_get_status();

    if (status & (1 << 6))
    {
        uint8_t width = nrf24l01_read_payload_width();
        if (width > 32)
        {
            nrf24l01_flush_rx();
            return NRF_ERR;
        }
        nrf24l01_read_rx_payload(pData, width);
        *plen = width;

        uint8_t clr = (1 << 6);
        nrf24l01_write_reg(NRF_REG_STATUS, &clr, 1); // 清除 RX_DR 标志
        nrf24l01_flush_rx();
        return NRF_OK;
    }
    return NRF_ERR;
}

void nrf_task(void *pvParameters)
{
    NRF_Recv_Packet_t pkt;
    uint8_t len;
    TickType_t delay;
    TickType_t now;

    nrf24l01_enter_rx_mode();

    while (1)
    {
        now = xTaskGetTickCount();

        if (nrf24l01_receive((uint8_t *)&pkt, &len) == NRF_OK)
        {
            nrf_rx_flag = 1;
            if (len == sizeof(NRF_Recv_Packet_t) && pkt.head == 0xAA && pkt.tail == 0x55)
            {
                x_data = pkt.x;
                y_data = pkt.y;
            }
            delay = xTaskGetTickCount();
        }

        if (now - delay > 5000)
        {
            nrf_rx_flag = 0;
            x_data = 0.0f;
            y_data = 0.0f;
        }

        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
