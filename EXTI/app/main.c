#include "board.h"
#include "stm32f4xx.h"
#include "string.h"
#include "stdio.h"


uint8_t last_cnt=0;
uint8_t now_cnt=0;

int main(void)
{
	board_lowlevel_init();
	led_init(led1);

	usart_init();
	printf("hello mcu lover\r\n");
	delay_ms(1000);
	printf("one second later\r\n");

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
	EXTI_InitTypeDef   EXTI_InitStructure;
	GPIO_InitTypeDef   GPIO_InitStructure;
	NVIC_InitTypeDef   NVIC_InitStructure;

	GPIO_StructInit(&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOA,EXTI_PinSource15);
	
	EXTI_InitStructure.EXTI_Line = EXTI_Line15;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0F;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
  
  
  
	bool key_flag=0;
  while (1)
  {
	  if(now_cnt!=last_cnt)
	  {
		  key_flag=(key_flag==0)?1:0;
		  
		  printf("key_pressed,cnt:%d\r\n",now_cnt);
		  last_cnt=now_cnt;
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
void EXTI15_10_IRQHandler(void)
{
    // 1. 检查是不是 15 号线触发的
    if (EXTI_GetITStatus(EXTI_Line15) != RESET)
    {
		now_cnt++;
        EXTI_ClearITPendingBit(EXTI_Line15);
    }
}