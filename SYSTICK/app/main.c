#include "board.h"
#include "stm32f4xx.h"

/* Private typedef -----------------------------------------------------------*/
void delay_ms(unsigned int ms) {
    volatile unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 21000; j++);  // 168MHz 下，大约 21000 次空循环接近 1ms
}

void cpu_delay_us(uint32_t us)
{
	SysTick->LOAD = SystemCoreClock / 1000 /1000 * us-1;
	SysTick->VAL=0;
	SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk ;
	while((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)==0);
	SysTick->CTRL  &= ~ SysTick_CTRL_ENABLE_Msk ;
}
void cpu_delay_ms(uint32_t ms)
{
	while(ms--)
	{
		cpu_delay_us(1000);
	}
}

int main(void)
{
	board_lowlevel_init();
	led_init(led1);
  while (1)
  {
	  for(uint8_t i=0;i<3;i++)
	  {
	  led_on(led1);
	  cpu_delay_ms(200);
	  led_off(led1);
	  cpu_delay_ms(200);
	  }	  
	  for(uint8_t i=0;i<3;i++)
	  {
	  led_on(led1);
	  cpu_delay_ms(600);
	  led_off(led1);
	  cpu_delay_ms(600);
	  }
	  for(uint8_t i=0;i<3;i++)
	  {
	  led_on(led1);
	  cpu_delay_ms(200);
	  led_off(led1);
	  cpu_delay_ms(200);
	  }
	  cpu_delay_ms(1000);

  }
}

