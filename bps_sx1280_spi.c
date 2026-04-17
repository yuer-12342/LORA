#include "bps_sx1280_spi.h"
#include "bps_spi_sw.h"
#include "bps_gpio.h"

static stc_spi_sw_dev_t s_stcSx1280SpiDev;

void SX1280_SPI_Init(void)
{
    s_stcSx1280SpiDev.sck_port  = SX1280_SPI_SCK_PORT;
    s_stcSx1280SpiDev.sck_pin   = SX1280_SPI_SCK_PIN;
    s_stcSx1280SpiDev.mosi_port = SX1280_SPI_MOSI_PORT;
    s_stcSx1280SpiDev.mosi_pin  = SX1280_SPI_MOSI_PIN;
    s_stcSx1280SpiDev.miso_port = SX1280_SPI_MISO_PORT;
    s_stcSx1280SpiDev.miso_pin  = SX1280_SPI_MISO_PIN;
    s_stcSx1280SpiDev.mode      = SPI_SW_MODE0;
    s_stcSx1280SpiDev.delay_us  = 1;

    SPI_SW_Init(&s_stcSx1280SpiDev);
    SPI_SW_SetMode(&s_stcSx1280SpiDev, SPI_SW_MODE0);
}

void SX1280_SPI_CS_Low(void)
{
    SPI_SW_CS_Low(SX1280_CS_PORT, SX1280_CS_PIN);
}

void SX1280_SPI_CS_High(void)
{
    SPI_SW_CS_High(SX1280_CS_PORT, SX1280_CS_PIN);
}

uint8_t SX1280_SPI_ReadWriteByte(uint8_t txData)
{
    return SPI_SW_TransferByte(&s_stcSx1280SpiDev, txData);
}

void SX1280_SPI_WriteBuffer(const uint8_t *pData, uint32_t len)
{
    SPI_SW_WriteBytes(&s_stcSx1280SpiDev, pData, len);
}

void SX1280_SPI_ReadBuffer(uint8_t *pData, uint32_t len)
{
    while (len--) {
        *pData++ = SPI_SW_TransferByte(&s_stcSx1280SpiDev, 0xFF);
    }
}

uint8_t SX1280_IsBusy(void)
{
    return (GPIO_PA05_READ() != 0u);
}

void SX1280_Reset(void)
{
    BSP_Periph_HardwareReset();
}