#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/spi.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/nvic.h>

/* ------------------------------------------------------------------------- */
/* Configuration                                                             */
/* ------------------------------------------------------------------------- */

#define CPU_FREQ_HZ     96000000


/* ------------------------------------------------------------------------- */
/* Clock setup                                                     */
/* ------------------------------------------------------------------------- */

static void clock_setup(void) {
    rcc_clock_setup_pll(&rcc_hse_25mhz_3v3[RCC_CLOCK_3V3_96MHZ]);
}

/* ------------------------------------------------------------------------- */
/* LED setup (PC13 onboard LED)                                              */
/* ------------------------------------------------------------------------- */

static void led_setup(void) {
    rcc_periph_clock_enable(RCC_GPIOC);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO13);
}

static inline void led_on(void) {
    gpio_set(GPIOC, GPIO13);
}

static inline void led_off(void) {
    gpio_clear(GPIOC, GPIO13);
}

/* ------------------------------------------------------------------------- */
/* I2S2 configuration (Master TX mode, Philips standard, 48 kHz sample rate) */
/* ------------------------------------------------------------------------- */

#define I2S2_WS_PIN     GPIO12
#define I2S2_CK_PIN     GPIO13
#define I2S2_SD_PIN     GPIO15
#define I2S2_AF         GPIO_AF5

static void i2s2_gpio_setup(void) {
    /* WS: PB12, CK: PB13, SD: PB15 -> AF5 */
    rcc_periph_clock_enable(RCC_GPIOB);

    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE,
                    I2S2_WS_PIN | I2S2_CK_PIN | I2S2_SD_PIN);

    gpio_set_af(GPIOB, I2S2_AF,
                I2S2_WS_PIN | I2S2_CK_PIN | I2S2_SD_PIN);
}

static void i2s2_pll_setup(void) {
    /*
     * I2S PLL setup for 48 kHz sample rate:
     * PLLI2SM = 16
     * PLLI2SN = 192
     * PLLI2SR = 2
     * -> I2S clock = 150 MHz
     */
    rcc_plli2s_config(192, 2);    // Set PLLI2SN = 192, PLLI2SR = 2
    RCC_PLLI2SCFGR |= 16;         // Set PLLI2SM = 16
    RCC_CR |= RCC_CR_PLLI2SON;

    /* Wait until PLLI2S is ready */
    while (!(RCC_CR & RCC_CR_PLLI2SRDY));
}

static void i2s2_setup(void) {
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
     * [9] MCKOE = 1 -> Master clock output enabled
     * [8] ODD   = 0 -> Even prescaler
     * [7:0] I2SDIV = 0x06
     */
    SPI2_I2SPR = 0x0206;

    /* Enable I2S mode */
    SPI2_I2SCFGR |= SPI_I2SCFGR_I2SE;
}

/* ------------------------------------------------------------------------- */
/* Main program                                                              */
/* ------------------------------------------------------------------------- */

int main(void) {
    clock_setup();
    led_setup();
    i2s2_setup();

    led_on();

    while (1) {
        /* Send dummy stereo samples */
        if (SPI2_SR & SPI_SR_TXE) {
            uint16_t sample = (SPI2_SR & SPI_SR_CHSIDE) ? 0xDEAF : 0x0003;
            SPI2_DR = sample;
        }
    }

    return 0;
}
