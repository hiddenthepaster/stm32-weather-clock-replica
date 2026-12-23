#ifndef __IMAGE_H_
#define __IMAGE_H_



#include <stdint.h>

typedef struct
{
    uint16_t width;
    uint16_t height;
    const uint8_t *data;
} image_t;


extern const unsigned char gImage_pic[32768];
extern const unsigned char gImage_wifi_connect[40968];
extern const unsigned char gImage_main_image[40968];
extern const unsigned char gImage_err_connect[40968] ;
extern const unsigned char gImage_welcome[40968];


#endif
