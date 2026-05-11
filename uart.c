#include "uart.h"
#include "system.h"
#include "gpio.h"
#include "buttons.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

// Глобальные переменные UART
volatile uint8_t uart_ready = 0;
char uart_buffer[32] = {0};
volatile uint8_t buffer_index = 0;
volatile uint8_t uart_command_received = 0;

// Инициализация UART2 — ТОЛЬКО ПЕРЕДАЧА
void init_UART(void)
{
    RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTD | RST_CLK_PCLK_UART2, ENABLE);

    PORT_InitTypeDef portInit;
    PORT_StructInit(&portInit);

    portInit.PORT_Pin   = UART_RX | UART_TX;
    portInit.PORT_OE    = PORT_OE_IN;
    portInit.PORT_FUNC  = PORT_FUNC_ALTER;
    portInit.PORT_MODE  = PORT_MODE_DIGITAL;
    portInit.PORT_SPEED = PORT_SPEED_MAXFAST;

    PORT_Init(UART_PORT, &portInit);

    UART_BRGInit(MDR_UART2, UART_HCLKdiv1);

    UART_InitTypeDef uartInit;
    UART_StructInit(&uartInit);

    uartInit.UART_BaudRate            = 115200;
    uartInit.UART_WordLength          = UART_WordLength8b;
    uartInit.UART_StopBits            = UART_StopBits1;
    uartInit.UART_Parity              = UART_Parity_No;
    uartInit.UART_HardwareFlowControl = UART_HardwareFlowControl_RXE | UART_HardwareFlowControl_TXE;
    uartInit.UART_FIFOMode            = UART_FIFO_OFF;

    UART_Init(MDR_UART2, &uartInit);
    UART_Cmd(MDR_UART2, ENABLE);

    // Прерывания по приёму — ВЫКЛЮЧЕНЫ
    // UART_ITConfig и NVIC — убраны
}

// Инициализация кнопок
void init_BUTTONS(void)
{
    buttons_init();
}

// Опрос кнопок
// === Длинные нажатия ===
void poll_buttons(void)
{
    static uint32_t sw1_start = 0;
    static uint32_t sw2_start = 0;
    static uint32_t sw3_start = 0;
    static uint32_t sw4_start = 0;
    static uint32_t sw5_start = 0;

    static uint8_t sw1_pressed = 0;
    static uint8_t sw2_pressed = 0;
    static uint8_t sw3_pressed = 0;
    static uint8_t sw4_pressed = 0;
    static uint8_t sw5_pressed = 0;

    const uint32_t HOLD_TIME_MS = 1000;  // 1 секунда
    uint32_t now = ms_ticks;

    // --- SW1: PC2 ---
    if (button_get_state_SW1())
    {
        if (!sw1_pressed)
        {
            sw1_start = now;
            sw1_pressed = 1;
        }
        else if (sw1_pressed && (now - sw1_start) >= HOLD_TIME_MS)
        {
            // Бегущий огонь: вперёд и назад
            for (int cycle = 0; cycle < 2; cycle++)
            {
                LED_ON(LED_1); delay_ms(100); LED_OFF(LED_1);
                LED_ON(LED_2); delay_ms(100); LED_OFF(LED_2);
                LED_ON(LED_3); delay_ms(100); LED_OFF(LED_3);
                LED_ON(LED_4); delay_ms(100); LED_OFF(LED_4);

                LED_ON(LED_3); delay_ms(100); LED_OFF(LED_3);
                LED_ON(LED_2); delay_ms(100); LED_OFF(LED_2);
                LED_ON(LED_1); delay_ms(100); LED_OFF(LED_1);
            }
            if (uart_ready)
                send_string("BTN SW1 LONG: Running light animation\r\n> ");
            sw1_pressed = 0;
        }
    }
    else
    {
        if (sw1_pressed && (now - sw1_start) < HOLD_TIME_MS)
        {
            led1_enabled = led2_enabled = led3_enabled = led4_enabled ^= 1;
            set_led_state(LED_1 | LED_2 | LED_3 | LED_4, led1_enabled);
            if (uart_ready)
            {
                send_string("BTN SW1 pressed. ALL LEDs: ");
                send_string(led1_enabled ? "ON" : "OFF");
                send_string("\r\n> ");
            }
        }
        sw1_pressed = 0;
    }

    // --- SW2: PB5 ---
    if (button_get_state_SW2())
    {
        if (!sw2_pressed)
        {
            sw2_start = now;
            sw2_pressed = 1;
        }
        else if (sw2_pressed && (now - sw2_start) >= HOLD_TIME_MS)
        {
            // Мигание LED2
            for (int i = 0; i < 3; i++)
            {
                LED_ON(LED_2); delay_ms(150);
                LED_OFF(LED_2); delay_ms(150);
            }
            if (uart_ready)
                send_string("BTN SW2 LONG: Blink LED2 3 times\r\n> ");
            sw2_pressed = 0;
        }
    }
    else
    {
        if (sw2_pressed && (now - sw2_start) < HOLD_TIME_MS)
        {
            led2_enabled ^= 1;
            set_led_state(LED_2, led2_enabled);
            if (uart_ready)
            {
                send_string("BTN SW2 pressed. LED2: ");
                send_string(led2_enabled ? "ON" : "OFF");
                send_string("\r\n> ");
            }
        }
        sw2_pressed = 0;
    }

    // --- SW3: PE1 ---
    if (button_get_state_SW3())
    {
        if (!sw3_pressed)
        {
            sw3_start = now;
            sw3_pressed = 1;
        }
        else if (sw3_pressed && (now - sw3_start) >= HOLD_TIME_MS)
        {
            // Мигание LED3
            for (int i = 0; i < 3; i++)
            {
                LED_ON(LED_3); delay_ms(150);
                LED_OFF(LED_3); delay_ms(150);
            }
            if (uart_ready)
                send_string("BTN SW3 LONG: Blink LED3 3 times\r\n> ");
            sw3_pressed = 0;
        }
    }
    else
    {
        if (sw3_pressed && (now - sw3_start) < HOLD_TIME_MS)
        {
            led3_enabled ^= 1;
            set_led_state(LED_3, led3_enabled);
            if (uart_ready)
            {
                send_string("BTN SW3 pressed. LED3: ");
                send_string(led3_enabled ? "ON" : "OFF");
                send_string("\r\n> ");
            }
        }
        sw3_pressed = 0;
    }

    // --- SW4: PE3 ---
    if (button_get_state_SW4())
    {
        if (!sw4_pressed)
        {
            sw4_start = now;
            sw4_pressed = 1;
        }
        else if (sw4_pressed && (now - sw4_start) >= HOLD_TIME_MS)
        {
            // Мигание LED4
            for (int i = 0; i < 3; i++)
            {
                LED_ON(LED_4); delay_ms(150);
                LED_OFF(LED_4); delay_ms(150);
            }
            if (uart_ready)
                send_string("BTN SW4 LONG: Blink LED4 3 times\r\n> ");
            sw4_pressed = 0;
        }
    }
    else
    {
        if (sw4_pressed && (now - sw4_start) < HOLD_TIME_MS)
        {
            led4_enabled ^= 1;
            set_led_state(LED_4, led4_enabled);
            if (uart_ready)
            {
                send_string("BTN SW4 pressed. LED4: ");
                send_string(led4_enabled ? "ON" : "OFF");
                send_string("\r\n> ");
            }
        }
        sw4_pressed = 0;
    }

    // --- SW5: PB6 ---
    if (button_get_state_SW5())
    {
        if (!sw5_pressed)
        {
            sw5_start = now;
            sw5_pressed = 1;
        }
        else if (sw5_pressed && (now - sw5_start) >= HOLD_TIME_MS)
        {
            // Мигание LED1
            for (int i = 0; i < 3; i++)
            {
                LED_ON(LED_1); delay_ms(150);
                LED_OFF(LED_1); delay_ms(150);
            }
            if (uart_ready)
                send_string("BTN SW5 LONG: Blink LED1 3 times\r\n> ");
            sw5_pressed = 0;
        }
    }
    else
    {
        if (sw5_pressed && (now - sw5_start) < HOLD_TIME_MS)
        {
            led1_enabled ^= 1;
            set_led_state(LED_1, led1_enabled);
            if (uart_ready)
            {
                send_string("BTN SW5 pressed. LED1: ");
                send_string(led1_enabled ? "ON" : "OFF");
                send_string("\r\n> ");
            }
        }
        sw5_pressed = 0;
    }
}

// Обработчик НЕ НУЖЕН — используем ручной опрос
// Удалён UART2_IRQHandler

// Обработка команд
void process_command(const char* cmd)
{
    if (!cmd || !*cmd) return;
    char first_char = toupper((unsigned char)cmd[0]);

    switch(first_char)
    {
    case 'H':
        show_menu();
        break;

    case 'S':
        show_status();
        break;

    case '9':
        send_string("ALL LEDs: ON\r\n> ");
        led1_enabled = led2_enabled = led3_enabled = led4_enabled = 1;
        LED_ON(LED_1 | LED_2 | LED_3 | LED_4);
        break;

    case 'A':
        send_string("ALL LEDs: OFF\r\n> ");
        led1_enabled = led2_enabled = led3_enabled = led4_enabled = 0;
        LED_OFF(LED_1 | LED_2 | LED_3 | LED_4);
        break;

    // LED1: VD6 (PB4)
    case '1':
        led1_enabled = 1;
        set_led_state(LED_1, 1);
        send_string("LED1 (VD6): ON\r\n> ");
        break;
    case '2':
        led1_enabled = 0;
        set_led_state(LED_1, 0);
        send_string("LED1 (VD6): OFF\r\n> ");
        break;

    // LED2: VD7 (PB5)
    case '3':
        led2_enabled = 1;
        set_led_state(LED_2, 1);
        send_string("LED2 (VD7): ON\r\n> ");
        break;
    case '4':
        led2_enabled = 0;
        set_led_state(LED_2, 0);
        send_string("LED2 (VD7): OFF\r\n> ");
        break;

    // LED3: VD4 (PE1)
    case '5':
        led3_enabled = 1;
        set_led_state(LED_3, 1);
        send_string("LED3 (VD4): ON\r\n> ");
        break;
    case '6':
        led3_enabled = 0;
        set_led_state(LED_3, 0);
        send_string("LED3 (VD4): OFF\r\n> ");
        break;

    // LED4: VD5 (PE3)
    case '7':
        led4_enabled = 1;
        set_led_state(LED_4, 1);
        send_string("LED4 (VD5): ON\r\n> ");
        break;
    case '8':
        led4_enabled = 0;
        set_led_state(LED_4, 0);
        send_string("LED4 (VD5): OFF\r\n> ");
        break;

    default:
        send_string("Unknown command. Type 'H' for help.\r\n> ");
        break;
    }
}

// Меню
void show_menu(void)
{
    send_string("\r\n");
    send_string("===== LED CONTROL MENU =====\r\n");
    send_string("UART commands:\r\n");
    send_string("> [H/h] Help\r\n");
    send_string("> [S/s] Status\r\n");
    send_string("> [9/A] ALL LEDs ON/OFF\r\n");
    send_string("> [1/2] LED1 (VD6) ON/OFF\r\n");
    send_string("> [3/4] LED2 (VD7) ON/OFF\r\n");
    send_string("> [5/6] LED3 (VD4) ON/OFF\r\n");
    send_string("> [7/8] LED4 (VD5) ON/OFF\r\n");
    send_string("\r\n");
    send_string("Hardware buttons:\r\n");
    send_string("> SW5 (PB6): Toggle LED1\r\n");
    send_string("> SW4 (PE3): Toggle LED4\r\n");
    send_string("> SW3 (PE1): Toggle LED3\r\n");
    send_string("> SW2 (PB5): Toggle LED2\r\n");
    send_string("> SW1 (PC2): All ON/OFF\r\n");
    send_string("\r\n");
    send_string("Press Enter after each command.\r\n");
    send_string("==============================\r\n");
    send_string(">");
}

void show_help(void) { show_menu(); }

void show_status(void)
{
    char msg[128];
    sprintf(msg,
            "Status:\r\n"
            "  LED1 (VD6): %s\r\n"
            "  LED2 (VD7): %s\r\n"
            "  LED3 (VD4): %s\r\n"
            "  LED4 (VD5): %s\r\n",
            led1_enabled ? "ON" : "OFF",
            led2_enabled ? "ON" : "OFF",
            led3_enabled ? "ON" : "OFF",
            led4_enabled ? "ON" : "OFF");
    send_string(msg);
    send_string("\r\n> ");
}