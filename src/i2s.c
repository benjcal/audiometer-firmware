#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/spi.h>
#include <stdint.h>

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

// static void i2s3_gpio_setup(void)
// {
//     /* GPIOs for I2S3 (SparkFun MicroMod)
//      *
//      * PA4 AF6 I2S3_WS  -> AUD_LRCLK
//      * PB3 AF6 I2S3_CK  -> AUD_BCLK
//      * PB5 AF6 I2S3_SD  -> AUD_IN
//      * PC7 AF6 I2S3_MCK -> PWM1
//      */

//     const gpio_pin I2S3_pins[] = {
//         {

//             .gp_port = GPIOA,
//             .gp_pin  = GPIO4,
//             .gp_mode = GPIO_MODE_AF,
//             .gp_af   = GPIO_AF6,
//         },
//         {
//             .gp_port = GPIOB,
//             .gp_pin  = GPIO3,
//             .gp_mode = GPIO_MODE_AF,
//             .gp_af   = GPIO_AF6,
//         },
//         {
//             .gp_port = GPIOB,
//             .gp_pin  = GPIO5,
//             .gp_mode = GPIO_MODE_AF,
//             .gp_af   = GPIO_AF6,
//         },
//         {
//             .gp_port = GPIOC,
//             .gp_pin  = GPIO7,
//             .gp_mode = GPIO_MODE_AF,
//             .gp_af   = GPIO_AF6,
//         }
//     };

//     gpio_init_pins(I2S3_pins, 4);
// }

// static void i2s3_pll_setup(void)
// {
//     /* I2S PLL setup for I2S clock = 184.5 MHz */
//     rcc_plli2s_config(369, 2);
//     RCC_CR |= RCC_CR_PLLI2SON;

//     /* Wait for PLLI2S ready */
//     while (!(RCC_CR & RCC_CR_PLLI2SRDY)) { }
// }

// void i2s3_init(void)
// {
//     rcc_periph_clock_enable(RCC_SPI3);
//     i2s3_pll_setup();
//     i2s3_gpio_setup();

//     /* SPI3_I2SCFGR: I2S mode, master TX, Philips std, 16-bit, idle low */
//     SPI3_I2SCFGR = 0x0A00;

//     /* SPI3_I2SPR: MCK enabled, odd prescaler, I2SDIV=7 */
//     SPI3_I2SPR = 0x0307;

//     /* Enable I2S */
//     SPI3_I2SCFGR |= SPI_I2SCFGR_I2SE;
// }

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