#ifndef USB_DEV_H
#define USB_DEV_H

#include <libopencm3/usb/usbd.h>

#define USB_DEV_VENDOR_ID  0x0483
#define USB_DEV_PRODUCT_ID 0x5740

#define USB_DEV_MANUFACTURER "21 Whales Designs"
#define USB_DEV_PRODUCT      "USB CDC Device"
#define USB_DEV_SERIAL       "00000"

extern const struct usb_device_descriptor usb_dev_dev;
extern const struct usb_config_descriptor usb_dev_config;
extern const char*                        usb_dev_usb_strings[];
extern uint8_t                            usb_dev_usbd_control_buffer[128];
extern void                               cdcacm_set_config(usbd_device* usbd_dev, uint16_t wValue);
extern char                               usb_dev_rx_buffer[256];

#endif