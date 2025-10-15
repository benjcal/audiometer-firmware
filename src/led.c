#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>


#include "led.h"

void setup_led(void)
{
    rcc_periph_clock_enable(RCC_GPIOA);
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO15);
}

void led_on(void)
{
    gpio_set(GPIOA, GPIO15);
}

void led_toggle(void)
{
    gpio_toggle(GPIOA, GPIO15);
}