#include "ir_driver.h"

// Внутренние переменные ИК
static volatile uint32_t timer_ticks = 0;
static volatile uint16_t timings[70]; 
static volatile uint8_t pulse_counter = 0;
static volatile bool data_ready = false;

// --- Реализация ИК ---
void ir_init(void) {
    TCCR2A = (1 << WGM21);
    TCCR2B = (1 << CS22);
    OCR2A = 12;
    TIMSK2 = (1 << OCIE2A);
    EICRA = (1 << ISC00);
    EIMSK = (1 << INT0);
    sei();
}

ISR(TIMER2_COMPA_vect) 
{
    timer_ticks++; 
}

ISR(INT0_vect) {
    uint16_t duration = timer_ticks;
    timer_ticks = 0;
    if (pulse_counter == 0) 
    { 
        pulse_counter++; 
        return; 
    }
    if (pulse_counter < 70) { 
        timings[pulse_counter - 1] = duration; 
        pulse_counter++; 
    }
    if (pulse_counter >= 68) { data_ready = true; }
}

bool ir_data_ready(void) { return data_ready; }

uint16_t ir_get_code(void) {
    uint32_t code = 0;
    for (int i = 2; i < 66; i += 2) {
        code <<= 1;
        if (timings[i+1] > 20) code |= 1;
    }
    return (uint16_t)code;
}

void ir_reset(void) {
    pulse_counter = 0;
    data_ready = false;
    timer_ticks = 0;
}

// ---UART ---
void uart_init(void) {
    UCSR0A = (1 << U2X0);
    UBRR0H = 0;
    UBRR0L = 16; // 115200
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_send_char(char c) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}

void uart_send_hex(uint16_t num) {
    char buf[5];
    int i = 0;
    if (num == 0) { uart_send_char('0'); return; }
    while (num > 0) {
        uint8_t d = num % 16;
        buf[i++] = (d < 10) ? (d + '0') : (d - 10 + 'A');
        num /= 16;
    }
    while (i > 0) uart_send_char(buf[--i]);
}

void uart_send_str(const char* s) {
    while (*s) uart_send_char(*s++);
}