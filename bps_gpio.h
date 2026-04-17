#ifndef __BSP_GPIO_H__
#define __BSP_GPIO_H__

#include "common.h"

void BSP_GPIO_Init(void);
void BSP_LED_On(void);
void BSP_LED_Off(void);
void BSP_LED_Toggle(void);
uint8_t BSP_KEY_IsPressed(void);
void BSP_Periph_HardwareReset(void);

#endif