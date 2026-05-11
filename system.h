#ifndef SYSTEM_H
#define SYSTEM_H

#include <stdint.h>
#include "MDR32F9Q2I.h"
#include "MDR32FxQI_rst_clk.h"

extern volatile uint32_t ms_ticks;

#define DEBUG_MODE 1

#if DEBUG_MODE
#define DEBUG_PRINT(msg) send_string(msg)
#define DEBUG_PRINT_DEC(num) send_decimal(num)
#else
#define DEBUG_PRINT(msg)
#define DEBUG_PRINT_DEC(num)
#endif

void SysTick_Handler(void);
void init_CPU(void);
void delay_ms(uint32_t ms);
void send_string(const char* str);
void send_char(char c);
void send_decimal(uint32_t num);

#endif // SYSTEM_H