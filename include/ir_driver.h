#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdbool.h>

// Макросы для кодов (удобно менять здесь)
#define BTN_5 0x1CE3
#define BTN_7 0x42BD
#define BTN_8 0x52AD
#define BTN_9 0x4AB5


// Функции ИК-драйвера
void ir_init(void);          // Инициализация таймера и прерывания
bool ir_data_ready(void);    // Проверка, пришел ли пакет
uint16_t ir_get_code(void);  // Получение 16-битного кода
void ir_reset(void);         // Сброс флагов для нового приема


// Функции UART
void uart_init(void);
void uart_send_char(char c);
void uart_send_hex(uint16_t num);
void uart_send_str(const char* s);
