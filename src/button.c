#include <avr/io.h>
#include "button.h"

void button_init(Button *btn, volatile uint8_t *port, volatile uint8_t *ddr, volatile uint8_t *pin_reg, uint8_t pin_num) 
{
    btn->port_reg = port;
    btn->ddr_reg = ddr;

    btn->pin_reg = pin_reg;
    btn->pin_mask = (1 << pin_num);

    *(btn->ddr_reg) &= ~(btn->pin_mask);
    btn->active_level = 0; 
    if (btn->active_level == 0) {
    *(btn->port_reg) |= (btn->pin_mask); // pull-up
    } else {
    *(btn->port_reg) &= ~(btn->pin_mask); // no pull-up
} 
    
    btn->state = STATE_RELEASE;
    btn->timer = 0;
}


ButtonEvent button_update(Button *btn, uint16_t dt_ms) {
    ButtonEvent event = EVENT_NONE;
    uint8_t level = (*(btn->pin_reg) & btn->pin_mask) ? 1 : 0;
    uint8_t is_pressed = (level == btn->active_level);

    switch (btn->state) {
        case STATE_RELEASE:
            if (is_pressed) {
                btn->state = STATE_DEBOUNCE_PRESS;
                btn->timer = 0;
            }
            break;

        case STATE_DEBOUNCE_PRESS:
            btn->timer += dt_ms;
            if (btn->timer >= DEBOUNCE_MS) {
                btn->state = STATE_PRESSED;
                event = EVENT_PRESSED;
            }else if(!is_pressed){
              btn->state = STATE_RELEASE;
              btn->timer = 0;
            }
            
            break;

        case STATE_PRESSED:
            
            if (!is_pressed) {
                btn->state = STATE_DEBOUNCE_RELEASE;
                btn->timer = 0;
            }
            break;

        case STATE_DEBOUNCE_RELEASE:
            btn->timer += dt_ms;
            if (btn->timer >= DEBOUNCE_MS) {
                btn->state = STATE_RELEASE;
                event = EVENT_RELEASE;
            } else if (is_pressed) {
                btn->state = STATE_PRESSED;
                btn->timer = 0;
            }
            break;
    }

    return event;
}