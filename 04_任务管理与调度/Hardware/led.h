#ifndef _led_h
#define _led_h

void led_green(uint8_t on);
void led_red(uint8_t on);

void create_led_green_task(void);
void led_green_task(void const * argument);

#endif