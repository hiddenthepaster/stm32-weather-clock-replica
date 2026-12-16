#include "board.h"
#include "stm32f4xx.h"
#include "string.h"
#include "stdio.h"

#define EEPROM_SN_OFFSET  0
#define EEPROM_BOOT_COUNT 30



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
	
	i2c2_init();
	key_press_callback_register(key1,led1_toggle);
	usart_rx_callback_register(USART1,uart_process);
	printf("AT24C02 cross-page test start\r\n");

	const char default_sn[]="mydev_162555";
	char sn[12];
	if(at24c02_read(EEPROM_SN_OFFSET,(uint8_t*)sn,12)==0)
	{
		sn[11]='\0';
		if(memcmp(default_sn,sn,6)==0)
		{
			printf("board sn:%s \r\n",sn);
		}else
		{
			if(at24c02_write(EEPROM_SN_OFFSET, (const uint8_t*)default_sn, sizeof(default_sn)) != 0)
			{
				printf("[ERROR] eeprom write default sn failed \r\n");
			}
			else
			{
				printf("write default sn ok\r\n");
			}
		}
	}
	else
	{
		printf("[ERROR] eeprom read sn failed!!!\r\n");
	}
	
	
	union
	{
		uint32_t value;
		uint8_t data[4];
	}boot_count;
	
	if(at24c02_read(EEPROM_BOOT_COUNT, boot_count.data, sizeof(boot_count)) == 0)
{
	if (boot_count.value == 0xFFFFFFFF) {
	boot_count.value = 0;  // 全新芯片/无效数据
	}
	if (boot_count.value < 100ul * 10000ul)
	{
	boot_count.value++;
	}
	else
	{
	boot_count.value = 0;
	}
	printf("boot count: %lu\r\n", (unsigned long)boot_count.value);
	if (at24c02_write(EEPROM_BOOT_COUNT, boot_count.data, sizeof(boot_count)) != 0)
	{
	printf("[ERROR] eeprom write boot count failed!!!\r\n");
	}
}
else
{
	printf("[ERROR] eeprom read boot count failed!!!\r\n");
}
	
  while (1)
  {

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

