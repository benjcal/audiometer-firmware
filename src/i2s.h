#ifndef I2S_included
#define I2S_included

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/spi.h>

void i2s3_init(void);
bool i2s3_is_ready(void);
void i2s3_send_sample(uint16_t sample);
bool i2s3_next_is_right(void);

#endif