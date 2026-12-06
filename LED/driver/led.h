#ifndef __LED_H_
#define __LED_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"




#define LED_PORT    GPIOC
#define LED_PIN		GPIO_Pin_13

void led_init(void);
void led_set(uint8_t idx,bool onoff);
void led_on(uint8_t idx);
void led_off(uint8_t idx);
void led_all_off(void);




#endif


