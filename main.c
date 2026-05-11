//@charset "UTF-8"
#include "uart.h"
#include "system.h"
#include "gpio.h"

// Внешние переменные
extern volatile uint8_t uart_ready;
extern char uart_buffer[32];
extern volatile uint8_t buffer_index;
extern volatile uint8_t uart_command_received;

int main(void)
{
    // --- Инициализация ---
    init_CPU();
    init_UART();
    init_GPIO();
    init_BUTTONS();

    SysTick_Config(SystemCoreClock / 1000);

    // --- Анимация старта ---
    startup_animation();

    // --- Ожидание терминала ---
    send_string("System started. Waiting for terminal connection...\r\n");

    uint32_t start = ms_ticks;
    uint32_t last_msg = ms_ticks;
    uart_ready = 0;

    while ((ms_ticks - start) < 30000)
    {
        // Сообщение каждые 5 секунд
        if ((ms_ticks - last_msg) >= 5000)
        {
            uint32_t rem = (30000 - (ms_ticks - start)) / 1000;
            send_string("Time remaining: ");
            send_decimal(rem);
            send_string(" seconds. Please, press Enter...\r\n");
            last_msg = ms_ticks;
        }

        // Проверяем UART напрямую
        if (!(MDR_UART2->FR & UART_FLAG_RXFE))
        {
            uint8_t data = (uint8_t)(MDR_UART2->DR & 0xFF);
            if (data == '\r' || data == '\n')
            {
                uart_ready = 1;
                connect_animation();
                show_menu();
                break;
            }
        }

        poll_buttons();
        delay_ms(10);
    }

    // Если не подключились — автономный режим
    if (!uart_ready)
    {
        send_string("\r\nNo terminal. Running standalone.\r\n");
    }

    // --- Главный цикл ---
    while (1)
    {
        // 🔥 Добавляем: ручной опрос UART для приёма команд
        if (uart_ready && !(MDR_UART2->FR & UART_FLAG_RXFE))
        {
            uint8_t data = (uint8_t)(MDR_UART2->DR & 0xFF);

            if (data == '\r' || data == '\n')
            {
                if (buffer_index > 0)
                {
                    uart_buffer[buffer_index] = '\0';
                    uart_command_received = 1;
                    buffer_index = 0;
                }
            }
            else if (buffer_index < sizeof(uart_buffer) - 1)
            {
                uart_buffer[buffer_index++] = data;
            }
            else
            {
                buffer_index = 0;
                send_string("\r\nBuffer overflow!\r\n");
            }
        }

        poll_buttons();

        if (uart_ready && uart_command_received)
        {
            uart_command_received = 0;
            process_command(uart_buffer);
        }

        delay_ms(10);
    }
}