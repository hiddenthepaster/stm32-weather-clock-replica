#include "st7735.h"
#include "page.h"
#include "font.h"
#include "image.h"


void err_page_display(void)
{
	
		st7735_fill_screen(COLOR_BLACK);
	st7735_draw_image_bytes(0,0,128,160,gImage_err_connect);

}

