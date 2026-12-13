#ifndef __KEY_H_
#define __KEY_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"



void key_init(void);
bool key_read(uint8_t idx);



#endif

