#ifndef __KEY_DESC_H_
#define __KEY_DESC_H_


#include "stm32f4xx.h"

typedef void (*key_func_t)(void);

struct key_desc
{
	GPIO_TypeDef* Port;
	uint16_t Pin;
	uint8_t exti_port_src;
	uint8_t exti_pin_src;
	uint32_t exti_line;
	uint8_t  irqn;
	key_func_t func;
};

typedef struct key_desc*  key_desc_t;





#endif

