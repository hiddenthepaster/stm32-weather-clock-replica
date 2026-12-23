#include "esp_at.h"
#include "stdio.h"

extern volatile uint32_t  g_sys_tick_ms;
static char rxbuf[1024];
static volatile uint16_t rxlen = 0;

 void esp_at_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef   NVIC_InitStructure;

	USART_StructInit(&USART_InitStructure);

	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource2,GPIO_AF_USART2);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource3,GPIO_AF_USART2);
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	/* Configure USART Rx as alternate function  */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	USART_InitStructure.USART_BaudRate = 115200;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;


	USART_Init(USART2,&USART_InitStructure);
	
	USART_ITConfig(USART2,USART_IT_RXNE,ENABLE);
    USART_Cmd(USART2, ENABLE);

	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority =0x05 ;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

}

static void esp_at_send(const char* s)
{
	while(*s)
	{
		while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET){};
        USART_SendData(USART2, (uint8_t)*s++);
	}
	while (USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET);
}

static void rxbuf_clear(void)
{
	rxlen = 0;
    rxbuf[0] = '\0';
}
static bool esp_at_command_ex(const char* cmd,const char* expect,uint32_t timeout_ms)
{
	rxbuf_clear();
	esp_at_send(cmd);
	esp_at_send("\r\n");
	
	uint32_t start=g_sys_tick_ms;
	while((g_sys_tick_ms-start)<timeout_ms)
	{
		if(strstr(rxbuf,"OK\r\n"))
		{
			return true;
		}
		if(strstr(rxbuf,"ERROR\r\n"))
		{
			return false;
		}
		if (expect && strstr(rxbuf, expect)) {
            // 有目标数据了，但后面可能还有 OK；简单起见先返回 true
            return true;
        }
	}
	return false;
	
}
static bool esp_at_command(const char *cmd, uint32_t timeout_ms)
{
    return esp_at_command_ex(cmd, NULL, timeout_ms);
}


void USART2_IRQHandler(void)
{
    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
        uint8_t ch = USART_ReceiveData(USART2);
        if (rxlen < sizeof(rxbuf) - 1)
        {
            rxbuf[rxlen++] = ch;
            rxbuf[rxlen] = '\0';
        }
        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
}
bool esp_at_test(void)
{
    return esp_at_command("AT", 1000);
}

const char *esp_at_get_response(void)
{
    return rxbuf;
}
bool esp_at_wifi_mode_sta(void)
{
    return esp_at_command("AT+CWMODE=1", 2000);
}
bool esp_at_connect_wifi(const char *ssid, const char *pwd)
{
    char cmd[160];
    snprintf(cmd, sizeof(cmd), "AT+CWJAP=\"%s\",\"%s\"", ssid, pwd);
    return esp_at_command(cmd, 15000);
}

bool esp_at_sntp_config(const char *ntp_server)
{
    char cmd[160];
    snprintf(cmd, sizeof(cmd), "AT+CIPSNTPCFG=1,8,\"%s\"", ntp_server);
    return esp_at_command(cmd, 2000);
}

static uint8_t mon_to_num(const char *m)
{
    const char *months[] = {"Jan","Feb","Mar","Apr","May","Jun",
                            "Jul","Aug","Sep","Oct","Nov","Dec"};
    for (int i = 0; i < 12; i++) if (!strcmp(m, months[i])) return i + 1;
    return 0;
}

static uint8_t wday_to_num(const char *w)
{
    const char *ws[] = {"Mon","Tue","Wed","Thu","Fri","Sat","Sun"};
    for (int i = 0; i < 7; i++) if (!strcmp(w, ws[i])) return i + 1;
    return 0;
}
bool esp_at_get_time(esp_date_time_t *dt)
{
    if (!esp_at_command("AT+CIPSNTPTIME?", 2000))
        return false;

    char *p = strstr(rxbuf, "+CIPSNTPTIME:");
    if (!p) return false;

    char wd[4], mon[4];
    if (sscanf(p, "+CIPSNTPTIME:%3s %3s %hhu %hhu:%hhu:%hhu %hu",
               wd, mon, &dt->day, &dt->hour, &dt->minute, &dt->second, &dt->year) != 7)
        return false;

    dt->weekday = wday_to_num(wd);
    dt->month = mon_to_num(mon);
    return true;
}
const char *esp_at_http_get(const char *url)
{
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "AT+HTTPCGET=\"%s\"", url);
    if (!esp_at_command(cmd,10000))
        return NULL;
    return rxbuf;
}

