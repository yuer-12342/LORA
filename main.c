#include "common.h"
#include "bps_gpio.h"
#include "bps_sx1280_spi.h"
#include "bps_tft_spi.h"

volatile uint8_t g_keyPressed = 0;


void PORTA_IRQHandler(void)   // 或 GPIOA_IRQHandler，取决于启动文件
{
    if (GPIO_IntFlagGet(KEY1_PORT, KEY1_PIN)) {
        GPIO_IntFlagClear(KEY1_PORT, KEY1_PIN);
        g_keyPressed = 1;
        BSP_LED_Toggle();  // 调试时可取消注释，用于确认中断是否触发
    }
}


static uint32_t Simulate_GetDistance(void)
{
    static uint32_t seed = 12345;
    seed = (seed * 1103515245 + 12345) & 0x7FFFFFFF;
    return 100 + (seed % 4901);
}

int32_t main(void)
{
    stc_sysctrl_clock_init_t stcClock = { SYSCTRL_CLK_SRC_RC48M_48M, SYSCTRL_HCLK_PRS_DIV1 };
    SYSCTRL_ClockInit(&stcClock);

    BSP_GPIO_Init();
    BSP_Periph_HardwareReset();

    SX1280_SPI_Init();
    TFT_SPI_Init();

    for (int i = 0; i < 3; i++) {
        BSP_LED_On();
        DELAY_MS(300);
        BSP_LED_Off();
        DELAY_MS(300);
    }

    while (1) {
        if (g_keyPressed) {
            g_keyPressed = 0;

            BSP_LED_On();
            DELAY_MS(1000);
            uint32_t distance = Simulate_GetDistance();
            BSP_LED_Off();

            uint32_t hundred = (distance / 100) % 10;
            DELAY_MS(500);
            for (uint32_t i = 0; i < hundred; i++) {
                BSP_LED_On();
                DELAY_MS(200);
                BSP_LED_Off();
                DELAY_MS(200);
            }
            DELAY_MS(1000);
        }
        DELAY_MS(10);
    }
}