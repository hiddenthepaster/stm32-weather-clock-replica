#ifndef __USART_H_
#define __USART_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"
#include "string.h"

typedef  void(*usart_func_t)(uint8_t data);


void usart_init(void);

void usart_write(const char arr[]);

void  usart_rx_callback_register(USART_TypeDef* USARTx,usart_func_t task);

#endif


