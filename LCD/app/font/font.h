#ifndef __FONT_H_
#define __FONT_H_


#include <stdint.h>
#include <string.h>


typedef struct {
    const char *name;
    const uint8_t *model;
} font_chinese_t;

typedef struct {
    const uint8_t *ascii_model;
    const font_chinese_t *chinese;
    uint8_t size;
} font_t;

extern const font_t font16;


#endif

