#include "board.h"
#include "stm32f4xx.h"
#include "string.h"
#include "stdio.h"


extern uint32_t  g_sys_tick_ms;
bool print_flag=false;
uint32_t time=0;
static void led1_toggle()
{
	static bool state=false;
	led_set(led1,state);
	state=!state;
}
static void uart_process(uint8_t data)
{
		printf("receved:%d\r\n",data);	
}

extern uint32_t period_us;
extern uint32_t high_us;
int main(void)
{
	board_lowlevel_init();
	SysTick_Init();
	led_init(led1);
	key_init(key1);
	usart_init();
	timer_init();
	pwm_init();
	pwm_set_duty(40); 
	tim4_ic_init(); 
	key_press_callback_register(key1,led1_toggle);
	usart_rx_callback_register(USART1,uart_process);
    printf("USART1 Test Started\r\n");
  
  while (1)
  {
	         // ºôÎüµÆ£ºÖð½¥±äÁÁ

uint32_t duty = period_us ? (high_us * 100 / period_us) : 0;
printf("period=%lu us, high=%lu us, duty=%lu%%\r\n", period_us, high_us, duty);


	  if(print_flag)
	{
		printf("runing time:%d\r\n",time++);
		print_flag=false;
	}
	
  }
} 

void SysTick_Handler(void)
{
    g_sys_tick_ms++;
	static int cnt=0;
	cnt++;
	if(cnt>1000)
	{
		print_flag=true;
		cnt=0;
	}
	
}
void EXTI15_10_IRQHandler(void)
{

    if (EXTI_GetITStatus(key1->exti_line) != RESET)
    {
		if(key1->func!=NULL)
		{
			key1->func();
		}
        EXTI_ClearITPendingBit(key1->exti_line);
    }
}
void TIM6_DAC_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM6, TIM_IT_Update) != RESET)
    {
		static int count=0;
		static bool state=false;
		if(++count>=1000)
		{
			led_set(led1,state);
			state=!state;
			count=0;
		}
        TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
    }
}

