#include "key.h"
#include "key_desc.h"



void key_init(key_desc_t  key)
{
	 if(key==NULL) 
	return ;
	EXTI_InitTypeDef   EXTI_InitStructure;
	GPIO_InitTypeDef   GPIO_InitStructure;
	NVIC_InitTypeDef   NVIC_InitStructure;

	GPIO_StructInit(&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = key->Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(key->Port, &GPIO_InitStructure);
	
	SYSCFG_EXTILineConfig(key->exti_port_src,key->exti_pin_src);
	
	EXTI_InitStructure.EXTI_Line = key->exti_line;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);
	
	NVIC_InitStructure.NVIC_IRQChannel = key->irqn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x04;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	
}

bool key_read(key_desc_t  key)
{
	return (GPIO_ReadInputDataBit(key->Port, key->Pin) == Bit_RESET);
}
void key_press_callback_register(key_desc_t key,key_func_t function)
{
	if(key!=NULL)
	{
	key->func=function;
	}
}

