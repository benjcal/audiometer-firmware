#ifndef GPIO_H
#define GPIO_H

#include <stddef.h>

#include <libopencm3/stm32/gpio.h>

typedef struct gpio_pin_t {
    uint32_t gp_port;      // GPIOA .. GPIOF
    uint16_t gp_pin;       // GPIO0 .. GPIO15
    uint8_t  gp_mode  : 2; // GPIO_MODE_INPUT/OUTPUT/AF/ANALOG
    uint8_t  gp_pupd  : 2; // GPIO_PUPD_NONE/PULLUP/PULLDOWN
    uint8_t  gp_af    : 4; // GPIO_AF0 .. GPIO_AF15
    uint8_t  gp_level : 1; // 0 or 1
} gpio_pin_t;

#define GPIO_MODE_DEFAULT GPIO_MODE_INPUT

void gpio_init_pin(const gpio_pin_t*);
void gpio_init_pins(const gpio_pin_t*, size_t count);
void gpio_pin_set(const gpio_pin_t*);
void gpio_pin_clear(const gpio_pin_t*);
void gpio_pin_toggle(const gpio_pin_t*);

#endif