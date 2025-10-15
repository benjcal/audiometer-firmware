#ifndef USB_H
#define USB_H

#include <stdbool.h>

#include <libopencm3/usb/usbd.h>

#include "gpio.h"

typedef struct usb_config_t {
    usbd_device* dev;
    gpio_pin_t   pins[2];
    char*        rx_buffer;
} usb_config_t;

void usb_init(usb_config_t*);
void usb_poll(const usb_config_t*);
bool usb_available(const usb_config_t*);
void usb_read(const usb_config_t*, char* buf, int maxlen);
void usb_write(const usb_config_t*, const char*, int len);

#endif