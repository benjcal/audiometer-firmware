#include <stdint.h>

#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/spi.h>

#include "gpio.h"
#include "i2s.h"

void i2s_init(const i2s_config_t* i2s)
{
    switch (i2s->i2s_instance) {
    case SPI2:
        rcc_periph_clock_enable(RCC_SPI2);
        break;
    case SPI3:
        rcc_periph_clock_enable(RCC_SPI3);
        break;
    }

    rcc_plli2s_config(i2s->i2s_pll_n, i2s->i2s_pll_r);
    RCC_CR |= RCC_CR_PLLI2SON;

    while (!(RCC_CR & RCC_CR_PLLI2SRDY)) { }

    gpio_init_pins(i2s->i2s_pins, 4);

    SPI_I2SCFGR(i2s->i2s_instance) = 0;

    SPI_I2SCFGR(i2s->i2s_instance) |= SPI_I2SCFGR_I2SMOD;

    if (i2s->i2s_mode == 1) {
        SPI_I2SCFGR(i2s->i2s_instance) |= (SPI_I2SCFGR_I2SCFG_MASTER_TRANSMIT << SPI_I2SCFGR_I2SCFG_LSB);
    }

    if (i2s->i2s_data_format == 0) {
        SPI_I2SCFGR(i2s->i2s_instance) |= (SPI_I2SCFGR_DATLEN_16BIT << SPI_I2SCFGR_DATLEN_16BIT);
    }

    if (i2s->i2s_mclk_mode) {
        SPI_I2SPR(i2s->i2s_instance) |= SPI_I2SPR_MCKOE;
    }

    if (i2s->i2s_div % 2) {
        SPI_I2SPR(i2s->i2s_instance) |= SPI_I2SPR_ODD;
    }

    SPI_I2SPR(i2s->i2s_instance) |= i2s->i2s_div;

    // SPI3_I2SPR = 0x0307;

    SPI_I2SCFGR(i2s->i2s_instance) |= SPI_I2SCFGR_I2SE;
}

bool i2s_is_ready(const i2s_config_t* i2s)
{

    return (SPI_SR(i2s->i2s_instance) & SPI_SR_TXE);
}

void i2s_send_sample(const i2s_config_t* i2s, uint16_t sample)
{
    SPI_DR(i2s->i2s_instance) = sample;
}

bool i2s_next_is_right(const i2s_config_t* i2s)
{
    return (SPI_SR(i2s->i2s_instance) & SPI_SR_CHSIDE);
}