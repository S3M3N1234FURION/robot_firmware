#include <avr/io.h>
#define DEBOUNCE_MS    50

typedef enum {
    STATE_RELEASE =0,
    STATE_DEBOUNCE_PRESS,
    STATE_PRESSED,
    STATE_DEBOUNCE_RELEASE,
} ButtonState;

typedef enum {
    EVENT_NONE = 0,
    EVENT_PRESSED,
    EVENT_RELEASE
} ButtonEvent;

typedef struct {
    volatile uint8_t *ddr_reg;  // Указатель на DDRx  (для настройки)
    volatile uint8_t *port_reg; // Указатель на PORTx (для подтяжки)
    volatile uint8_t *pin_reg;  // Указатель на PINx  (для чтения)
    uint8_t pin_mask;           // Маска пина
    
    ButtonState state;
    uint32_t timer; 


    uint8_t active_level;   // 0 или 1

} Button;

void button_init(Button *btn,volatile uint8_t *ddr, volatile uint8_t *port, volatile uint8_t *pin_reg, uint8_t pin_num);

ButtonEvent button_update(Button *btn, uint16_t dt_ms);