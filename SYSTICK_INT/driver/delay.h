#ifndef __DELAY_H_
#define __DELAY_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"
#include "string.h"


void SysTick_Init(void);

void delay_us(uint32_t us);
void delay_ms(uint32_t ms);


#endif


