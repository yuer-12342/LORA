#ifndef __BSP_SX1280_SPI_H__
#define __BSP_SX1280_SPI_H__

#include "common.h"

void SX1280_SPI_Init(void);
void SX1280_SPI_CS_Low(void);
void SX1280_SPI_CS_High(void);
uint8_t SX1280_SPI_ReadWriteByte(uint8_t txData);
void SX1280_SPI_WriteBuffer(const uint8_t *pData, uint32_t len);
void SX1280_SPI_ReadBuffer(uint8_t *pData, uint32_t len);
uint8_t SX1280_IsBusy(void);
void SX1280_Reset(void);

#endif