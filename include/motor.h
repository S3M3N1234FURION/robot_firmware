#include <avr/io.h>

typedef struct {
    // Пины направления (через битовые маски или номера)
    volatile uint8_t *port; // Порт, например PORTD
    uint8_t pin_in1_mask;        // Маска пина, например (1 << PD2)
    uint8_t pin_in2_mask;        // Маска пина, например (1 << PD4)
    
    // Регистр ШИМ для Timer 1
    volatile uint16_t *pwm_reg; 
} Motor;

void motor_init(void);
void motor_set_speed(Motor *m, int16_t speed);
void motor_stop(Motor *m);

