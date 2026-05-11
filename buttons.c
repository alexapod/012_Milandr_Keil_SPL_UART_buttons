#include "buttons.h"
#include "system.h"

// Статические переменные для хранения предыдущего состояния
static uint8_t sw1_was = 0;
static uint8_t sw2_was = 0;
static uint8_t sw3_was = 0;
static uint8_t sw4_was = 0;
static uint8_t sw5_was = 0;

void buttons_init(void)
{
    RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTB | RST_CLK_PCLK_PORTC | RST_CLK_PCLK_PORTE, ENABLE);

    PORT_InitTypeDef portInit;
    PORT_StructInit(&portInit);

    portInit.PORT_OE     = PORT_OE_IN;
    portInit.PORT_MODE   = PORT_MODE_DIGITAL;
    portInit.PORT_PULL_UP    = PORT_PULL_UP_OFF;
    portInit.PORT_PULL_DOWN  = PORT_PULL_DOWN_ON;
    portInit.PORT_SPEED  = PORT_SPEED_FAST;

    // SW1 (PC2)
    portInit.PORT_Pin = PIN_BTN_SW1;
    PORT_Init(PORT_BTN_SW1, &portInit);

    // SW2 (PB5), SW5 (PB6)
    portInit.PORT_Pin = PIN_BTN_SW2 | PIN_BTN_SW5;
    PORT_Init(PORT_BTN_SW2, &portInit);

    // SW3 (PE1), SW4 (PE3)
    portInit.PORT_Pin = PIN_BTN_SW3 | PIN_BTN_SW4;
    PORT_Init(PORT_BTN_SW3, &portInit);
}

// Макрос упрощён — только для короткого нажатия
#define CHECK_EVENT(now, was, pin, port) \
    do { \
        uint8_t now = BTN_PRESSED(port, pin); \
        uint8_t event = (now && !was) ? BTN_EVENT_PRESSED : BTN_EVENT_NONE; \
        was = now; \
        return event; \
    } while(0)

btn_event_t button_get_event_SW1(void)
{
    CHECK_EVENT(sw1_now, sw1_was, PIN_BTN_SW1, PORT_BTN_SW1);
}

btn_event_t button_get_event_SW2(void)
{
    CHECK_EVENT(sw2_now, sw2_was, PIN_BTN_SW2, PORT_BTN_SW2);
}

btn_event_t button_get_event_SW3(void)
{
    CHECK_EVENT(sw3_now, sw3_was, PIN_BTN_SW3, PORT_BTN_SW3);
}

btn_event_t button_get_event_SW4(void)
{
    CHECK_EVENT(sw4_now, sw4_was, PIN_BTN_SW4, PORT_BTN_SW4);
}

btn_event_t button_get_event_SW5(void)
{
    CHECK_EVENT(sw5_now, sw5_was, PIN_BTN_SW5, PORT_BTN_SW5);
}

// Чтение текущего состояния
uint8_t button_get_state_SW1(void) { return BTN_PRESSED(PORT_BTN_SW1, PIN_BTN_SW1); }
uint8_t button_get_state_SW2(void) { return BTN_PRESSED(PORT_BTN_SW2, PIN_BTN_SW2); }
uint8_t button_get_state_SW3(void) { return BTN_PRESSED(PORT_BTN_SW3, PIN_BTN_SW3); }
uint8_t button_get_state_SW4(void) { return BTN_PRESSED(PORT_BTN_SW4, PIN_BTN_SW4); }
uint8_t button_get_state_SW5(void) { return BTN_PRESSED(PORT_BTN_SW5, PIN_BTN_SW5); }