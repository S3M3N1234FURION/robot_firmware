#include <avr/io.h>
#include "motor.h"


void motor_init(void) {
    
    DDRB |= (1 << PB1) | (1 << PB2); // 1. Настраиваем пины 9 и 10 на выход

    TCCR1A = (1 << COM1A1) | (1 << COM1B1) | (1 << WGM10); // COM1A1, COM1B1 - неинвертированный ШИМ на обоих каналах, WGM10 - часть режима Fast PWM 8-bit

    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10); // WGM12 - вторая часть режима Fast PWM 8-bit, CS11, CS10 - предделитель 64
    
    OCR1A = 0;
    OCR1B = 0;

    DDRB |= (1 << PB0) | (1 << PB3) ; // Настройка пинов маторов на выход (Левый мотор: 8(IN1) 11(IN2)
    DDRB |= (1 << PB4) | (1 << PB5); // (Правый мотор: 12(IN3) 13(IN4)
}

void motor_set_speed(Motor *m, int16_t speed) {
    // Ограничим скорость, так как Timer 1 у нас в 8-битном режиме (0-255)
    if (speed > 255) speed = 255;
    if (speed < -255) speed = -255;

    if (speed > 0) {
        // Вперед: IN1 = 1, IN2 = 0
        *(m->port) |= m->pin_in1_mask;
        *(m->port) &= ~(m->pin_in2_mask);
        *(m->pwm_reg) = (uint16_t)speed;
    } 
    else if (speed < 0) {
        // Назад: IN1 = 0, IN2 = 1
        *(m->port) &= ~(m->pin_in1_mask);
        *(m->port) |= m->pin_in2_mask;
        *(m->pwm_reg) = (uint16_t)(-speed); 
    } 
    else {
        // Стоп
        *(m->port) &= ~(m->pin_in1_mask);
        *(m->port) &= ~(m->pin_in2_mask);
        *(m->pwm_reg) = 0;
    }
}