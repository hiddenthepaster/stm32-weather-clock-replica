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
	esp_at_init();
	key_press_callback_register(key1,led1_toggle);
	usart_rx_callback_register(USART1,uart_process);

	printf("ESP-AT test start\r\n");

	esp_at_init();
    delay_ms(1500);     

    printf("ESP-AT init...\r\n");
    int retry = 0;
    while (!esp_at_test()) {
        printf("AT failed, retry %d\r\n", retry++);
        delay_ms(500);
        if (retry > 5) {
            printf("ESP-AT not responding, halt\r\n");
            while (1) {}
        }
    }
    printf("AT OK\r\n");

    /* 1. Wi-Fi */
    esp_at_wifi_mode_sta();
    if (!esp_at_connect_wifi("abcd", "1234567890")) {
        printf("WiFi connect failed\r\n");
        while (1) {}
    }
    printf("WiFi connected\r\n");

    /* 2. SNTP 配置并稍等同步 */
    if (!esp_at_sntp_config("ntp.aliyun.com")) {
        printf("SNTP config failed\r\n");
    }
    delay_ms(3000);

    /* 3. 取时间 */
    esp_date_time_t dt;
    if (esp_at_get_time(&dt)) {
        printf("Time: %04d-%02d-%02d %02d:%02d:%02d\r\n",
               dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);
    } else {
        printf("Get time failed\r\n");
        printf("resp:\r\n%s\r\n", esp_at_get_response());
    }

    /* 4. 取濮阳天气（明文 HTTP，避免 SNI 问题） */
    const char *resp = esp_at_http_get("http://wttr.in/Puyang?format=3");
    if (resp) {
        printf("Weather resp:\r\n%s\r\n", resp);
    } else {
        printf("HTTP weather failed\r\n");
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

