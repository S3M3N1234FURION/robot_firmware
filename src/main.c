#include <avr/io.h>
#include "button.h"
#include "motor.h"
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
    IDLE = 0,
    MOVING_FORWARD,
    TURNING_LEFT,
    TURNING_RIGHT
} RobotState;

RobotState robot_state = IDLE;

void go_forward() {}
void turn_left() {}
void turn_right() {}
void stop_robot() {}

int main(void)
{
    Button buttons[BUTTON_COUNT];
    uint8_t button_pins[BUTTON_COUNT] = {2,3,4,5};
    Motor left_motor = {PORTB, (1 << PB0),(1 << PB3), &OCR1A}; 
    Motor right_motor = {PORTB,(1 << PB4) ,(1 << PB5), &OCR1B};

    timer_init();
    
    for(int i = 0; i<BUTTON_COUNT; i++ ){
        button_init(&buttons[i],&DDRD, &PORTD, &PIND, button_pins[i]); 
    }
        while (1)
        {
            if (tick_flag) {
            tick_flag = 0;
                for(int i = 0; i<BUTTON_COUNT; i++ ){
                    ButtonEvent ev = button_update(&buttons[i],1);
                    if(ev==EVENT_PRESSED){
                        switch (i)
                        {
                        case 0:
                            go_forward();
                            robot_state = MOVING_FORWARD;
                            break;
                        case 1:
                            turn_left();
                            robot_state = TURNING_LEFT;
                            break;
                        case 2:
                            turn_right();
                            robot_state = TURNING_RIGHT;
                            break;
                        case 3:
                            stop_robot();
                            robot_state = IDLE;
                            break;
                    }
                
                }

            }
        
        }
    }
    
}