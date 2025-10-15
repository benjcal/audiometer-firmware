#ifndef I2S_included
#define I2S_included

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/spi.h>

#include "gpio.h"

#define I2S_MODE_MASTER_TX 1
#define I2S_STD_PHILIPS    0
#define I2S_FORMAT_16      0
#define I2S_MCLK_ENABLED   1

typedef struct i2s_config_t {
    gpio_pin_t i2s_pins[4];
    uint32_t   i2s_instance;
    uint16_t   i2s_pll_n;
    uint8_t    i2s_pll_r;
    uint8_t    i2s_div;
    uint8_t    i2s_mode        : 2;
    uint8_t    i2s_std         : 4; // not implemented yet
    uint8_t    i2s_data_format : 4;
    uint8_t    i2s_mclk_mode   : 1;
} i2s_config_t;

void i2s_init(const i2s_config_t*);
bool i2s_is_ready(const i2s_config_t*);
void i2s_send_sample(const i2s_config_t*, uint16_t);
bool i2s_next_is_right(const i2s_config_t*);

#endif