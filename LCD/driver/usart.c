#include "usart.h"
#include "stdio.h"

static usart_func_t usart1_func;
static usart_func_t usart2_func;
static usart_func_t usart3_func;
 void usart_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef   NVIC_InitStructure;

	USART_StructInit(&USART_InitStructure);

	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1);
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	/* Configure USART Rx as alternate function  */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	USART_InitStructure.USART_BaudRate = 115200;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;


	USART_Init(USART1,&USART_InitStructure);
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
    USART_Cmd(USART1, ENABLE);

	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority =0x04 ;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

}

void usart_write(const char arr[])
{
	int len = strlen(arr);
	for(uint8_t i=0;i<len;i++)
	{
		USART_ClearFlag(USART1,USART_FLAG_TC);
		USART_SendData(USART1,arr[i]);
	  while(USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);

	}
}


int fputc(int c,FILE* stream)
{
	(void)stream;
	USART_ClearFlag(USART1,USART_FLAG_TC);
	USART_SendData(USART1,c);
	while(USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
	return c;
}

void  usart_rx_callback_register(USART_TypeDef* USARTx,usart_func_t task)
{
	if(USARTx ==USART1)
	{
		usart1_func=task;
	}
	else if(USARTx ==USART2)
	{
		usart2_func=task;
	}	else if(USARTx ==USART3)
	{
		usart3_func=task;
	}
}
volatile uint8_t rx_data = 0; 
void USART1_IRQHandler(void)
{
	if(USART_GetITStatus(USART1,USART_IT_RXNE)==SET)
	{
		rx_data = USART_ReceiveData(USART1);
        usart1_func(rx_data);
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
	}
}

