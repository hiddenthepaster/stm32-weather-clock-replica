#ifndef __ST7735_H
#define __ST7735_H

#include "stm32f4xx.h"
#include <stdint.h>
#include "font.h"



#define ST7735_CS_PIN    GPIO_Pin_6
#define ST7735_RST_PIN   GPIO_Pin_7
#define ST7735_DC_PIN    GPIO_Pin_8
#define ST7735_PORT      GPIOB

void st7735_init(void);
void st7735_fill_screen(uint16_t color);
void st7735_draw_pixel(uint16_t x, uint16_t y, uint16_t color);
void st7735_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void st7735_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);



void st7735_draw_string_font(uint16_t x, uint16_t y, const char *str,
                             uint16_t color, uint16_t bg,
                             const font_t *font);
void st7735_draw_chinese_font(uint16_t x, uint16_t y, const char *hz,
                              uint16_t color, uint16_t bg,
                              const font_t *font);
void st7735_draw_char_font(uint16_t x, uint16_t y, char ch,
                           uint16_t color, uint16_t bg,
                           const font_t *font);
void st7735_draw_image_bytes(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint8_t *img);

#define COLOR_BLACK   0x0000
#define COLOR_WHITE   0xFFFF
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_BLUE    0x001F
#define COLOR_YELLOW  0xFFE0
#define COLOR_CYAN    0x07FF
#define COLOR_MAGENTA 0xF81F

#define ST7735_WIDTH   128
#define ST7735_HEIGHT  160



#endif

