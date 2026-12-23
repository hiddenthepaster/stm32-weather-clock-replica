#ifndef __IIC_H
#define __IIC_H
#include "stm32f4xx.h"
#include <stdint.h>

void i2c2_init(void);
uint8_t at24c02_write(uint8_t mem_addr, const uint8_t *buf, uint16_t len);
uint8_t at24c02_read(uint8_t mem_addr, uint8_t *buf, uint16_t len);
uint8_t at24c02_write_byte(uint8_t mem_addr, uint8_t data);
uint8_t at24c02_read_byte(uint8_t mem_addr);

#endif


