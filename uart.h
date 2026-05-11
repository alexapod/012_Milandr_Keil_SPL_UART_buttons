#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "MDR32FxQI_uart.h"

// Настройки UART
#define UART_PORT      MDR_PORTD
#define UART_RX        PORT_Pin_0
#define UART_TX        PORT_Pin_1

// NVIC
#define UART_IRQn      UART2_IRQn

// Глобальные переменные
extern volatile uint8_t uart_ready;
extern char uart_buffer[32];
extern volatile uint8_t buffer_index;
extern volatile uint8_t uart_command_received;

// Прототипы
void init_UART(void);
void init_BUTTONS(void);
void poll_buttons(void);
void process_command(const char* cmd);
void show_menu(void);
void show_help(void);
void show_status(void);
uint8_t wait_for_enter(uint32_t timeout_ms);
void send_decimal(uint32_t value);
void UART2_IRQHandler(void);

#endif // UART_H