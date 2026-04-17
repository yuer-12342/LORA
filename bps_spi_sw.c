#include "bps_spi_sw.h"

#define GPIO_WRITE_PIN(port, pin, val) \
    do { \
        if ((port) == GPIOA) { \
            if ((pin) == GPIO_PIN_00) { if (val) GPIO_PA00_SET(); else GPIO_PA00_RESET(); } \
            else if ((pin) == GPIO_PIN_01) { if (val) GPIO_PA01_SET(); else GPIO_PA01_RESET(); } \
            else if ((pin) == GPIO_PIN_02) { if (val) GPIO_PA02_SET(); else GPIO_PA02_RESET(); } \
            else if ((pin) == GPIO_PIN_03) { if (val) GPIO_PA03_SET(); else GPIO_PA03_RESET(); } \
            else if ((pin) == GPIO_PIN_04) { if (val) GPIO_PA04_SET(); else GPIO_PA04_RESET(); } \
            else if ((pin) == GPIO_PIN_05) { if (val) GPIO_PA05_SET(); else GPIO_PA05_RESET(); } \
            else if ((pin) == GPIO_PIN_06) { if (val) GPIO_PA06_SET(); else GPIO_PA06_RESET(); } \
            else if ((pin) == GPIO_PIN_07) { if (val) GPIO_PA07_SET(); else GPIO_PA07_RESET(); } \
            else if ((pin) == GPIO_PIN_08) { if (val) GPIO_PA08_SET(); else GPIO_PA08_RESET(); } \
            else if ((pin) == GPIO_PIN_09) { if (val) GPIO_PA09_SET(); else GPIO_PA09_RESET(); } \
            else if ((pin) == GPIO_PIN_10) { if (val) GPIO_PA10_SET(); else GPIO_PA10_RESET(); } \
            else if ((pin) == GPIO_PIN_11) { if (val) GPIO_PA11_SET(); else GPIO_PA11_RESET(); } \
            else if ((pin) == GPIO_PIN_12) { if (val) GPIO_PA12_SET(); else GPIO_PA12_RESET(); } \
            else if ((pin) == GPIO_PIN_13) { if (val) GPIO_PA13_SET(); else GPIO_PA13_RESET(); } \
            else if ((pin) == GPIO_PIN_14) { if (val) GPIO_PA14_SET(); else GPIO_PA14_RESET(); } \
            else if ((pin) == GPIO_PIN_15) { if (val) GPIO_PA15_SET(); else GPIO_PA15_RESET(); } \
        } \
    } while(0)

#define GPIO_READ_PIN(port, pin) \
    (((port) == GPIOA) ? \
        ((pin) == GPIO_PIN_00 ? GPIO_PA00_READ() : \
         (pin) == GPIO_PIN_01 ? GPIO_PA01_READ() : \
         (pin) == GPIO_PIN_02 ? GPIO_PA02_READ() : \
         (pin) == GPIO_PIN_03 ? GPIO_PA03_READ() : \
         (pin) == GPIO_PIN_04 ? GPIO_PA04_READ() : \
         (pin) == GPIO_PIN_05 ? GPIO_PA05_READ() : \
         (pin) == GPIO_PIN_06 ? GPIO_PA06_READ() : \
         (pin) == GPIO_PIN_07 ? GPIO_PA07_READ() : \
         (pin) == GPIO_PIN_08 ? GPIO_PA08_READ() : \
         (pin) == GPIO_PIN_09 ? GPIO_PA09_READ() : \
         (pin) == GPIO_PIN_10 ? GPIO_PA10_READ() : \
         (pin) == GPIO_PIN_11 ? GPIO_PA11_READ() : \
         (pin) == GPIO_PIN_12 ? GPIO_PA12_READ() : \
         (pin) == GPIO_PIN_13 ? GPIO_PA13_READ() : \
         (pin) == GPIO_PIN_14 ? GPIO_PA14_READ() : \
         (pin) == GPIO_PIN_15 ? GPIO_PA15_READ() : 0) : 0)

void SPI_SW_Init(stc_spi_sw_dev_t *pstcDev)
{
    stc_gpio_init_t stcInit;
    GPIO_StcInit(&stcInit);
    stcInit.u32Mode = GPIO_MD_OUTPUT_PP;
    stcInit.u32PullUp = GPIO_PULL_NONE;

    /* SCK */
    stcInit.u32Pin = pstcDev->sck_pin;
    stcInit.bOutputValue = (pstcDev->mode == SPI_SW_MODE0 || pstcDev->mode == SPI_SW_MODE1) ? FALSE : TRUE;
    GPIO_Init(pstcDev->sck_port, &stcInit);

    /* MOSI */
    stcInit.u32Pin = pstcDev->mosi_pin;
    stcInit.bOutputValue = FALSE;
    GPIO_Init(pstcDev->mosi_port, &stcInit);

    /* MISO (ÊäÈë) */
    if (pstcDev->miso_port != NULL) {
        stcInit.u32Mode = GPIO_MD_INPUT;
        stcInit.u32Pin = pstcDev->miso_pin;
        GPIO_Init(pstcDev->miso_port, &stcInit);
    }
}

void SPI_SW_SetMode(stc_spi_sw_dev_t *pstcDev, spi_sw_mode_t mode)
{
    pstcDev->mode = mode;
    if (mode == SPI_SW_MODE0 || mode == SPI_SW_MODE1)
        GPIO_WRITE_PIN(pstcDev->sck_port, pstcDev->sck_pin, 0);
    else
        GPIO_WRITE_PIN(pstcDev->sck_port, pstcDev->sck_pin, 1);
}

void SPI_SW_SetSpeed(stc_spi_sw_dev_t *pstcDev, uint32_t speed_hz)
{
    pstcDev->delay_us = 500000UL / speed_hz;
    if (pstcDev->delay_us == 0) pstcDev->delay_us = 1;
}

uint8_t SPI_SW_TransferByte(stc_spi_sw_dev_t *pstcDev, uint8_t txData)
{
    uint8_t rxData = 0;
    uint8_t cpol = (pstcDev->mode == SPI_SW_MODE2 || pstcDev->mode == SPI_SW_MODE3) ? 1 : 0;
    uint8_t cpha = (pstcDev->mode == SPI_SW_MODE1 || pstcDev->mode == SPI_SW_MODE3) ? 1 : 0;

    for (int i = 0; i < 8; i++) {
        if (cpha == 0) {
            GPIO_WRITE_PIN(pstcDev->mosi_port, pstcDev->mosi_pin, (txData & 0x80) ? 1 : 0);
            txData <<= 1;
        }

        GPIO_WRITE_PIN(pstcDev->sck_port, pstcDev->sck_pin, !cpol);
        DELAY_US(pstcDev->delay_us);

        if (cpha == 1) {
            GPIO_WRITE_PIN(pstcDev->mosi_port, pstcDev->mosi_pin, (txData & 0x80) ? 1 : 0);
            txData <<= 1;
        }

        rxData <<= 1;
        if (pstcDev->miso_port != NULL && GPIO_READ_PIN(pstcDev->miso_port, pstcDev->miso_pin))
            rxData |= 1;

        GPIO_WRITE_PIN(pstcDev->sck_port, pstcDev->sck_pin, cpol);
        DELAY_US(pstcDev->delay_us);
    }
    return rxData;
}

void SPI_SW_WriteByte(stc_spi_sw_dev_t *pstcDev, uint8_t txData)
{
    SPI_SW_TransferByte(pstcDev, txData);
}

void SPI_SW_WriteBytes(stc_spi_sw_dev_t *pstcDev, const uint8_t *pData, uint32_t len)
{
    while (len--) {
        SPI_SW_WriteByte(pstcDev, *pData++);
    }
}

void SPI_SW_CS_Low(GPIO_TypeDef *port, uint16_t pin)
{
    GPIO_WRITE_PIN(port, pin, 0);
}

void SPI_SW_CS_High(GPIO_TypeDef *port, uint16_t pin)
{
    GPIO_WRITE_PIN(port, pin, 1);
}