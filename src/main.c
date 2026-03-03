#include <avr/io.h>
#include "button.h"
#include "motor.h"
#include "ir_driver.h"
#include <avr/interrupt.h>
#define BUTTON_COUNT 4

volatile uint8_t tick_flag = 0;


ISR(TIMER0_COMPA_vect) {
    tick_flag = 1; 
}

void timer_init() {
    TCCR0A = (1 << WGM01); // Режим CTC
    TCCR0B = (1 << CS01) | (1 << CS00); // Предделитель 64
    OCR0A = 249;           // Считаем до 249 (для 16МГц частоты)
    TIMSK0 |= (1 << OCIE0A); // Разрешаем прерывание по совпадению
    sei();                 // Глобально разрешаем прерывания
}

typedef enum {
    IDLE,           
    MOVING_FORWARD, 
    TURNING_LEFT,   
    TURNING_RIGHT,   
} RobotState;

RobotState current_state = IDLE;

void go_forward() {}
void turn_left() {}
void turn_right() {}
void stop_robot() {}

int main(void)
{
    uart_init();
    ir_init();
    motor_init();
    Motor left_motor = {PORTB, (1 << PB0),(1 << PB3), &OCR1A}; 
    Motor right_motor = {PORTB,(1 << PB4) ,(1 << PB5), &OCR1B};

    timer_init();
    
    
        while(1) {
    // --- ОБРАБОТКА ПУЛЬТА ---
    if (ir_data_ready()) {
        uint16_t code = ir_get_code();
        
        switch(code) {
            case BTN_5: 
                current_state = MOVING_FORWARD; 
                break;
            case BTN_7: 
                current_state = TURNING_LEFT;   
                break;
            case BTN_9: 
                current_state = TURNING_RIGHT;  
                break;
            case BTN_8:
                current_state = IDLE;           
                break;
        }
        ir_reset();
    }

    // --- Машина состояний ---
    if (tick_flag) {
        tick_flag = 0;
        
        switch(current_state) {
            case IDLE:
                motor_set_speed(&left_motor, 0);
                motor_set_speed(&right_motor, 0);
                break;

            case MOVING_FORWARD:
                motor_set_speed(&left_motor, 200);
                motor_set_speed(&right_motor, 200);
                break;

            case TURNING_LEFT:
                motor_set_speed(&left_motor, -150);
                motor_set_speed(&right_motor, 150);
                break;
                
            case TURNING_RIGHT:
                motor_set_speed(&left_motor, 150);
                motor_set_speed(&right_motor, -150);
                break; 
        }
    }
}
    
}