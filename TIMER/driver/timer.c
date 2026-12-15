#include "timer.h"


void timer_init(void)
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct;
    NVIC_InitTypeDef         NVIC_InitStruct;

    // 1. 开启 TIM6 时钟 (APB1总线)

    // 2. 配置时基单元
    TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);
    
    // 预分频器：84MHz / 84 = 1MHz (即 1us 计数一次)
    TIM_TimeBaseInitStruct.TIM_Prescaler = 84 - 1; 
    
    // 自动重装载值：1000，即计数 1000 次触发一次更新中断 (1us * 1000 = 1ms)
    TIM_TimeBaseInitStruct.TIM_Period = 1000 - 1; // 注意：很多时候设为 1000-1 更好算
    
    // 向上计数模式
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up; 
    
    // 时钟分频，无分频
    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1; 
    
    TIM_TimeBaseInit(TIM6, &TIM_TimeBaseInitStruct);

    // 3. 清除更新中断标志位（初始化前先清一下，防止一开中断就误进）
    TIM_ClearFlag(TIM6, TIM_FLAG_Update);

    // 4. 开启 TIM6 的更新中断
    TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE);

    // 5. 配置 NVIC
    NVIC_InitStruct.NVIC_IRQChannel = TIM6_DAC_IRQn; // TIM6 和 DAC 共用这个中断向量
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0x05; // 抢占优先级 (数值越小越高)
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0x00;        // 子优先级
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // 6. 启动定时器
    TIM_Cmd(TIM6, ENABLE); 
}

void pwm_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;
    // 1. 开启时钟 (TIM3 在 APB1, GPIOB 在 AHB1)
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    // 2. 配置 GPIO (PB0 复用为 TIM3_CH3)
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource0, GPIO_AF_TIM3);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource4, GPIO_AF_TIM3);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 ;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;      // 复用模式
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;    // 推挽输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;      // 上拉
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 3. 配置定时器时基
    // 假设 TIM3 时钟为 84MHz。 
    // 分频 84，计数频率变为 1MHz (1us 计一次数)
    // ARR 设为 999，则周期为 1000us (即 1kHz 频率)
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1; 
    TIM_TimeBaseStructure.TIM_Prescaler = 84 - 1; 
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    // 4. 配置 PWM 输出模式 (通道 3)
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;        // PWM 模式 1
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; // 使能输出
    TIM_OCInitStructure.TIM_Pulse = 0;                       // 初始占空比为 0 (CCR=0)
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;// 高电平有效
    TIM_OC3Init(TIM3, &TIM_OCInitStructure);                 // 通道 3 初始化

    // 5. 使能预装载寄存器 (防止修改 CCR 时出现乱码/毛刺)
	TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);

    // 6. 启动定时器
    TIM_Cmd(TIM3, ENABLE);
}

void tim4_ic_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_ICInitTypeDef TIM_ICInitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* 1. 开启时钟：TIM4 在 APB1，GPIOB 在 AHB1 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    /* 2. 配置 PB6 复用为 TIM4_CH1 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource6, GPIO_AF_TIM4);
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* 3. 时基配置：1MHz 计数（1us 一个数），ARR 设大点避免溢出 */
    /* 84MHz / 84 = 1MHz，ARR = 65535-1 最大约 65ms 周期 */
    TIM_TimeBaseStructInit(&TIM_TimeBaseStructure);
    TIM_TimeBaseStructure.TIM_Prescaler     = 84 - 1;       // 1MHz
    TIM_TimeBaseStructure.TIM_Period        = 65535 - 1;    // 约 65.5ms 满量程
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);

    /* 4. 输入捕获 CH1：上升沿捕获 */
    TIM_ICStructInit(&TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_Channel     = TIM_Channel_1;
    TIM_ICInitStructure.TIM_ICPolarity  = TIM_ICPolarity_BothEdge;
    TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    TIM_ICInitStructure.TIM_ICFilter    = 0;
    TIM_ICInit(TIM4, &TIM_ICInitStructure);

    TIM_ITConfig(TIM4, TIM_IT_CC1, ENABLE);

    /* 5. NVIC */
    NVIC_InitStructure.NVIC_IRQChannel                   = TIM4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* 6. 启动 */
    TIM_Cmd(TIM4, ENABLE);
}
void pwm_set_duty(uint8_t duty_percent)
{
    if (duty_percent > 100) duty_percent = 100; // 安全检查
    
    // 计算 CCR 的值。ARR 是 1000，占空比 50% 就是 500。
    uint16_t compare_value = (1000 * duty_percent) / 100;
    
    // 更新 CCR3 寄存器
    TIM_SetCompare3(TIM3, compare_value);
}


volatile uint32_t t_rise = 0;
volatile uint32_t period_us = 0;
volatile uint8_t  edge_state = 0;   // 0=等待上升沿, 1=等待下降沿
volatile uint32_t high_us=0;

void TIM4_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM4, TIM_IT_CC1) != RESET)
    {

		uint32_t now = TIM_GetCapture1(TIM4);
		if(edge_state==0)
		{
			if(t_rise != 0)
			{
				period_us=now-t_rise;
			}
			t_rise=now;
			edge_state=1;
		}else
		{
			high_us =now-t_rise;
			edge_state=0;
		}
        TIM_ClearITPendingBit(TIM4, TIM_IT_CC1);
    }
}

