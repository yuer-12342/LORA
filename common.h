#ifndef __COMMON_H__
#define __COMMON_H__

#include "ddl.h"
#include "gpio.h"
#include "sysctrl.h"
#include "spi.h"
#include "flash.h"

#define DELAY_MS(ms)   DDL_Delay1ms(ms)
#define DELAY_US(us)   DDL_Delay10us(((us) + 9) / 10)

/* ==================== SX1280 SPI 引脚 ==================== */
#define SX1280_SPI_SCK_PORT     GPIOA
#define SX1280_SPI_SCK_PIN      GPIO_PIN_03
#define SX1280_SPI_MOSI_PORT    GPIOA
#define SX1280_SPI_MOSI_PIN     GPIO_PIN_02
#define SX1280_SPI_MISO_PORT    GPIOA
#define SX1280_SPI_MISO_PIN     GPIO_PIN_01

#define SX1280_CS_PORT          GPIOA
#define SX1280_CS_PIN           GPIO_PIN_00

#define SX1280_BUSY_PORT        GPIOA
#define SX1280_BUSY_PIN         GPIO_PIN_05

#define SX1280_RST_PORT         GPIOA
#define SX1280_RST_PIN          GPIO_PIN_08

#define SX1280_DIO1_PORT        GPIOA
#define SX1280_DIO1_PIN         GPIO_PIN_15

/* ==================== TFT SPI 引脚 ==================== */
#define TFT_SPI_SCK_PORT        GPIOA
#define TFT_SPI_SCK_PIN         GPIO_PIN_10
#define TFT_SPI_MOSI_PORT       GPIOA
#define TFT_SPI_MOSI_PIN        GPIO_PIN_11

#define TFT_CS_PORT             GPIOA
#define TFT_CS_PIN              GPIO_PIN_04

#define TFT_DC_PORT             GPIOA
#define TFT_DC_PIN              GPIO_PIN_07

#define TFT_RST_PORT            GPIOA
#define TFT_RST_PIN             GPIO_PIN_08  /* 与 SX1280 共用 */

/* ==================== 板载资源 ==================== */
#define LED_PORT                GPIOA
#define LED_PIN                 GPIO_PIN_06

#define KEY1_PORT               GPIOA
#define KEY1_PIN                GPIO_PIN_12

/* ==================== 共用复位 ==================== */
#define PERIPH_RST_PORT         GPIOA
#define PERIPH_RST_PIN          GPIO_PIN_08

#endif