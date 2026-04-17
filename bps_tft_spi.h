#ifndef __BSP_TFT_SPI_H__
#define __BSP_TFT_SPI_H__

#include "common.h"

void TFT_SPI_Init(void);
void TFT_SPI_CS_Low(void);
void TFT_SPI_CS_High(void);
void TFT_SPI_DC_Low(void);
void TFT_SPI_DC_High(void);
void TFT_SPI_WriteByte(uint8_t data);
void TFT_SPI_WriteCommand(uint8_t cmd);
void TFT_SPI_WriteData(uint8_t data);
void TFT_SPI_WriteData16(uint16_t data);
void TFT_Reset(void);

#endif