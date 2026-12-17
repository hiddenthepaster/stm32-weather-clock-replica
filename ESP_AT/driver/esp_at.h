#ifndef __ESP_AT_H__
#define __ESP_AT_H__

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"
#include "string.h"
#include "stdbool.h"

typedef struct {
    uint16_t year;
    uint8_t  month;
    uint8_t  day;
    uint8_t  hour;
    uint8_t  minute;
    uint8_t  second;
    uint8_t  weekday;
} esp_date_time_t;

typedef struct {
    char ssid[64];
    bool connected;
} esp_wifi_info_t;



void esp_at_init(void);
bool esp_at_test(void);
bool esp_at_wifi_mode_sta(void);
bool esp_at_connect_wifi(const char *ssid, const char *pwd);
bool esp_at_sntp_config(const char *ntp_server);
bool esp_at_get_time(esp_date_time_t *dt);
const char *esp_at_http_get(const char *url);
const char *esp_at_get_response(void);


#endif


