#include "led.h"

void led_init(void)
{
  GPIO_InitTypeDef  GPIO_InitStructure;
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

  /* Configure PG6 and PG8 in output pushpull mode */
  GPIO_InitStructure.GPIO_Pin =  LED_PIN ;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
  GPIO_Init(LED_PORT, &GPIO_InitStructure);

}
void led_set(uint8_t idx,bool onoff)
{
	switch(idx)
	{
		case 1:
			GPIO_WriteBit(LED_PORT,LED_PIN,onoff? Bit_SET:Bit_RESET);
		default:
			break;
	}
}
void led_on(uint8_t idx)
{
	led_set(idx,1);
}
void led_off(uint8_t idx)
{
	led_set(idx,0);
}



