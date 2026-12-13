#include "board.h"
#include "stm32f4xx.h"
#include "string.h"
#include "stdio.h"


uint8_t last_cnt=0;
uint8_t now_cnt=0;
extern uint32_t  g_sys_tick_ms;

int main(void)
{
	board_lowlevel_init();
	SysTick_Init();
	led_init(led1);

	usart_init();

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
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x04;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
  
   printf("USART1 Test Started. Type something to see Echo:\r\n");
  
  while (1)
  {
	  if(now_cnt!=last_cnt)
	  {
		  
		  printf("key_pressed,cnt:%d\r\n",now_cnt);
		  last_cnt=now_cnt;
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
void SysTick_Handler(void)
{
    g_sys_tick_ms++;
	static int cnt=0;
	cnt++;
	if(cnt>500)
	{
		if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_13)==Bit_SET)
		{
		GPIO_WriteBit(GPIOC,GPIO_Pin_13,Bit_RESET);
		}else
		{
		GPIO_WriteBit(GPIOC,GPIO_Pin_13,Bit_SET);
		}
		cnt=0;
	}
	
}
