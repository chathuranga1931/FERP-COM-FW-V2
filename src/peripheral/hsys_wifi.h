
#ifndef _HSYS_WIFI_H_
#define _HSYS_WIFI_H_

#include <stdio.h>
#include <stdbool.h>

#include <string>

#include "user_config.h"

// #define SIZE_OF_WIFI_SSID 32
// #define SIZE_OF_WIFI_PASSWORD 32
// #define SIZE_OF_MAC_ADDRESS 32
// #define SIZE_OF_IP_ADDRESS 32

typedef enum{
    HSYS_WIFI_EVENT_STA_GOT_IP,
    HSYS_WIFI_EVENT_STA_DISCONNECTED,
    HSYS_WIFI_EVENT_STA_RSSI_CHANGED,
    HSYS_WIFI_EVENT_AP_START,
    HSYS_WIFI_EVENT_AP_STACONNECTED,
    HSYS_WIFI_EVENT_AP_STADISCONNECTED,
    
    HSYS_WIFI_EVENT_SIZE,
}hsys_wifi_event_t;

typedef enum{
    WIFI_MODE_ACCESSPOINT = 0,
    WIFI_MODE_STATION,
}hsys_wifi_mode_t;

typedef struct{
    hsys_wifi_mode_t mode;
    char ssid[SIZE_OF_WIFI_SSID];
    char password[SIZE_OF_WIFI_PASSWORD];
    char mac_addr[SIZE_OF_MAC_ADDRESS];
    char ip_addr[SIZE_OF_IP_ADDRESS];
    uint8_t rssi_no_levels;
    uint8_t rssi_level;
    int8_t rssi;
    bool is_connected;    
}hsys_wifi_t;

typedef struct{
    hsys_wifi_mode_t mode;
    char ssid[SIZE_OF_WIFI_SSID];
    char password[SIZE_OF_WIFI_PASSWORD];
    uint8_t rssi_no_levels;
}hsys_wifi_init_t;

typedef void (*fp_on_hsys_wifi_event_t)(hsys_wifi_event_t event, void * arg);

int32_t hsys_wifi_init(hsys_wifi_init_t wif_init, hsys_wifi_t * wifi_config, fp_on_hsys_wifi_event_t on_wifi_event_cb);
void hsys_wifi_get_rssi_level(uint8_t * rssi_level, uint8_t no_of_levels);
void hsys_wifi_get_rssi(int8_t * rssi);
void hsys_wifi_get_mac(uint8_t * mac_addr);
void hsys_wifi_get_mac_str(char * mac_addr_str);
void hsys_wifi_get_ip_str(char * ip_str);
void hsys_wifi_connect();
bool hsys_wifi_isconnected();
int32_t hsys_wifi_reconnect_station();

#endif // _HSYS_WIFI_H_
