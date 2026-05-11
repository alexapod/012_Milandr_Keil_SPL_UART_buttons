#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>
#include "MDR32F9Q2I.h"
#include "MDR32FxQI_port.h"

// === Макросы для кнопок ===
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

// Удобный макрос для проверки состояния кнопки (pull-down)
// Кнопка НАЖАТА -> пин = 1 -> SET
// Кнопка ОТПУЩЕНА -> пин = 0 -> RESET
//#define BTN_PRESSED(port, pin) (PORT_ReadInputDataBit(port, pin) == SET)
#define BTN_PRESSED(port, pin) (PORT_ReadInputDataBit(port, pin) == RESET)
// === Тип события кнопки ===
typedef enum {
    BTN_EVENT_NONE = 0,
    BTN_EVENT_PRESSED
} btn_event_t;

// === Прототипы функций ===
void buttons_init(void);
btn_event_t button_get_event_SW1(void);
btn_event_t button_get_event_SW2(void);
btn_event_t button_get_event_SW3(void);
btn_event_t button_get_event_SW4(void);
btn_event_t button_get_event_SW5(void);

uint8_t button_get_state_SW1(void);
uint8_t button_get_state_SW2(void);
uint8_t button_get_state_SW3(void);
uint8_t button_get_state_SW4(void);
uint8_t button_get_state_SW5(void);

#endif // BUTTONS_H