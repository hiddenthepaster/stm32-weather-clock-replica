/**
  ******************************************************************************
  * @file    GPIO/GPIO_IOToggle/main.c 
  * @author  MCD Application Team
  * @version V1.8.1
  * @date    27-January-2022
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 0 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "stm32f4xx.h"
#include "led.h"

/** @addtogroup STM32F4xx_StdPeriph_Examples
  * @{
  */

/** @addtogroup GPIO_IOToggle
  * @{
  */ 

/* Private typedef -----------------------------------------------------------*/
void delay_ms(unsigned int ms) {
    volatile unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 21000; j++);  // 168MHz 下，大约 21000 次空循环接近 1ms
}/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
void led_breath(int duty,int time)
{
	for(int j=0;j<time;j++)
	{
		led_on(1);
		for(int i=0;i<duty;i++);
		led_off(1);
		for(int i=duty;i<100;i++);
	}
}
/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
int main(void)
{

	led_init();
	int period=100;
  while (1)
  {
	  
	for(int d=0;d<period;d++)
	  {
		led_breath(d,800);
	  }
	  	for(int d=period;d>0;d--)
	  {
		led_breath(d,800);
	  }
  }
}

