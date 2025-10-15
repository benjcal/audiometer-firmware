#ifndef USB_H
#define USB_H

#include <libopencm3/usb/usbd.h>

#include "gpio.h"

typedef struct usb_config_t {
    usbd_device* usbd_dev;
    gpio_pin_t   pins[2];
} usb_config_t;

void usb_init(usb_config_t*);
void usb_poll(const usb_config_t*);

// void setup_usb(void);
// void usb_poll(void);
// void usb_send(const char* data, int len);
// int  usb_data_available(void);
// int  usb_read_data(char* buf, int maxlen);

#endif