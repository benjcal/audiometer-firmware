#include <libopencm3/stm32/gpio.h>

#include "i2s.h"


static void i2s3_gpio_setup(void)
{

    // GPIOs for I2S in SparkFun MicroMod

    /*
    PA4 I2S3_WS  -> AUD_LRCLK
    PB3 I2S3_CK  -> AUD_BCLK
    PB5 I2S3_SD  -> AUD_IN
    PC7 I2S3_MCK -> PWM1
    */

    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_GPIOC);

    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO4);
    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO3 | GPIO5);
    gpio_mode_setup(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO7);

    gpio_set_af(GPIOA, GPIO_AF6, GPIO4);
    gpio_set_af(GPIOB, GPIO_AF6, GPIO3 | GPIO5);
    gpio_set_af(GPIOC, GPIO_AF6, GPIO7);
}

static void i2s3_pll_setup(void)
{
    /*
     * I2S PLL setup for 48 kHz sample rate:
     * PLLI2SN = 369
     * PLLI2SR = 2
     * -> I2S clock = 184.5 MHz
     */
    rcc_plli2s_config(369, 2);
    RCC_CR |= RCC_CR_PLLI2SON;

    /* Wait until PLLI2S is ready */
    while (!(RCC_CR & RCC_CR_PLLI2SRDY))
        ;
}

void i2s3_setup(void)
{
    rcc_periph_clock_enable(RCC_SPI3);
    i2s3_pll_setup();
    i2s3_gpio_setup();

    /* --- Configure SPI3 as I2S2 --- */

    /*
     * SPI3_I2SCFGR:
     * [11] I2SMOD  = 1 -> I2S mode
     * [10] I2SE    = 0 -> Disable before config
     * [9:8] I2SCFG = 10b -> Master Transmit
     * [5:4] I2SSTD = 00b -> Philips standard
     * [3]   CKPOL  = 0 -> Clock idle low
     * [2:1] DATLEN = 00b -> 16-bit data
     * [0]   CHLEN  = 0 -> 16-bit channel
     */
    SPI3_I2SCFGR = 0x0A00;

    /*
     * SPI3_I2SPR:
     * [9] MCKOE    = 1 -> Master clock output enabled
     * [8] ODD      = 1 -> Odd prescaler
     * [7:0] I2SDIV = 7
     */
    SPI3_I2SPR = 0x0307;

    /* Enable I2S mode */
    SPI3_I2SCFGR |= SPI_I2SCFGR_I2SE;
}