
#include <Arduino.h>
#include <WiFi.h>

#include "user_config.h"
#include "hsys_logger.h"

#include "hsys_wifi.h"
#include "hsys_soft_timer.h"

#define __TAG__  "HS_WIFI "

#define EXEC_IF_NOT_NULL(x, ...) 		((x != NULL) ? x(__VA_ARGS__): (void)-1)

static hsys_wifi_t * _wifi_config;
static bool _is_initialized = false;
static fp_on_hsys_wifi_event_t _on_wifi_event_cb;

void hsys_wifi_start_ap();

void on_wifi_event_local_cb(WiFiEvent_t event) {
    // LOG_MSG_DEBUG("event: " + std::to_string(event));
    switch(event) {
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
        LOG_MSG_DEBUG("WiFi connected");
        LOG_MSG_DEBUG("IP address: %d.%d.%d.%d", WiFi.localIP()[0], WiFi.localIP()[1], WiFi.localIP()[2], WiFi.localIP()[3]);
        sprintf(_wifi_config->ip_addr, "%d.%d.%d.%d", WiFi.localIP()[0], WiFi.localIP()[1], WiFi.localIP()[2], WiFi.localIP()[3]);
        _wifi_config->is_connected = true;
        EXEC_IF_NOT_NULL(_on_wifi_event_cb, HSYS_WIFI_EVENT_STA_GOT_IP, _wifi_config);
        break;
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
        _wifi_config->is_connected = false;
        sprintf(_wifi_config->ip_addr, "----");
        EXEC_IF_NOT_NULL(_on_wifi_event_cb, HSYS_WIFI_EVENT_STA_DISCONNECTED, _wifi_config);
        break;
    case ARDUINO_EVENT_WIFI_AP_STACONNECTED:
        EXEC_IF_NOT_NULL(_on_wifi_event_cb, HSYS_WIFI_EVENT_AP_STACONNECTED, _wifi_config);
        break;
    case ARDUINO_EVENT_WIFI_AP_STADISCONNECTED:
        EXEC_IF_NOT_NULL(_on_wifi_event_cb, HSYS_WIFI_EVENT_AP_STADISCONNECTED, _wifi_config);
        break;
    case ARDUINO_EVENT_WIFI_AP_START:
        sprintf(_wifi_config->ip_addr, "192.168.1.4");
        EXEC_IF_NOT_NULL(_on_wifi_event_cb, HSYS_WIFI_EVENT_AP_START, _wifi_config);
        break;
    }
}

int32_t hsys_wifi_connect_station(){
    
    int32_t ret = 0;

    do{

        if(!_is_initialized){
            ret = -1;
            break;
        }

        LOG_MSG_DEBUG("Connecting to WiFi %s", _wifi_config->ssid);
        LOG_MSG_DEBUG("with password %s", _wifi_config->password);
        WiFi.disconnect();
        WiFi.begin(_wifi_config->ssid, _wifi_config->password);

    }while(false);

    return ret;

}


int32_t hsys_wifi_reconnect_station(){
    
    int32_t ret = 0;

    do{

        if(!_is_initialized){
            ret = -1;
            break;
        }

        LOG_MSG_DEBUG("Reconnecting to WiFi %s", _wifi_config->ssid);
        LOG_MSG_DEBUG("with password %s", _wifi_config->password);
        WiFi.disconnect();
        WiFi.begin(_wifi_config->ssid, _wifi_config->password);

    }while(false);

    return ret;

}

int32_t hsys_wifi_disconnect(){

    return 0;

}

int32_t hsys_wifi_reconnect(){

    return 0;

}

// int32_t hsys_wifi_set_config(hsys_wifi_t * wifi_config){    
//     _wifi_config.mode = wifi_config->mode;
//     memccpy(_wifi_config.ssid, wifi_config->ssid, 0, SIZE_OF_WIFI_SSID);
//     memccpy(_wifi_config.password, wifi_config->password, 0, SIZE_OF_WIFI_PASSWORD);
    
//     return 0;
// }

int32_t hsys_wifi_init(hsys_wifi_init_t wifi_init_config, hsys_wifi_t * wifi_handle, fp_on_hsys_wifi_event_t on_wifi_event_cb){

    int32_t ret = 0;

    do{
        LOG_MSG_DEBUG("Initializing WiFi...");

        if(wifi_handle == NULL || on_wifi_event_cb == NULL){
            LOG_MSG_ERROR("Critical Error!: wifi_handle or on_wifi_event_cb is NULL");
            ret = -1;

            while(1);
            // break;
        }

        wifi_handle->mode = wifi_init_config.mode;
        strncpy(wifi_handle->ssid, wifi_init_config.ssid, SIZE_OF_WIFI_SSID - 1);
        strncpy(wifi_handle->password, wifi_init_config.password, SIZE_OF_WIFI_PASSWORD - 1);
        wifi_handle->rssi_no_levels = wifi_init_config.rssi_no_levels;      

        _wifi_config = wifi_handle;
        WiFi.onEvent(on_wifi_event_local_cb);

        _on_wifi_event_cb = on_wifi_event_cb;
        _is_initialized = true; 
        
    }while(false);

    return ret;
}

void hsys_wifi_start_ap(){
    // Connect to Wi-Fi network with SSID and password
    LOG_MSG_DEBUG("Setting AP ....");

    WiFi.mode(WIFI_AP);    
    WiFi.softAP("Sky-4to20mA", "sky@1234");
    // IPAddress IP = WiFi.softAPIP();
}

void hsys_wifi_get_mac(uint8_t * mac_addr){
    esp_efuse_mac_get_default(mac_addr);
}

void hsys_wifi_get_mac_str(char * mac_str){

    if(!_is_initialized || (mac_str == NULL)){
        return;
    }

    uint8_t mac_addr[6] = {0}; // MAC addresses are 6 bytes long
    esp_efuse_mac_get_default(mac_addr);


    // Format the MAC address
    snprintf(mac_str, sizeof(mac_str), "%02X:%02X:%02X:%02X:%02X:%02X",
             mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

}

void hsys_wifi_get_rssi(int8_t * rssi){

    if(!_is_initialized){
        return;
    }

    if(WiFi.isConnected()){        
        *rssi = WiFi.RSSI();
    }
    else 
        *rssi = -125;

}

void hsys_wifi_get_ip_str(char * ip_str){
    
    if(!_is_initialized || (ip_str == NULL)){
        return;
    }

    if(WiFi.getMode() == WIFI_AP){
        sprintf(ip_str, "%s", WiFi.softAPIP().toString().c_str());
    }
    else{
        sprintf(ip_str, "%s", WiFi.localIP().toString().c_str());
    }
}

void hsys_wifi_get_rssi_level(uint8_t * rssi_level, uint8_t no_of_levels){

    if(!_is_initialized){
        return;
    }
    
    int rssi = -125;
    if(WiFi.isConnected()){        
        rssi = WiFi.RSSI();
    }
    else{
        *rssi_level = 0;
        return;
    }

    // Define RSSI range (example: -100 to -30 dBm)
    const int8_t rssi_min = -100;
    const int8_t rssi_max = -50;

    // Clamp the RSSI value to the defined range
    if (rssi < rssi_min) rssi = rssi_min;
    if (rssi > rssi_max) rssi = rssi_max;

    // Calculate the level
    uint8_t level = (uint8_t)(((rssi - rssi_min) * (no_of_levels-1)) / (rssi_max - rssi_min));

    // Ensure the level is within 0 to max_levels - 1
    *rssi_level = (level > (no_of_levels-2) ? no_of_levels-2 : level) + 1;
    // LOG_MSG_DEBUG("RSSI: " + std::to_string(rssi) + ", Level: " + std::to_string(*rssi_level));
}

bool hsys_wifi_isconnected(){

    if(!_is_initialized){
        return false;
    }

    if(WiFi.getMode() == WIFI_AP){
        return true;
    }
    else{
        return WiFi.isConnected();
    }

    return false;    
}

void hsys_wifi_connect(){

    if(!_is_initialized){
        LOG_MSG_ERROR("Critical Error! WiFi is not initialized yet.");
        return;
    }

    switch (_wifi_config->mode){
        case WIFI_MODE_STATION:
            hsys_wifi_connect_station();
            break;
        case WIFI_MODE_ACCESSPOINT:
        default:
            hsys_wifi_start_ap();
            break;
    }
}