#ifndef __TIMER_H__
#define __TIMER_H__


#include "stm32f4xx.h"

void timer_init(void);
void pwm_init(void);
void pwm_set_duty(uint8_t duty_percent);
void tim4_ic_init(void);


#endif

