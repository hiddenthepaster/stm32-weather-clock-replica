#include "board.h"
#include "stm32f4xx.h"
#include "string.h"
#include "stdio.h"




int main(void)
{
	board_lowlevel_init();
	led_init(led1);
	key_init();
	usart_init();
	printf("hello mcu lover\r\n");
	delay_ms(1000);
	printf("one second later\r\n");

	bool key_flag=0;
	uint8_t cnt=0;
  while (1)
  {
	  
	  if(key_read(1))
	  {
		  key_flag=(key_flag==0)?1:0;
		  printf("key_pressed,cnt:%d\r\n",cnt++);
		  while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_15)==Bit_RESET);
		  
	  }
	  if(key_flag)
	  {
		  led_on(led1);
	  }else
	  {
		  led_off(led1);
	  }
  }
}
