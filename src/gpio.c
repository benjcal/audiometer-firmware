#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/stm32/rcc.h>

#include "gpio.h"

void gpio_init_pin(const gpio_pin_t* pin)
{
    uint32_t port    = pin->gp_port;
    uint16_t pinmask = pin->gp_pin;
    uint32_t index   = ((uint32_t)port - (uint32_t)PERIPH_BASE_AHB1) >> 10;

    rcc_periph_clock_enable((0x30 << 5) | index);

    gpio_mode_setup(port,
        pin->gp_mode,
        pin->gp_pupd,
        pinmask);

    if (pin->gp_mode == GPIO_MODE_OUTPUT) {
        if (pin->gp_level)
            gpio_set(port, pinmask);
        else
            gpio_clear(port, pinmask);
    }

    if (pin->gp_mode == GPIO_MODE_AF)
        gpio_set_af(port,
            pin->gp_af,
            pinmask);
}

void gpio_init_pins(const gpio_pin_t* pins, size_t count)
{
    for (size_t i = 0; i < count; i++)
        gpio_init_pin(&pins[i]);
}

void gpio_pin_set(const gpio_pin_t* pin)
{
    gpio_set(pin->gp_port, pin->gp_pin);
}

void gpio_pin_clear(const gpio_pin_t* pin)
{
    gpio_clear(pin->gp_port, pin->gp_pin);
}
void gpio_pin_toggle(const gpio_pin_t* pin)
{
    gpio_toggle(pin->gp_port, pin->gp_pin);
}