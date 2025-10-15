#include <stdint.h>
#include <string.h>

#include <libopencm3/stm32/rcc.h>

#include "gpio.h"
#include "i2s.h"
#include "usb.h"

static void setup_clocks(void)
{
    rcc_clock_setup_pll(&rcc_hse_12mhz_3v3[RCC_CLOCK_3V3_168MHZ]);
}

const gpio_pin LED_pin = {
    .gp_port  = GPIOA,
    .gp_pin   = GPIO15,
    .gp_mode  = GPIO_MODE_OUTPUT,
    .gp_pupd  = GPIO_PUPD_NONE,
    .gp_af    = GPIO_AF0,
    .gp_level = 0
};

int main(void)
{
    setup_clocks();
    i2s3_setup();

    gpio_init_pin(&LED_pin);
    gpio_pin_set(&LED_pin);

    setup_usb();

    while (1) {
        if (SPI3_SR & SPI_SR_TXE) {
            int16_t sample = (SPI3_SR & SPI_SR_CHSIDE) ? 0xDEAF : 0x0003;
            SPI3_DR        = sample;
        }

        // USB echo
        if (usb_data_available()) {
            char buf[64] = { 0 };
            usb_read_data(buf, 64);

            usb_send(buf, strlen(buf));
        }

        usb_poll();
    }
}
