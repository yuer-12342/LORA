#include "bps_tft_spi.h"
#include "bps_spi_sw.h"
#include "bps_gpio.h"

static stc_spi_sw_dev_t s_stcTftSpiDev;

void TFT_SPI_Init(void)
{
    s_stcTftSpiDev.sck_port  = TFT_SPI_SCK_PORT;
    s_stcTftSpiDev.sck_pin   = TFT_SPI_SCK_PIN;
    s_stcTftSpiDev.mosi_port = TFT_SPI_MOSI_PORT;
    s_stcTftSpiDev.mosi_pin  = TFT_SPI_MOSI_PIN;
    s_stcTftSpiDev.miso_port = NULL;    /* TFT 不需要 MISO */
    s_stcTftSpiDev.miso_pin  = 0;
    s_stcTftSpiDev.mode      = SPI_SW_MODE0;
    s_stcTftSpiDev.delay_us  = 0;

    /* 手动初始化 SCK 和 MOSI */
    stc_gpio_init_t stcInit;
    GPIO_StcInit(&stcInit);
    stcInit.u32Mode = GPIO_MD_OUTPUT_PP;
    stcInit.u32PullUp = GPIO_PULL_NONE;

    stcInit.u32Pin = TFT_SPI_SCK_PIN;
    stcInit.bOutputValue = FALSE;
    GPIO_Init(TFT_SPI_SCK_PORT, &stcInit);

    stcInit.u32Pin = TFT_SPI_MOSI_PIN;
    GPIO_Init(TFT_SPI_MOSI_PORT, &stcInit);

    SPI_SW_SetMode(&s_stcTftSpiDev, SPI_SW_MODE0);
}

void TFT_SPI_CS_Low(void)
{
    SPI_SW_CS_Low(TFT_CS_PORT, TFT_CS_PIN);
}

void TFT_SPI_CS_High(void)
{
    SPI_SW_CS_High(TFT_CS_PORT, TFT_CS_PIN);
}

void TFT_SPI_DC_Low(void)
{
    SPI_SW_CS_Low(TFT_DC_PORT, TFT_DC_PIN);
}

void TFT_SPI_DC_High(void)
{
    SPI_SW_CS_High(TFT_DC_PORT, TFT_DC_PIN);
}

void TFT_SPI_WriteByte(uint8_t data)
{
    SPI_SW_WriteByte(&s_stcTftSpiDev, data);
}

void TFT_SPI_WriteCommand(uint8_t cmd)
{
    TFT_SPI_DC_Low();
    TFT_SPI_CS_Low();
    SPI_SW_WriteByte(&s_stcTftSpiDev, cmd);
    TFT_SPI_CS_High();
}

void TFT_SPI_WriteData(uint8_t data)
{
    TFT_SPI_DC_High();
    TFT_SPI_CS_Low();
    SPI_SW_WriteByte(&s_stcTftSpiDev, data);
    TFT_SPI_CS_High();
}

void TFT_SPI_WriteData16(uint16_t data)
{
    TFT_SPI_WriteData(data >> 8);
    TFT_SPI_WriteData(data & 0xFF);
}

void TFT_Reset(void)
{
    BSP_Periph_HardwareReset();
}