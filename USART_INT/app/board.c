#include "board.h"
#include "led_desc.h"
#include "led.h"

static  struct led_desc led1_desc={GPIOC,GPIO_Pin_13, Bit_RESET,Bit_SET};
static  struct led_desc led2_desc={GPIOC,GPIO_Pin_7, Bit_RESET,Bit_SET};
static  struct led_desc led3_desc={GPIOC,GPIO_Pin_9, Bit_RESET,Bit_SET};

led_desc_t led1=&led1_desc;
led_desc_t led2=&led2_desc;
led_desc_t led3=&led3_desc;

void board_lowlevel_init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
}

