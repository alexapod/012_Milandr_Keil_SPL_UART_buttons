#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include "MDR32F9Q2I.h"
#include "MDR32FxQI_port.h"

// Светодиоды PB3 → VD6, PB2 → VD7, PB1 → VD4, PB0 → VD5
#define LED_PORT MDR_PORTB
#define LED_1 PORT_Pin_3
#define LED_2 PORT_Pin_2
#define LED_3 PORT_Pin_1
#define LED_4 PORT_Pin_0

// Макросы управления
#define LED_ON(led)     PORT_SetBits(LED_PORT, led)
#define LED_OFF(led)    PORT_ResetBits(LED_PORT, led)

// Кнопки
#define PORT_BTN_SW1 MDR_PORTC
#define PIN_BTN_SW1  PORT_Pin_2

#define PORT_BTN_SW2 MDR_PORTB
#define PIN_BTN_SW2  PORT_Pin_5

#define PORT_BTN_SW3 MDR_PORTE
#define PIN_BTN_SW3  PORT_Pin_1

#define PORT_BTN_SW4 MDR_PORTE
#define PIN_BTN_SW4  PORT_Pin_3

#define PORT_BTN_SW5 MDR_PORTB
#define PIN_BTN_SW5  PORT_Pin_6

// Чтение кнопок (pull-down: нажата → 0)
#define BTN_PRESSED(port, pin) (PORT_ReadInputDataBit(port, pin) == RESET)

// Глобальные флаги состояния светодиодов
extern volatile uint8_t led1_enabled;
extern volatile uint8_t led2_enabled;
extern volatile uint8_t led3_enabled;
extern volatile uint8_t led4_enabled;

// Прототипы
void init_GPIO(void);
void set_led_state(uint8_t led_num, uint8_t state);
void startup_animation(void);
void connect_animation(void);

#endif // GPIO_H