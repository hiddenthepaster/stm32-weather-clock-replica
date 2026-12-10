#include "board.h"
#include "stm32f4xx.h"
#include "string.h"
#include "stdio.h"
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


 void usart_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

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
    USART_Cmd(USART1, ENABLE);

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
int main(void)
{
	board_lowlevel_init();
	led_init(led1);
	usart_init();
	printf("hello mcu lover\r\n");
	printf("%d %s %f",123,"test",123.456);
	puts("puts");

  while (1)
  {
	while(USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == RESET);
	 uint8_t rdata=USART_ReceiveData(USART1);
	  printf("rdata:%c,ascll:%d\r\n",rdata,rdata);
	  cpu_delay_ms(1000);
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
