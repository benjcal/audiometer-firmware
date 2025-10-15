#include <stdio.h>
#include <string.h>

#include <libopencm3/stm32/rcc.h>

#include "arm_sin_f32.h"
#include "gpio.h"
#include "i2s.h"
#include "usb.h"

static void setup_clocks(void)
{
    rcc_clock_setup_pll(&rcc_hse_12mhz_3v3[RCC_CLOCK_3V3_168MHZ]);
}

const gpio_pin led_status = {
    .gp_port  = GPIOA,
    .gp_pin   = GPIO15,
    .gp_mode  = GPIO_MODE_OUTPUT,
    .gp_level = 0
};

int main(void)
{
    setup_clocks();
    i2s3_init();

    gpio_init_pin(&led_status);
    gpio_pin_set(&led_status);

    setup_usb();

#define SAMPLE_RATE 48000
    float f         = 1000; // sine frequency
    int   amplitude = 0x7FFF;

    int n = 0;

    while (1) {
        if (i2s3_is_ready()) {
            int16_t sample = i2s3_next_is_right() ? 0xCAFE : (int)(amplitude * arm_sin_f32(2.0 * PI * f * n++ / SAMPLE_RATE));
            i2s3_send_sample(sample);
        }

        /* USB echo */
        if (usb_data_available()) {
            char buf[64] = { 0 };
            usb_read_data(buf, 64);

            if (buf[0] == '\r') {
                sprintf(buf, "\n\r");
            }

            usb_send(buf, strlen(buf));
        }

        usb_poll();
    }
}
