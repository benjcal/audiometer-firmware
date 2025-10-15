#ifndef USB_H
#define USB_H

void setup_usb(void);
void usb_poll(void);
void usb_send(const char *data, int len);
int usb_data_available(void);
int usb_read_data(char *buf, int maxlen);

#endif