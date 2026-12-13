#ifndef __USART_H_
#define __USART_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"
#include "string.h"

void usart_init(void);

void usart_write(const char arr[]);


#endif


