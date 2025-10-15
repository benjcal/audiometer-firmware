#include "i2s.h"
#include "libopencm3/stm32/f4/gpio.h"

#define I2S2_WS_PIN GPIO12
#define I2S2_CK_PIN GPIO13
#define I2S2_SD_PIN GPIO15
#define I2S2_AF GPIO_AF5

static void i2s2_gpio_setup(void)
{

    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_GPIOA);

    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, I2S2_WS_PIN | I2S2_CK_PIN | I2S2_SD_PIN);

    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO6);

    gpio_set_af(GPIOA, GPIO_AF6, GPIO6);

    gpio_set_af(GPIOB, I2S2_AF, I2S2_WS_PIN | I2S2_CK_PIN | I2S2_SD_PIN);
}

static void i2s2_pll_setup(void)
{
    /*
     * I2S PLL setup for 48 kHz sample rate:
     * PLLI2SM = 16
     * PLLI2SN = 259
     * PLLI2SR = 3
     * -> I2S clock = 134.895833 MHz
     */
    rcc_plli2s_config(259, 3); // Set PLLI2SN = 192, PLLI2SR = 2
    RCC_PLLI2SCFGR |= 16; // Set PLLI2SM = 16
    RCC_CR |= RCC_CR_PLLI2SON;

    /* Wait until PLLI2S is ready */
    while (!(RCC_CR & RCC_CR_PLLI2SRDY))
        ;
}

void i2s2_setup(void)
{
    rcc_periph_clock_enable(RCC_SPI2);
    i2s2_pll_setup();
    i2s2_gpio_setup();

    /* --- Configure SPI2 as I2S2 --- */

    /*
     * SPI2_I2SCFGR:
     * [11] I2SMOD  = 1 -> I2S mode
     * [10] I2SE    = 0 -> Disable before config
     * [9:8] I2SCFG = 10b -> Master Transmit
     * [5:4] I2SSTD = 00b -> Philips standard
     * [3]   CKPOL  = 0 -> Clock idle low
     * [2:1] DATLEN = 00b -> 16-bit data
     * [0]   CHLEN  = 0 -> 16-bit channel
     */
    SPI2_I2SCFGR = 0x0A00;

    /*
     * SPI2_I2SPR:
     * [9] MCKOE = 0 -> Master clock output disabled
     * [8] ODD   = 1 -> Odd prescaler
     * [7:0] I2SDIV = 0x13 (19)
     */
    SPI2_I2SPR = 0x0305;

    /* Enable I2S mode */
    SPI2_I2SCFGR |= SPI_I2SCFGR_I2SE;
}