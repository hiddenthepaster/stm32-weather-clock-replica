#ifndef __LED_H_
#define __LED_H_

#include <stdint.h>
#include <stdbool.h>


struct led_desc;
typedef struct led_desc* led_desc_t;

void led_init(led_desc_t led);
void led_set(led_desc_t led,bool onoff);
void led_on(led_desc_t led);
void led_off(led_desc_t led);




#endif


