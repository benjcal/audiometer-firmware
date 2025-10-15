#include <libopencm3/stm32/gpio.h>

#include "gpio.h"
#include "i2s.h"

static void i2s3_gpio_setup(void)
{

    /* GPIOs for I2S3 (SparkFun MicroMod)
     *
     * PA4 AF6 I2S3_WS  -> AUD_LRCLK
     * PB3 AF6 I2S3_CK  -> AUD_BCLK
     * PB5 AF6 I2S3_SD  -> AUD_IN
     * PC7 AF6 I2S3_MCK -> PWM1
     */

    const gpio_pin I2S3_pins[] = {
        {

            .gp_port  = GPIOA,
            .gp_pin   = GPIO4,
            .gp_mode  = GPIO_MODE_AF,
            .gp_pupd  = GPIO_PUPD_NONE,
            .gp_af    = GPIO_AF6,
            .gp_level = 0,
        },
        {
            .gp_port  = GPIOB,
            .gp_pin   = GPIO3,
            .gp_mode  = GPIO_MODE_AF,
            .gp_pupd  = GPIO_PUPD_NONE,
            .gp_af    = GPIO_AF6,
            .gp_level = 0,
        },
        {
            .gp_port  = GPIOB,
            .gp_pin   = GPIO5,
            .gp_mode  = GPIO_MODE_AF,
            .gp_pupd  = GPIO_PUPD_NONE,
            .gp_af    = GPIO_AF6,
            .gp_level = 0,
        },
        {
            .gp_port  = GPIOC,
            .gp_pin   = GPIO7,
            .gp_mode  = GPIO_MODE_AF,
            .gp_pupd  = GPIO_PUPD_NONE,
            .gp_af    = GPIO_AF6,
            .gp_level = 0,
        }
    };

    gpio_init_pins(I2S3_pins, 4);
}

static void i2s3_pll_setup(void)
{
    /* I2S PLL setup for I2S clock = 184.5 MHz */
    rcc_plli2s_config(369, 2);
    RCC_CR |= RCC_CR_PLLI2SON;

    /* Wait for PLLI2S ready */
    while (!(RCC_CR & RCC_CR_PLLI2SRDY)) { }
}

void i2s3_setup(void)
{
    rcc_periph_clock_enable(RCC_SPI3);
    i2s3_pll_setup();
    i2s3_gpio_setup();

    /* SPI3_I2SCFGR: I2S mode, master TX, Philips std, 16-bit, idle low */
    SPI3_I2SCFGR = 0x0A00;

    /* SPI3_I2SPR: MCK enabled, odd prescaler, I2SDIV=7 */
    SPI3_I2SPR = 0x0307;

    /* Enable I2S */
    SPI3_I2SCFGR |= SPI_I2SCFGR_I2SE;
}