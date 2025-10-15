#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

#include "i2s.h"
#include "usb.h"
#include "led.h"

static void setup_clocks(void)
{
    rcc_clock_setup_pll(&rcc_hse_12mhz_3v3[RCC_CLOCK_3V3_168MHZ]);
}




int main(void)
{
    setup_clocks();
    i2s3_setup();
    setup_led();

    led_on();

    setup_usb();

    while (1) {
        if (SPI3_SR & SPI_SR_TXE) {
            int16_t sample = (SPI3_SR & SPI_SR_CHSIDE) ? 0xDEAF : 0x0003;
            SPI3_DR = sample;
        }

        // USB echo
        if (usb_data_available()) {
            char buf[64] = {0};
            usb_read_data(buf, 64);

            usb_send(buf, strlen(buf));
        }

        usb_poll();
    }
}
