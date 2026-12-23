#include "delay.h"


/*方案1:
void delay_us(uint32_t us)
{
	SysTick->LOAD = SystemCoreClock / 1000 /1000 * us-1;
	SysTick->VAL=0;
	SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk ;
	while((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)==0);
	SysTick->CTRL  &= ~ SysTick_CTRL_ENABLE_Msk ;
}
void delay_ms(uint32_t ms)
{
	while(ms--)
	{
		delay_us(1000);
	}
}
*/
volatile uint32_t  g_sys_tick_ms;


void SysTick_Init(void)
{
    // 重装载值为 1ms 的周期数 (168MHz 下为 168000)
    SysTick->LOAD = SystemCoreClock / 1000 - 1;
    SysTick->VAL = 0;
    // 开启：内核时钟 + 使能中断 + 启动计数
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | 
                    SysTick_CTRL_TICKINT_Msk   | 
                    SysTick_CTRL_ENABLE_Msk;
    NVIC_SetPriority(SysTick_IRQn, 15);
}


void delay_us(uint32_t us)
{
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;
    // 1us 对应的时钟节拍数 (168)
    uint32_t reload = SysTick->LOAD + 1; 
    uint32_t ticks_per_us = SystemCoreClock / 1000000; 

    // 一共需要等待的节拍数
    ticks = us * ticks_per_us;
    
    // 读取开始时的计数器值
    told = SysTick->VAL;

    while (1)
    {
        tnow = SysTick->VAL;
        if (tnow != told)
        {
            if (tnow < told) 
                tcnt += told - tnow;       // 正常向下计数
            else 
                tcnt += reload - tnow + told; // 跨越了重装载，发生中断翻转
                
            told = tnow; // 更新旧值
            
            if (tcnt >= ticks) break; // 时间到了，退出循环
        }
    }
}
void delay_ms(uint32_t ms)
{
    uint32_t start = g_sys_tick_ms;
    // 利用 unsigned 类型的溢出特性，即使 g_sys_tick_ms 翻转也能正确计算
    while ((g_sys_tick_ms - start) < ms); 
}



