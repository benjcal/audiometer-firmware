#include <libopencm3/usb/dwc/otg_fs.h>

#include "gpio.h"
#include "usb.h"
#include "usb_dev.h"

void usb_init(usb_config_t* usb)
{
    gpio_init_pins(usb->pins, 2);

    usb->usbd_dev = usbd_init(&otgfs_usb_driver, &usb_dev_dev, &usb_dev_config,
        usb_dev_usb_strings, 3,
        usb_dev_usbd_control_buffer, sizeof(usb_dev_usbd_control_buffer));

    // https://github.com/libopencm3/libopencm3/pull/1256#issuecomment-779424001
    OTG_FS_GCCFG |= OTG_GCCFG_NOVBUSSENS | OTG_GCCFG_PWRDWN;
    OTG_FS_GCCFG &= ~(OTG_GCCFG_VBUSBSEN | OTG_GCCFG_VBUSASEN);

    usbd_register_set_config_callback(usb->usbd_dev, cdcacm_set_config);
}

void usb_poll(const usb_config_t* usb)
{
    usbd_poll(usb->usbd_dev);
}