#include "bps_gpio.h"
#include "interrupts_hc32l021.h" 
static void GPIO_ConfigPin(GPIO_TypeDef *GPIOx, uint16_t u16Pin, uint32_t u32Mode, uint32_t u32PullUp, boolean_t bOutVal)
{
    stc_gpio_init_t stcInit;
    GPIO_StcInit(&stcInit);
    stcInit.u32Pin = u16Pin;
    stcInit.u32Mode = u32Mode;
    stcInit.u32PullUp = u32PullUp;
    stcInit.u32ExternInt = GPIO_EXTI_NONE;
    stcInit.bOutputValue = bOutVal;
    GPIO_Init(GPIOx, &stcInit);
}

void BSP_GPIO_Init(void)
{
    /* 使能 GPIOA 时钟 */
    SYSCTRL_PeriphClockEnable(PeriphClockGpio);

    /* LED - 推挽输出，初始熄灭（高电平） */
    GPIO_ConfigPin(LED_PORT, LED_PIN, GPIO_MD_OUTPUT_PP, GPIO_PULL_NONE, TRUE);

    /* KEY1 - 输入，上拉，下降沿中断 */
    stc_gpio_init_t stcKeyInit;
    GPIO_StcInit(&stcKeyInit);
    stcKeyInit.u32Pin = KEY1_PIN;
    stcKeyInit.u32Mode = GPIO_MD_INT_INPUT;
    stcKeyInit.u32PullUp = GPIO_PULL_UP;
    stcKeyInit.u32ExternInt = GPIO_EXTI_FALLING;
    GPIO_Init(KEY1_PORT, &stcKeyInit);
		
		
    /* SX1280 控制引脚 */
    GPIO_ConfigPin(SX1280_CS_PORT, SX1280_CS_PIN, GPIO_MD_OUTPUT_PP, GPIO_PULL_NONE, TRUE);
    GPIO_ConfigPin(SX1280_BUSY_PORT, SX1280_BUSY_PIN, GPIO_MD_INPUT, GPIO_PULL_NONE, FALSE);
    GPIO_ConfigPin(SX1280_DIO1_PORT, SX1280_DIO1_PIN, GPIO_MD_INPUT, GPIO_PULL_NONE, FALSE);

    /* TFT 控制引脚 */
    GPIO_ConfigPin(TFT_CS_PORT, TFT_CS_PIN, GPIO_MD_OUTPUT_PP, GPIO_PULL_NONE, TRUE);
    GPIO_ConfigPin(TFT_DC_PORT, TFT_DC_PIN, GPIO_MD_OUTPUT_PP, GPIO_PULL_NONE, TRUE);

    /* 共用复位引脚 */
    GPIO_ConfigPin(PERIPH_RST_PORT, PERIPH_RST_PIN, GPIO_MD_OUTPUT_PP, GPIO_PULL_NONE, TRUE);

    /* 使能 GPIOA 中断 */
    // 直接使用 CMSIS 函数
		EnableNvic(PORTA_IRQn, IrqPriorityLevel3, TRUE);
	}

void BSP_LED_On(void)
{
    GPIO_PA06_SET();
}

void BSP_LED_Off(void)
{
    GPIO_PA06_RESET();
}

void BSP_LED_Toggle(void)
{
    if (GPIO_PA06_READ())
        GPIO_PA06_RESET();
    else
        GPIO_PA06_SET();
}

uint8_t BSP_KEY_IsPressed(void)
{
    return (GPIO_PA12_READ() == 0u);
}

void BSP_Periph_HardwareReset(void)
{
    GPIO_PA08_RESET();
    DELAY_MS(2);
    GPIO_PA08_SET();
    DELAY_MS(150);
}