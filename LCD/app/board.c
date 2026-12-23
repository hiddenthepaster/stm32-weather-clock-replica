#include "board.h"
#include "led_desc.h"
#include "led.h"
#include "key.h"
#include "key_desc.h"


static  struct led_desc led1_desc={GPIOC,GPIO_Pin_13, Bit_RESET,Bit_SET};
static  struct led_desc led2_desc={GPIOC,GPIO_Pin_7, Bit_RESET,Bit_SET};
static  struct led_desc led3_desc={GPIOC,GPIO_Pin_9, Bit_RESET,Bit_SET};
static struct key_desc key1_desc = {
    .Port          = GPIOA,
    .Pin           = GPIO_Pin_15,
    .exti_port_src = EXTI_PortSourceGPIOA,
    .exti_pin_src  = EXTI_PinSource15,
    .exti_line     = EXTI_Line15,
    .irqn          = EXTI15_10_IRQn,
    .func          = NULL
};

led_desc_t led1=&led1_desc;
led_desc_t led2=&led2_desc;
led_desc_t led3=&led3_desc;
key_desc_t key1=&key1_desc;


void board_lowlevel_init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
}

