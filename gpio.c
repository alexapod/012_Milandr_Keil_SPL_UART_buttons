#include "gpio.h"
#include "system.h"

volatile uint8_t led1_enabled = 0;
volatile uint8_t led2_enabled = 0;
volatile uint8_t led3_enabled = 0;
volatile uint8_t led4_enabled = 0;

void init_GPIO(void)
{
    RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTB, ENABLE);

    PORT_InitTypeDef portInit;
    PORT_StructInit(&portInit);

    portInit.PORT_Pin   = LED_1 | LED_2 | LED_3 | LED_4;
    portInit.PORT_OE    = PORT_OE_OUT;
    portInit.PORT_FUNC  = PORT_FUNC_PORT;
    portInit.PORT_MODE  = PORT_MODE_DIGITAL;
    portInit.PORT_SPEED = PORT_SPEED_MAXFAST;

    PORT_Init(LED_PORT, &portInit);
}

void set_led_state(uint8_t led_num, uint8_t state)
{
    if (state)
        LED_ON(led_num);
    else
        LED_OFF(led_num);
}

void startup_animation(void)
{
    LED_OFF(LED_1 | LED_2 | LED_3 | LED_4);
    delay_ms(100);

    for (int i = 0; i < 3; i++)
    {
        LED_ON(LED_1);
        delay_ms(70);
        LED_ON(LED_2);
        delay_ms(70);
        LED_ON(LED_3);
        delay_ms(70);
        LED_ON(LED_4);
        delay_ms(70);

        LED_OFF(LED_1 | LED_2 | LED_3 | LED_4);
        delay_ms(100);
    }
}

void connect_animation(void)
{
    for (int i = 0; i < 3; i++)
    {
        LED_ON(LED_1 | LED_2 | LED_3 | LED_4);
        delay_ms(200);
        LED_OFF(LED_1 | LED_2 | LED_3 | LED_4);
        delay_ms(200);
    }
}