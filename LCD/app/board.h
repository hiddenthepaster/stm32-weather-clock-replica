#ifndef __BOARD_H_
#define __BOARD_H_

#include "led.h"
#include "key.h"
#include "usart.h"
#include "delay.h"
#include "timer.h"
#include "iic.h"
#include "esp_at.h"
#include "st7735.h"
#include "font.h"
#include "image.h"
#include "page.h"





void board_lowlevel_init(void);

extern  led_desc_t led1;
extern  led_desc_t led2;
extern  led_desc_t led3;
extern  key_desc_t key1;



#endif


