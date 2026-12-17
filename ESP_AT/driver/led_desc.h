#ifndef __LED_DESC_H_
#define __LED_DESC_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"


struct led_desc
{
	GPIO_TypeDef* Port;
	uint16_t Pin;
	BitAction OnBit;
	BitAction OffBit;
};
typedef struct led_desc* led_desc_t;

#endif
