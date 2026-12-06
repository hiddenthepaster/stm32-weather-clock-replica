#include "board.h"

/* Private typedef -----------------------------------------------------------*/
void delay_ms(unsigned int ms) {
    volatile unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 21000; j++);  // 168MHz 下，大约 21000 次空循环接近 1ms
}



int main(void)
{
	board_lowlevel_init();
	led_init(led1);
	led_init(led2);
	led_init(led3);
  while (1)
  {
	  led_on(led1);
	  led_on(led2);
	  led_on(led3);
	  delay_ms(1000);
	  led_off(led1);
	  led_off(led2);
	  led_off(led3);
	  delay_ms(1000);

  }
}

