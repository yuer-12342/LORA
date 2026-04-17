#ifndef __BSP_SPI_SW_H__
#define __BSP_SPI_SW_H__

#include "common.h"

typedef enum {
    SPI_SW_MODE0 = 0,
    SPI_SW_MODE1,
    SPI_SW_MODE2,
    SPI_SW_MODE3
} spi_sw_mode_t;

typedef struct {
    GPIO_TypeDef *sck_port;
    uint16_t      sck_pin;
    GPIO_TypeDef *mosi_port;
    uint16_t      mosi_pin;
    GPIO_TypeDef *miso_port;
    uint16_t      miso_pin;
    spi_sw_mode_t mode;
    uint32_t      delay_us;
} stc_spi_sw_dev_t;

void SPI_SW_Init(stc_spi_sw_dev_t *pstcDev);
void SPI_SW_SetMode(stc_spi_sw_dev_t *pstcDev, spi_sw_mode_t mode);
void SPI_SW_SetSpeed(stc_spi_sw_dev_t *pstcDev, uint32_t speed_hz);
uint8_t SPI_SW_TransferByte(stc_spi_sw_dev_t *pstcDev, uint8_t txData);
void SPI_SW_WriteByte(stc_spi_sw_dev_t *pstcDev, uint8_t txData);
void SPI_SW_WriteBytes(stc_spi_sw_dev_t *pstcDev, const uint8_t *pData, uint32_t len);
void SPI_SW_CS_Low(GPIO_TypeDef *port, uint16_t pin);
void SPI_SW_CS_High(GPIO_TypeDef *port, uint16_t pin);

#endif