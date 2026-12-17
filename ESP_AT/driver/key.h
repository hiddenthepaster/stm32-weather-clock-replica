#ifndef __KEY_H_
#define __KEY_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"
#include <stdlib.h>
#include "key_desc.h"


void key_init(key_desc_t key);
bool key_read(key_desc_t key);

void key_press_callback_register(key_desc_t key,key_func_t func);

#endif

