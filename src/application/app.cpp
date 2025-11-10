

#include "app.h"

#include "hsys_logger.h"

#include "hsys_taskrunner.hpp"
#include "hsys_config.h"

#include "board.h"
#include "version.h"

#include "pumpedEvent.pb.h"

#include "app_cloud/cube_sphere_api.h"

#include "app_fuel/pumps/nozzle_event.h"

#include "app_mqtt/app_mqtt.h"

#define __TAG__  "APP_APP "

enum AppId_t
{
    APP_ID_CONFIG,
    APP_ID_WIFI,
    APP_ID_CLOUD,
    APP_ID_WEBSERVER,
    APP_ID_BUZZER,
    APP_ID_FUEL,
    APP_ID_ESP07,
    APP_ID_HW,
    APP_ID_BTN_PRINT,
    APP_ID_BTN_DEFAULT,
    APP_ID_MQTT,
    APP_ID_INTERNET,
    APP_ID_RETXMIT,
    APP_ID_OTA,
    APP_ID_TIMING,
    APP_ID_SD,
    APP_ID_SPIFFS,

    APP_ID_MAX
};

event_table_t _event_tables[APP_ID_MAX] = {0};
int _no_event_tables = APP_ID_MAX;
extern app_config_t _app_config;

static int8_t device_rssi_level = -100;
static uint8_t device_ip_address[SIZE_OF_IP_ADDRESS] = "---";

void app_wifi_on_event(app_wifi_event_t event, void * arg)
{    

    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_wifi_event){
            _event_tables[i].on_wifi_event(event, arg);
        }
    }

    switch(event){
        case HSYS_WIFI_EVENT_STA_RSSI_CHANGED:
        {
            int8_t * rssi = (int8_t *)arg;
            if(rssi != NULL){
                device_rssi_level = *rssi;
                LOG_MSG_DEBUG("Device RSSI Level: %d", device_rssi_level);
            }
        }
        break;

        case HSYS_WIFI_EVENT_STA_GOT_IP:
        {
            if(arg != NULL){
                hsys_wifi_t * wifi = (hsys_wifi_t *)arg;
                if(wifi != NULL){
                    memcpy(device_ip_address, wifi->ip_addr, SIZE_OF_IP_ADDRESS);
                    LOG_MSG_DEBUG("Device IP Address: %s", wifi->ip_addr);
                }
            }
        }
        break;

        default:
        {

        }
        break;
    }
}

void app_ota_on_event(app_ota_event_t event, void * arg)
{

}

static uint32_t _app_fuel_event_count = 0;

void app_fuel_on_event(app_fuel_event_t event, void * arg)
{
    
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_fuel_event){
            _event_tables[i].on_fuel_event(event, arg);
        }
    }

    switch(event){
        case APP_FUEL_EVENT_PUMPING_STARTED:
            // LOG_MSG_DEBUG("Pumping started");
        break;
        
        case APP_FUEL_EVENT_PUMPING_STOPPED:
            // LOG_MSG_DEBUG("Pumping stopped");
        break;
        
        case APP_FUEL_EVENT_PUMPED:
        {            
            _app_fuel_event_count++;
            LOG_MSG_DEBUG("Pumped event count: %d", _app_fuel_event_count);
        }
        break;

        default:
        break;
    }
}

static char _esp07_fw_version[SIZE_OF_ESP07_FW_VERSION] = {0};

void app_esp07_on_event(app_esp07_event_t event, void * arg)
{
    for(int i=0; i<_no_event_tables; i++)
    {
        if(_event_tables[i].on_esp07_event)
        {
            _event_tables[i].on_esp07_event(event, arg);
        }
    }

    switch(event)
    {
        case APP_ESP07_EVENT_FW_VERSION_LOADED:
            if(arg != NULL)
            {
                sprintf(_esp07_fw_version, "%s", (char *)arg);
                LOG_MSG_ERROR("ESP07 Firmware Version is %s", _esp07_fw_version);
            }
        break;

        default:
            // LOG_MSG_DEBUG("Unhandled ESP07 event: %d", (int)event);
        break;
    }
}

void app_config_on_event(app_config_event_t event, void * arg)
{
    LOG_MSG_DEBUG("on config event %d", (int)event);
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_config_event){
            _event_tables[i].on_config_event(event, arg);
        }
    }
}

void app_cloud_on_event(app_cloud_event_t event, void * arg)
{
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_cloud_event){
            _event_tables[i].on_cloud_event(event, arg);
        }
    }
}

void app_logging_on_event(app_logging_event_t event, void * arg)
{

}

void app_led_on_event(app_led_event_t event, void * arg)
{
}

void app_printer_on_event(app_printer_event_t event, void * arg)
{

}

void app_print_btn_on_event(app_print_btn_event_t event, void * arg)
{

    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_print_btn_event){
            _event_tables[i].on_print_btn_event(event, arg);
        }
    }
}

void app_default_btn_on_event(app_default_btn_event_t event, void * arg)
{
    switch(event){
        case APP_DEFAULT_BTN_SHORT_PRESSED:
            break;
        case APP_DEFAULT_BTN_LONG_PRESSED:
            break;
        default:
            break;
    }
}

void app_buzzer_on_event(app_buzzer_event_t event, void * arg)
{

}

void app_mqtt_on_event(app_mqtt_event_t event, void * arg)
{
    LOG_MSG_DEBUG("Mqtt event: %d", (int)event);
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_mqtt_event){
            _event_tables[i].on_mqtt_event(event, arg);
        }
    }
}

void _on_internet_event(app_internet_event_t event, void * arg)
{
    LOG_MSG_DEBUG("Internet event: %d", (int)event);
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_internet_event){
            _event_tables[i].on_internet_event(event, arg);
        }
    }
}

void app_timing_on_event(app_timing_event_t event, void * arg)
{

}

void app_screen_on_event(app_screen_event_t event, void * arg)
{

}

void app_retransmission_on_event(app_retransmission_event_t event, void * arg)
{

}

void app_spiffs_on_event(app_spiffs_event_t event, void * arg)
{
    
    LOG_MSG_DEBUG("on SPIFFS event %d", (int)event);
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_spiffs_event){
            _event_tables[i].on_spiffs_event(event, arg);
        }
    }
}

static uint64_t _sd_card_size = 0;
static bool _is_sd_card_ready = false;

void app_sd_on_event(app_sd_event_t event, void * arg)
{
    LOG_MSG_DEBUG("on SD event %d", (int)event);
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_sd_event){
            _event_tables[i].on_sd_event(event, arg);
        }
    }

    switch(event){
        case APP_SD_EVNT_SD_READY:
            LOG_MSG_DEBUG("SD card is ready");
            if(arg != NULL)
            {
                uint64_t * card_size = (uint64_t *)arg;
                _sd_card_size = *card_size;
                _is_sd_card_ready = true;
                LOG_MSG_DEBUG("SD Card Size: %lldMB", _sd_card_size);
            } 
            else 
            {
                LOG_MSG_DEBUG("SD Card Size: Unknown");
            }        
        break;
        
        default:
            LOG_MSG_DEBUG("Unhandled SD event: %d", (int)event);
        break;
    }
}

void app_webserver_on_event(app_webserver_event_t event, void * arg)
{
    LOG_MSG_DEBUG("on webserver event %d", (int)event);
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_webserver_event){
            _event_tables[i].on_webserver_event(event, arg);
        }
    }
}

void app_hw_on_event(app_hw_event_t event, void * arg)
{

    LOG_MSG_DEBUG("on hw event %d", (int)event);
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_hw_event){
            _event_tables[i].on_hw_event(event, arg);
        }
    }
}

void app_time_on_event(app_timeman_event_t event, void * arg)
{
    
    LOG_MSG_DEBUG("on time event %d", (int)event);
    for(int i=0; i<_no_event_tables; i++){
        if(_event_tables[i].on_timeman_event){
            _event_tables[i].on_timeman_event(event, arg);
        }
    }
      
    if(arg != NULL){
        time_t * new_time = (time_t *)arg;
        LOG_MSG_DEBUG("Time event with time: %ld", *new_time);
        
        // Get current system time
        time_t current_time = time(NULL);
        
        // Only update if the new time is in the future
        if(*new_time > current_time){
            LOG_MSG_DEBUG("Updating system time from %ld to %ld", current_time, *new_time);
            
            // Update system time
            struct timeval tv;
            tv.tv_sec = *new_time;
            tv.tv_usec = 0;
            
            if(settimeofday(&tv, NULL) < 0){
                LOG_MSG_ERROR("Failed to set system time");
            }
        } else {
            LOG_MSG_DEBUG("Received time (%ld) is not newer than current time (%ld), ignoring", 
                            *new_time, current_time);
        }
    }    
}

const char* root_ca = \
"-----BEGIN CERTIFICATE-----\n"
"MIIFYjCCBEqgAwIBAgIQd70NbNs2+RrqIQ/E8FjTDTANBgkqhkiG9w0BAQsFADBX\n"
"MQswCQYDVQQGEwJCRTEZMBcGA1UEChMQR2xvYmFsU2lnbiBudi1zYTEQMA4GA1UE\n"
"CxMHUm9vdCBDQTEbMBkGA1UEAxMSR2xvYmFsU2lnbiBSb290IENBMB4XDTIwMDYx\n"
"OTAwMDA0MloXDTI4MDEyODAwMDA0MlowRzELMAkGA1UEBhMCVVMxIjAgBgNVBAoT\n"
"GUdvb2dsZSBUcnVzdCBTZXJ2aWNlcyBMTEMxFDASBgNVBAMTC0dUUyBSb290IFIx\n"
"MIICIjANBgkqhkiG9w0BAQEFAAOCAg8AMIICCgKCAgEAthECix7joXebO9y/lD63\n"
"ladAPKH9gvl9MgaCcfb2jH/76Nu8ai6Xl6OMS/kr9rH5zoQdsfnFl97vufKj6bwS\n"
"iV6nqlKr+CMny6SxnGPb15l+8Ape62im9MZaRw1NEDPjTrETo8gYbEvs/AmQ351k\n"
"KSUjB6G00j0uYODP0gmHu81I8E3CwnqIiru6z1kZ1q+PsAewnjHxgsHA3y6mbWwZ\n"
"DrXYfiYaRQM9sHmklCitD38m5agI/pboPGiUU+6DOogrFZYJsuB6jC511pzrp1Zk\n"
"j5ZPaK49l8KEj8C8QMALXL32h7M1bKwYUH+E4EzNktMg6TO8UpmvMrUpsyUqtEj5\n"
"cuHKZPfmghCN6J3Cioj6OGaK/GP5Afl4/Xtcd/p2h/rs37EOeZVXtL0m79YB0esW\n"
"CruOC7XFxYpVq9Os6pFLKcwZpDIlTirxZUTQAs6qzkm06p98g7BAe+dDq6dso499\n"
"iYH6TKX/1Y7DzkvgtdizjkXPdsDtQCv9Uw+wp9U7DbGKogPeMa3Md+pvez7W35Ei\n"
"Eua++tgy/BBjFFFy3l3WFpO9KWgz7zpm7AeKJt8T11dleCfeXkkUAKIAf5qoIbap\n"
"sZWwpbkNFhHax2xIPEDgfg1azVY80ZcFuctL7TlLnMQ/0lUTbiSw1nH69MG6zO0b\n"
"9f6BQdgAmD06yK56mDcYBZUCAwEAAaOCATgwggE0MA4GA1UdDwEB/wQEAwIBhjAP\n"
"BgNVHRMBAf8EBTADAQH/MB0GA1UdDgQWBBTkrysmcRorSCeFL1JmLO/wiRNxPjAf\n"
"BgNVHSMEGDAWgBRge2YaRQ2XyolQL30EzTSo//z9SzBgBggrBgEFBQcBAQRUMFIw\n"
"JQYIKwYBBQUHMAGGGWh0dHA6Ly9vY3NwLnBraS5nb29nL2dzcjEwKQYIKwYBBQUH\n"
"MAKGHWh0dHA6Ly9wa2kuZ29vZy9nc3IxL2dzcjEuY3J0MDIGA1UdHwQrMCkwJ6Al\n"
"oCOGIWh0dHA6Ly9jcmwucGtpLmdvb2cvZ3NyMS9nc3IxLmNybDA7BgNVHSAENDAy\n"
"MAgGBmeBDAECATAIBgZngQwBAgIwDQYLKwYBBAHWeQIFAwIwDQYLKwYBBAHWeQIF\n"
"AwMwDQYJKoZIhvcNAQELBQADggEBADSkHrEoo9C0dhemMXoh6dFSPsjbdBZBiLg9\n"
"NR3t5P+T4Vxfq7vqfM/b5A3Ri1fyJm9bvhdGaJQ3b2t6yMAYN/olUazsaL+yyEn9\n"
"WprKASOshIArAoyZl+tJaox118fessmXn1hIVw41oeQa1v1vg4Fv74zPl6/AhSrw\n"
"9U5pCZEt4Wi4wStz6dTZ/CLANx8LZh1J7QJVj2fhMtfTJr9w4z30Z209fOU0iOMy\n"
"+qduBmpvvYuR7hZL6Dupszfnw0Skfths18dG9ZKb59UhvmaSGZRVbNQpsg3BZlvi\n"
"d0lIKO2d1xozclOzgjXPYovJJIultzkMu34qQb9Sz/yilrbCgj8=\n"
"-----END CERTIFICATE-----\n";


#define ADD_NOZZLE_PRINT_CONFIG(index) \
    { "nozzel_id_for_print_" #index,        HSYS_TYPE_STRING,         _app_config.app.nozzle[index].nozzel_id_for_print,        SIZE_OF_NOZZELID           }, \
    { "fuel_type_str_for_print_" #index,    HSYS_TYPE_STRING,         _app_config.app.nozzle[index].fuel_type_str_for_print,    SIZE_OF_FUEL_TYPE_STR      }

#define ADD_NOZZLE_CLOUD_CONFIG(index) \
	{ "uuid_" #index,                       HSYS_TYPE_STRING,         _app_config.app.fix_nzzle[index].uuid,    	            SIZE_OF_UUID               }, \
	{ "nozzel_id_" #index,                  HSYS_TYPE_STRING,         _app_config.app.fix_nzzle[index].nozzle_id,               SIZE_OF_NOZZELID           }, \
	{ "fuel_type_" #index,                  HSYS_TYPE_STRING,         _app_config.app.fix_nzzle[index].fuel_type,               SIZE_OF_FUEL_TYPE          }, \
	{ "fuel_type_str_" #index,              HSYS_TYPE_STRING,         _app_config.app.fix_nzzle[index].fuel_type_str,           SIZE_OF_FUEL_TYPE_STR      }

#define NO_CONFIGS					(4 + (6 * NO_NOZZELS) + 15)
static config_t _tbl_configs[NO_CONFIGS] = {
	{ "ssid",                               HSYS_TYPE_STRING,         _app_config.wifi.ssid,                                    SIZE_OF_WIFI_SSID          },
	{ "password",                           HSYS_TYPE_STRING,         _app_config.wifi.password,                                SIZE_OF_WIFI_PASSWORD      },
	ADD_NOZZLE_PRINT_CONFIG(0),
	ADD_NOZZLE_PRINT_CONFIG(1),
    { "cloud_url",                          HSYS_TYPE_STRING,         _app_config.app.url, 		                                SIZE_OF_NTWK_BASE_URL      },
    { "cloud_secret",                       HSYS_TYPE_STRING,         _app_config.app.secret,                                   SIZE_OF_SECRET             },
    ADD_NOZZLE_CLOUD_CONFIG(0),
    ADD_NOZZLE_CLOUD_CONFIG(1),	
    { "display_type",                       HSYS_TYPE_UINT32,         &_app_config.app.display_type,                            sizeof(uint32_t)            },
	{ "printer_url",                        HSYS_TYPE_STRING,         _app_config.printer.url, 		                            SIZE_OF_NTWK_BASE_URL       },
	{ "p_cpy_cnt",                          HSYS_TYPE_UINT32,         &_app_config.printer.print_copy_count,                    sizeof(uint32_t)            },
	{ "en_udp_ser",                         HSYS_TYPE_BOOL,           &_app_config.logging.udp_log_enabled,                     sizeof(bool)                },		
	{ "en_nid_prnt",                        HSYS_TYPE_BOOL,           &_app_config.app.enable_nid_print,                        sizeof(bool)                },
	{ "en_nid_cloud",                       HSYS_TYPE_BOOL,           &_app_config.app.enable_nid_cloud,                        sizeof(bool)                },
	{ "dt_log_rate",                        HSYS_TYPE_UINT32,         &_app_config.app.dt_log_rate,                             sizeof(uint32_t)            },
	{ "udp_srvr_ip",                        HSYS_TYPE_STRING,         _app_config.logging.udp_server_ip, 	                    SIZE_OF_IPADDRESS           },
	{ "udp_srvr_port",                      HSYS_TYPE_UINT32,         &_app_config.logging.udp_server_port,                     sizeof(uint32_t)            },
	{ "prnt_delay",                         HSYS_TYPE_UINT32,         &_app_config.printer.print_delay_ms,                      sizeof(uint32_t)            },
	{ "cptr_delay",                         HSYS_TYPE_UINT32,         &_app_config.app.stabilize_delay_ms,                      sizeof(uint32_t)            },
	{ "hb_interval",                        HSYS_TYPE_UINT32,         &_app_config.app.hb_interval_s,                           sizeof(uint32_t)            },
    { "mqtt_host",                          HSYS_TYPE_STRING,         _app_config.mqtt.host, 	                                SIZE_OF_MQTT_HOST           },
    { "mqtt_port",                          HSYS_TYPE_UINT32,         &_app_config.mqtt.port, 	                                sizeof(uint32_t)            },
    { "device_group",                       HSYS_TYPE_STRING,         _app_config.group, 	                                    SIZE_OF_DEVICE_GROUP        },
};

void _app_config_load_default()
{

    strcpy(_app_config.wifi.ssid, DEFAULT_WIFI_SSID);
    strcpy(_app_config.wifi.password, DEFAULT_WIFI_PW);    
    _app_config.wifi.mode = DEFAULT_WIFI_MODE;

    for(int i=0; i<NO_NOZZELS; i++){
        strcpy(_app_config.app.nozzle[i].nozzel_id_for_print,       DEFAULT_NOZZEL_ID);
        strcpy(_app_config.app.nozzle[i].fuel_type_str_for_print,   DEFAULT_FUEL_TYPE_STR);
    }
    _app_config.app.display_type = DEFAULT_DISPLAY_TYPE;
    strcpy(_app_config.app.printer_url, DEFAULT_PRINTER_URL);
    
    _app_config.wifi.mode = DEFAULT_WIFI_MODE;
    _app_config.wifi.rssi_no_levels = DEFAULT_RSSI_NO_LEVELS;

    strcpy(_app_config.mqtt.host, DEFAULT_MQTT_HOST);
    _app_config.mqtt.port = DEFAULT_MQTT_PORT;
    strcpy(_app_config.group, DEFAULT_DEVICE_GROUP);
}

int32_t app_config_get_mqtt_init(hsys_mqtt_init_t * mqtt_init, uint32_t timeout_ms)
{
    int32_t ret = ERROR_APP_INVALID_ARGUMENTS;

    LOG_MSG_DEBUG("Getting MQTT Init from Config");

    if(mqtt_init == nullptr){
        LOG_MSG_ERROR("mqtt_init is null");
        return ret;
    }

    unsigned long ts = board_millis();
    ret = app_config_get_config("mqtt_host", &(mqtt_init->host), timeout_ms);
    if(ret != ERROR_OK){
        goto exit;
    }
    
    timeout_ms = timeout_ms - (board_millis() - ts);
    ret = app_config_get_config("mqtt_port", &(mqtt_init->port), timeout_ms);    
    if(ret != ERROR_OK){
        goto exit;
    }

    // timeout_ms = timeout_ms - (board_millis() - ts);
    // ret = app_config_get_config("device_group", &(mqtt_init->device_group), timeout_ms);    
    // if(ret != ERROR_OK){
    //     goto exit;
    // }

    // sprintf(mqtt_init->device_type, "%s", DEVICE_TYPE);
    // uint8_t mac_address[8];    
    // board_get_board_id(mqtt_init->device_uuid, mac_address, 8);

    exit:
    ret = ERROR_OK;
    // #define MQTT_HOST "144.24.156.245\0"
    // memcpy(mqtt_init->host, MQTT_HOST, strlen(MQTT_HOST));
    // mqtt_init->port = 1883;

    LOG_MSG_DEBUG("MQTT: Config Loaded Success");

    LOG_MSG_DEBUG("Host: %s", mqtt_init->host);
    LOG_MSG_DEBUG("Port: %d", mqtt_init->port);
    // LOG_MSG_DEBUG("Device Group: %s", mqtt_init->device_group);
    // LOG_MSG_DEBUG("Device Type: %s", mqtt_init->device_type);
    // LOG_MSG_DEBUG("Device UUID: %s", mqtt_init->device_uuid);

    return ret;
}

int32_t app_config_get_wifi_init(hsys_wifi_init_t * wifi_init, uint32_t timeout_ms)
{

    int32_t ret = ERROR_APP_INVALID_ARGUMENTS;

    if(wifi_init == nullptr){
        return ret;
    }

    unsigned long ts = board_millis();
    ret = app_config_get_config("ssid", &(wifi_init->ssid), timeout_ms);
    if(ret != ERROR_OK){
        goto exit;
    }    

    timeout_ms = timeout_ms - (board_millis() - ts);
    ret = app_config_get_config("password", &(wifi_init->password), timeout_ms);    
    if(ret != ERROR_OK){
        goto exit;
    }

    wifi_init->mode = DEFAULT_WIFI_MODE;
    wifi_init->rssi_no_levels = DEFAULT_RSSI_NO_LEVELS;
    
    ret = ERROR_OK;
    exit:
    return ret;
}

int32_t app_config_get_display_type(uint32_t * dt, uint32_t timeout_ms)
{

    int32_t ret = ERROR_APP_INVALID_ARGUMENTS;

    LOG_MSG_DEBUG("Getting Display Type from Config");

    if(dt == nullptr){
        return ret;
    }

    unsigned long ts = board_millis();
    ret = app_config_get_config("display_type", dt, timeout_ms);
    *dt = 6; //TODO Hardcoded to Sanki
    if(ret != ERROR_OK){
        goto exit;
    }

    LOG_MSG_DEBUG("Display Type: %d", *dt);
    
    ret = ERROR_OK;
    exit:
    return ret;
}

int32_t app_config_get_mac_str(char * mac, uint32_t timeout_ms)
{

    int32_t ret = ERROR_APP_INVALID_ARGUMENTS;

    if(mac == nullptr){
        return ret;
    }

    uint8_t mac_address[6] = {0};
    board_get_mac_address(mac_address, 6);

    sprintf(mac, "%02X:%02X:%02X:%02X:%02X:%02X", mac_address[0], mac_address[1], mac_address[2], mac_address[3], mac_address[4], mac_address[5]);
    ret = ERROR_OK;

    return ret;
}

int32_t app_config_get_uuid(char * uuid, uint32_t timeout_ms)
{

    int32_t ret = ERROR_OK;
    do{

    }while(false);
    return ret;
}

std::vector<hsys_taskrunner::fp_app_run_t> basic_processes = { app_default_btn_run, app_print_run, app_config_run };  
std::vector<hsys_taskrunner::fp_app_run_t> newtwork_processes = { app_internet_run, app_wifi_run, app_cloud_run, app_webserver_run, app_mqtt_run, timeman_run};  
std::vector<hsys_taskrunner::fp_app_run_t> fuel_processes = { app_fuel_run, app_esp07_run, app_retransmit_run};  
std::vector<hsys_taskrunner::fp_app_run_t> hw_processes = { app_hw_run };  

hsys_taskrunner base_tasks         ("Buttons"            ,   4*1024,  5,    10, basic_processes       , false  );
hsys_taskrunner network_tasks      ("Network"            ,  10*1024,  5,    10, newtwork_processes    , false  );
hsys_taskrunner hw_tasks           ("HW"                 ,  10*1024,  10,   10, hw_processes          , false  );
hsys_taskrunner fuel_tasks         ("fuel"               ,   4*1024,  10,   10, fuel_processes        , false  );


const app_config_init_t _app_config_init = 
{
    .fp_app_config_on_event = app_config_on_event,
    .config_table = _tbl_configs,
    .config_table_size = NO_CONFIGS,
    .app_init = {
        .event_table = &_event_tables[APP_ID_CONFIG],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &base_tasks
    }
};

int32_t app_cloud_on_cloud_register_rqst(void * arg)
{

    uint8_t mac_address[8];
    board_get_mac_address(mac_address, 8);

    char mac_address_str[SIZE_OF_MAC];
    sprintf(mac_address_str, "%02X%02X%02X%02X%02X%02X", 
        mac_address[0], mac_address[1], mac_address[2], mac_address[3], mac_address[4], mac_address[5]);
    LOG_MSG_DEBUG("%s", mac_address_str);

    // run every one minute if failed to get the configurations
    int32_t ret = ERROR_OK;
    ret = cube_sphere_register(mac_address_str, root_ca);
    if(ret == ERROR_OK){
        nozzel_config_t nozzle_config[NO_NOZZELS] = {0};
        cube_sphere_get_nozzle_config(nozzle_config);
    }
    
    return ret;
}

int32_t app_cloud_on_cloud_hb_rqst(void * arg)
{
    
    heart_beat_info_t hb = {0};

    hb.rssi = device_rssi_level;
    hb.uptime_sec = board_millis() / 1000; // convert to seconds
    hb.nozzle_event_count_success = _app_fuel_event_count;
    hb.nozzle_event_count_failure = _app_fuel_event_count;

    // TODO fill info
    int32_t ret = cube_sphere_send_hb(hb);
    return ERROR_OK;
}

int32_t app_cloud_on_cloud_event_reconnect_rqst(void * arg)
{
    LOG_MSG_DEBUG("Sending reconnect event to cloud");

    int32_t ret = ERROR_OK;

    reconnect_info_t reconnect = {0};

    reconnect.uptime_sec = board_millis() / 1000; // convert to seconds
    reconnect.rssi = device_rssi_level;
    memcpy(reconnect.ip_address, device_ip_address, SIZE_OF_IP_ADDRESS);
    memcpy(reconnect.ssid, _app_config.wifi.ssid, SIZE_OF_WIFI_SSID);
    memcpy(reconnect.password, _app_config.wifi.password, SIZE_OF_WIFI_PASSWORD);

    ret = cube_sphere_send_reconnect(reconnect);
    return ret;
}

int32_t app_cloud_on_cloud_event_status_updated(void * arg)
{
    LOG_MSG_DEBUG("Sending status updated event to cloud");

    int32_t ret = ERROR_OK;
    // TODO fill info
    startup_info_t startup = {0};

    startup.uptime_sec = board_millis() / 1000; // convert to seconds
    startup.rssi = device_rssi_level;
    memcpy(startup.ip_address, device_ip_address, SIZE_OF_IP_ADDRESS);
    memcpy(startup.ssid, _app_config.wifi.ssid, SIZE_OF_WIFI_SSID);
    memcpy(startup.password, _app_config.wifi.password, SIZE_OF_WIFI_PASSWORD);

    uint8_t mac_address[8];
    board_get_mac_address(mac_address, 8);
    sprintf(startup.mac_address_str, "%02X:%02X:%02X:%02X:%02X:%02X", 
        mac_address[0], mac_address[1], mac_address[2], mac_address[3], mac_address[4], mac_address[5]);
    startup.nozzle_event_count_success = _app_fuel_event_count;
    startup.nozzle_event_count_failure = _app_fuel_event_count;
    sprintf(startup.sd_card_size_str, "%lldMB", _sd_card_size);
    sprintf(startup.sd_card_status, "%s", _is_sd_card_ready ? "Ready" : "Not Ready");    
    sprintf(startup.fw_version, "%s", FW_VERSION);
    sprintf(startup.hw_version, "%s", HW_VERSION);
    sprintf(startup.board_version, "%s", BOARD_VERSION);
    sprintf(startup.device_type, "%s", DEVICE_TYPE);
    sprintf(startup.esp07_fw_version, "%s", _esp07_fw_version);

    ret = cube_sphere_send_status_updated(startup);
    return ret;
}

int32_t app_cloud_on_cloud_event_startup_rqst(void * arg)
{
    LOG_MSG_DEBUG("Sending startup event to cloud");

    int32_t ret = ERROR_OK;
    // TODO fill info
    startup_info_t startup = {0};

    startup.uptime_sec = board_millis() / 1000; // convert to seconds
    startup.rssi = device_rssi_level;
    memcpy(startup.ip_address, device_ip_address, SIZE_OF_IP_ADDRESS);
    memcpy(startup.ssid, _app_config.wifi.ssid, SIZE_OF_WIFI_SSID);
    memcpy(startup.password, _app_config.wifi.password, SIZE_OF_WIFI_PASSWORD);

    uint8_t mac_address[8];
    board_get_mac_address(mac_address, 8);
    sprintf(startup.mac_address_str, "%02X:%02X:%02X:%02X:%02X:%02X", 
        mac_address[0], mac_address[1], mac_address[2], mac_address[3], mac_address[4], mac_address[5]);
    startup.nozzle_event_count_success = _app_fuel_event_count;
    startup.nozzle_event_count_failure = _app_fuel_event_count;
    sprintf(startup.sd_card_size_str, "%lldMB", _sd_card_size);
    sprintf(startup.sd_card_status, "%s", _is_sd_card_ready ? "Ready" : "Not Ready");    
    sprintf(startup.fw_version, "%s", FW_VERSION);
    sprintf(startup.hw_version, "%s", HW_VERSION);
    sprintf(startup.board_version, "%s", BOARD_VERSION);
    sprintf(startup.device_type, "%s", DEVICE_TYPE);
    sprintf(startup.esp07_fw_version, "%s", _esp07_fw_version);

    ret = cube_sphere_send_startup(startup);
    return ret;
}

int32_t app_cloud_on_cloud_event_pumped_rqst(void * arg)
{
    int32_t ret = ERROR_OK;

    if(arg == nullptr){
        return ERROR_APP_INVALID_ARGUMENTS;
    }

    nozzle_event_t * ne = (nozzle_event_t *)arg;

    // TODO fill info
    pumped_event_info_t event = {0};
    event.n_idx = ne->n_idx;
    event.time_stamp = ne->time_stamp;
    event.unit_pricex100 = ne->unit_pricex100;
    event.total_pricex100 = ne->total_pricex100;
    event.volume_lx1000 = ne->volume_lx1000;

    ret = cube_sphere_send_pumped(event);
    return ret;
}

int32_t app_cloud_on_cloud_event_printed_rqst(void * arg)
{

    int32_t ret = ERROR_OK;

    if(arg == nullptr){
        return ERROR_APP_INVALID_ARGUMENTS;
    }

    nozzle_event_t * ne = (nozzle_event_t *)arg;

    // TODO fill info
    pumped_event_info_t event = {0};
    event.n_idx = ne->n_idx;
    event.time_stamp = ne->time_stamp;
    event.unit_pricex100 = ne->unit_pricex100;
    event.total_pricex100 = ne->total_pricex100;
    event.volume_lx1000 = ne->volume_lx1000;

    ret = cube_sphere_send_printed(event);
    return ret;
}

const cloud_driver_t cube_spear_cloud = 
{
    .fp_on_cloud_register_rqst = app_cloud_on_cloud_register_rqst,

    .fp_on_cloud_event_startup_rqst = app_cloud_on_cloud_event_startup_rqst,
    .fp_on_cloud_event_status_updated = app_cloud_on_cloud_event_status_updated,
    .fp_on_cloud_event_hb_rqst = app_cloud_on_cloud_hb_rqst,
    .fp_on_cloud_event_reconnect_rqst = app_cloud_on_cloud_event_reconnect_rqst,
    
    .fp_on_cloud_event_pumped_rqst = app_cloud_on_cloud_event_pumped_rqst,
    .fp_on_cloud_event_printed_rqst = app_cloud_on_cloud_event_printed_rqst,
};

const app_cloud_init_t _app_cloud_init = 
{
    .fp_app_cloud_on_event = app_cloud_on_event,
    .drv = &cube_spear_cloud,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_CLOUD],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &network_tasks
    }
};

const app_wifi_init_t _app_wifi_init = 
{
    .fp_app_wifi_on_event = app_wifi_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_WIFI],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &network_tasks
    }
};

#include "Update.h"
static uint32_t _esp32bin_size = 0;
static bool is_ota_in_progress = false;
static uint32_t ota_start_ts = 0;
static bool is_ota_started_with_aws = false;
static bool is_ota_started_with_mqtt = false;
#define OTA_TIMEOUT         (30000)
int32_t aws_on_esp32bin_file_received(const char * filename, size_t index, uint8_t *data, size_t len, bool final)
{    
	if (index == 0) 
    {
        LOG_MSG_DEBUG("File Receiving Started, file: %s", filename);		
        _esp32bin_size = 0;

        if((is_ota_in_progress) && ((millis() - ota_start_ts) < OTA_TIMEOUT))
        {
            LOG_MSG_ERROR("OTA already in progress");
            return ERROR_FAILED;
        }

		if (!Update.begin(UPDATE_SIZE_UNKNOWN)) 
        {
			LOG_MSG_ERROR("Update begin failed");
		}
        
        ota_start_ts = millis();
        is_ota_in_progress = true;
        is_ota_started_with_aws = true;
    }

    if(is_ota_started_with_aws)
    {
        LOG_MSG_DEBUG("File Receiving: %s, index: %d, len: %d", filename, index, len);
        if (Update.write(data, len) != len) 
        {
            LOG_MSG_ERROR("Update write failed");
        }
        else
        {
            LOG_MSG_DEBUG(".");
        }

        _esp32bin_size += len;

        if (final) 
        {
            if (Update.end(true)) 
            {
                LOG_MSG_DEBUG("Update Success: %s, %d bytes written", filename, _esp32bin_size);
            } 
            else 
            {
                LOG_MSG_DEBUG("Update Error %s", Update.errorString());
            }

            is_ota_started_with_aws = false;
            is_ota_in_progress = false;
        }
    }

    return ERROR_OK;
}

const char* aws_on_get_ota_status_string()
{
    static char status[64] = {0};
    if (Update.isRunning()) 
    {
        snprintf(status,  64, "IN PROGRESS %d", Update.progress());
    } 
    else 
    {
        if (Update.hasError()) 
        {
            LOG_MSG_ERROR("OTA Update Error");
            snprintf(status,  64,"OTA ERROR %d", _esp32bin_size);
        } 
        else
        {
            snprintf(status, 64, "OTA SUCCESS %d", _esp32bin_size);
        }        
    }
    return status;
}

#include "SPIFFS.h"
#include "crc32.h"

typedef struct {
    uint32_t crc32;
    uint32_t file_size;
    uint8_t file_path[128];
    enum esp07_ota_file_download_state_t{
        ESP07_OTA_FILE_DOWNLOAD_IDLE = 0,
        ESP07_OTA_FILE_DOWNLOAD_INPROGRESS,
        ESP07_OTA_FILE_DOWNLOAD_FINISHED
    }  state;
} esp07_ota_file_download_meta_t;

static esp07_ota_file_download_meta_t esp07_ota_file_download_meta = {0};

int32_t aws_on_esp07bin_file_received(const char * filename, size_t index, uint8_t *data, size_t len, bool final) 
{    
    File tempFile;

	if (!index) 
    {
		LOG_MSG_DEBUG("Upload Start: %s", filename);        
        sprintf((char *)esp07_ota_file_download_meta.file_path, "/esp07/%s", filename);

		tempFile = SPIFFS.open((const char *)esp07_ota_file_download_meta.file_path, "w");
        if(!tempFile)
        {
            LOG_MSG_ERROR("Failed to open file for writing: %s", esp07_ota_file_download_meta.file_path);
            return ERROR_FAILED;
        }
        tempFile.close();
		esp07_ota_file_download_meta.crc32 = 0;
        esp07_ota_file_download_meta.state = esp07_ota_file_download_meta.ESP07_OTA_FILE_DOWNLOAD_IDLE;
	}

	if (len) 
    {		
        tempFile = SPIFFS.open((const char *)esp07_ota_file_download_meta.file_path, "a");
        if(!tempFile)
        {
            LOG_MSG_ERROR("Failed to open file for writing: %s", esp07_ota_file_download_meta.file_path);
            return ERROR_FAILED;
        }
        tempFile.write(data, len);
        esp07_ota_file_download_meta.crc32 = crc32_update(esp07_ota_file_download_meta.crc32, data, len);
        esp07_ota_file_download_meta.state = esp07_ota_file_download_meta.ESP07_OTA_FILE_DOWNLOAD_INPROGRESS;
	}

	if (final) 
    {
        LOG_MSG_DEBUG("File %s received successfully, size: %d bytes", filename, tempFile.size());
        esp07_ota_file_download_meta.state = esp07_ota_file_download_meta.ESP07_OTA_FILE_DOWNLOAD_FINISHED;
	}
    
    return ERROR_OK;
}

const char* aws_on_get_esp07ota_status_string()
{
    char status[64] = {0};
    switch(esp07_ota_file_download_meta.state)
    {
        case esp07_ota_file_download_meta.ESP07_OTA_FILE_DOWNLOAD_IDLE:
            snprintf(status,  64, "IDLE ");
            break;
        case esp07_ota_file_download_meta.ESP07_OTA_FILE_DOWNLOAD_INPROGRESS:
            snprintf(status,  64, "INPRO %d", esp07_ota_file_download_meta.file_size);
            break;
        case esp07_ota_file_download_meta.ESP07_OTA_FILE_DOWNLOAD_FINISHED:
            snprintf(status,  64, "CMPLT %08X", esp07_ota_file_download_meta.crc32);
            break;
    }

    return status;
}

web_server_cb_t aws_cb_table = 
{
    .fp_on_esp32bin_file_received = aws_on_esp32bin_file_received,
    .fp_on_esp32bin_file_get_status_string = aws_on_get_ota_status_string,
    .fp_on_esp07bin_file_received = aws_on_esp07bin_file_received,
    .fp_on_esp07bin_file_get_status_string = aws_on_get_esp07ota_status_string,
};

const app_webserver_init_t _app_webserver_init = 
{
    .fp_app_webserver_on_event = app_webserver_on_event,
    .cb_table = &aws_cb_table,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_WEBSERVER],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &network_tasks
    }
};

const app_internet_init_t _app_internet_init = 
{
    .fp_app_internet_on_event = _on_internet_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_INTERNET],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &network_tasks
    }
};

const app_esp07_init_t _app_esp07_init = 
{
    .fp_app_esp07_on_event = app_esp07_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_ESP07],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &fuel_tasks
    }
};

const app_fuel_init_t _app_fuel_init = 
{
    .fp_app_fuel_on_event = app_fuel_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_FUEL],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &fuel_tasks
    }
};

const app_print_btn_init_t _app_print_btn_init = 
{
    .fp_app_print_btn_on_event = app_print_btn_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_BTN_PRINT],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &base_tasks
    }
};

const app_default_btn_init_t _app_default_btn_init = 
{
    .fp_app_default_btn_on_event = app_default_btn_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_BTN_DEFAULT],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &base_tasks
    }
};

const app_retransmit_init_t _app_retransmit_init = 
{
    .fp_app_retransmission_on_event = app_retransmission_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_RETXMIT],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &fuel_tasks
    }
};

const app_hw_init_t _app_hw_init = 
{
    .fp_app_hw_on_event = app_hw_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_HW],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &hw_tasks
    }
};

int32_t app_mqtt_set_config_cb(const char * config, const void * value, uint16_t bytes, hsys_type_t type, uint32_t timeout_ms){
    
    int32_t ret = ERROR_APP_BUSY;
    ret = app_config_set(config, value, bytes, type, timeout_ms);
    return ERROR_OK;
}

int32_t app_mqtt_get_config_cb(const char * config, void * value, uint16_t * pBytes, hsys_type_t * pType, uint32_t timeout_ms){

    int32_t ret = ERROR_APP_BUSY;
    ret = app_config_get(config, value, pBytes, pType, timeout_ms);
    return ERROR_OK;
}

/*============================================.============================================ */
/*                                   Timing Configurations                                  */
/*============================================.============================================ */

// typedef struct {
//     const char * local_backup_filepath;

//     const hsys_spiffs_t * spiffs;
//     const hsys_rtc_t * rtc;
//     const hsys_ntp_t * ntp;
// }timeman_configs_t;

#include "hsys_ntp.h"
#include "hsys_rtc.h"


// typedef struct {

//     bool (*open)(const char * filepath, void ** hndler, uint32_t timeout_ms);
//     bool (*read)(void * handler, const char content[], size_t * content_size, uint32_t timeout_ms);
//     bool (*write)(void * handler, const char content[], size_t * content_size, uint32_t timeout_ms);
//     bool (*close)(void * handler, uint32_t timeout_ms);

// }hsys_spiffs_t;

const hsys_spiffs_t spiffs = 
{
    .fp_write = hsys_spiffs_write,
    .fp_read = hsys_spiffs_read
};

const timeman_configs_t _timeman_configs = 
{
    .local_backup_filepath = "/timeman_backup.json",
    .spiffs = &spiffs,
    .rtc = &ds1307_rtc,
    .ntp = &ntp_default,
};

const timeman_init_t _app_timeman_init = 
{
    .p_configs = &_timeman_configs,
    .fp_app_timeman_on_event = app_time_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_TIMING],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &network_tasks
    }
};


/*============================================.============================================ */
/*                                     MQTT Configurations                                  */   
/*============================================.============================================ */
int32_t on_mqtt_rqst_reboot(const char * payload, uint16_t payload_len, char *response_payload)
{
    LOG_MSG_DEBUG("Command: %s", payload);
    return ERROR_OK;
}

int32_t on_mqtt_rqst_get(const char * payload, uint16_t payload_len, char *response_payload)
{
    LOG_MSG_DEBUG("Command: %s", payload);
    return ERROR_OK;
}

int32_t on_mqtt_rqst_set(const char * payload, uint16_t payload_len, char *response_payload)
{
    LOG_MSG_DEBUG("Command: %s", payload);
    return ERROR_OK;
}

int32_t on_mqtt_rqst_command(const char * payload, uint16_t payload_len, char *response_payload)
{
    LOG_MSG_DEBUG("Command: %s", payload);
    return ERROR_OK;
}

#include <Update.h>
typedef enum {
    OTA_STATE_IDLE,
    OTA_STATE_STARTED,
    OTA_STATE_END
}ota_state_t;

ota_state_t ota_state = OTA_STATE_IDLE;

int32_t on_mqtt_rqst_otastart(const char * payload, uint16_t payload_len, char *response_payload)
{
    LOG_MSG_DEBUG("Command: %s", payload);

    if(ota_state == OTA_STATE_IDLE){
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) { // start with max available size
            LOG_MSG_ERROR("Update begin failed %d", Update.getError());
		}
        else{
            ota_state = OTA_STATE_STARTED;
            LOG_MSG_DEBUG("OTA Start");
        }
    }

    sprintf(response_payload, "OTA Start");
    return ERROR_OK;
}

#include "base64.hpp"

#define OTA_BUFFER_SIZE 1024
static uint8_t otabuffer[OTA_BUFFER_SIZE] = {0};

int32_t on_mqtt_rqst_otadata(const char * payload, uint16_t payload_len, char *response_payload)
{
    LOG_MSG_DEBUG("Command: ");    

    if(ota_state != OTA_STATE_STARTED)
    {
        LOG_MSG_ERROR("OTA not started");
        return ERROR_APP_BUSY;
    }

    // Step 1: Calculate required output buffer size
    size_t requiredSize = Base64Decoder::calculateDecodedSize(payload_len);
    // Step 2: Allocate buffer and decode
    if(OTA_BUFFER_SIZE < requiredSize)
    {
        LOG_MSG_ERROR("Buffer size is not enough");
        return ERROR_APP_BUSY;
    }

    size_t ota_buffer_size = 0;

    if (Base64Decoder::decode(payload, payload_len, otabuffer, ota_buffer_size)) 
    {
        if (Update.write((uint8_t *)otabuffer, ota_buffer_size) != ota_buffer_size) 
        {
            LOG_MSG_ERROR("Update Write failed %d", Update.getError());
        }
        else
        {
            LOG_MSG_DEBUG("Update Write Success %d", payload_len);
        }
    }
    else {
        printf("Decoding failed.\n");
        return ERROR_APP_BUSY;
    }

    return ERROR_OK;
}

int32_t on_mqtt_rqst_otaend(const char * payload, uint16_t payload_len, char *response_payload)
{    
    LOG_MSG_DEBUG("Command: %s", payload);

    if(ota_state != OTA_STATE_STARTED)
    {
        LOG_MSG_ERROR("OTA not started");
        return ERROR_APP_BUSY;
    }
    
    if (Update.end(true)) 
    { // true to set the size to the current progress
        LOG_MSG_DEBUG("OTA End Success");
        ota_state = OTA_STATE_END;
    } 
    else 
    {
        LOG_MSG_ERROR("Update End failed %d", Update.getError());
        ota_state = OTA_STATE_IDLE;
	}

    return ERROR_OK;
}

#define APP_MQTT_NO_REQUEST_MSG_TYPES 6 
const static app_mqtt_request_t app_mqtt_request_table[APP_MQTT_NO_REQUEST_MSG_TYPES] = 
{
    {"set", on_mqtt_rqst_set, 0},
    {"get", on_mqtt_rqst_get, 0},
    {"otastart", on_mqtt_rqst_otastart, 0},
    {"otadata", on_mqtt_rqst_otadata, 0},
    {"otacomp", on_mqtt_rqst_otaend, 0}
};

int32_t app_mqtt_on_msg_request(const uint8_t * payload, uint16_t payload_len)
{
    if (!payload || payload_len == 0) {
        return ERROR_FAILED;
    }

    uint8_t response_payload[128] = {0};
    int32_t ret = app_mqtt_on_request((const char *)payload, response_payload, 128);
    if(ret == ERROR_OK)
    {
        app_mqtt_publish("Response", 0, (const char *)response_payload);
    }

    return ERROR_FAILED;
}

#include "hsys_frame_v1.h"

static uint32_t _ota_offset_expecting = 0;
int32_t app_mqtt_on_command(const uint8_t * payload, uint16_t payload_len)
{
    if (!payload || payload_len == 0) 
    {
        return ERROR_FAILED;
    }

    size_t requiredSize = Base64Decoder::calculateDecodedSize(payload_len);
    if(OTA_BUFFER_SIZE < requiredSize)
    {
        LOG_MSG_ERROR("Buffer size is not enough");
        return ERROR_APP_BUSY;
    }

    size_t ota_buffer_size = 0;

    bool is_decoded = Base64Decoder::decode((const char *)payload, payload_len, otabuffer, ota_buffer_size);
    if(!is_decoded) 
    {
        LOG_MSG_ERROR("Failed to decode base64");
        return ERROR_FAILED;
    }
    
    static HsysCmdRespFrame_t frame;
    if (!hsys_frame_init(&frame)) 
    {
        LOG_MSG_ERROR("Failed to initialize frame");
        return ERROR_FAILED;
    }

    LOG_MSG_DEBUG("RX Size = %ld", ota_buffer_size);
    if (hsys_frame_deserialize(&frame, otabuffer, ota_buffer_size)) 
    {
        // LOG_MSG_DEBUG("Message processed successfully");
        // hsys_print_frame(&frame);
    } 
    else 
    {
        LOG_MSG_ERROR("Failed to parse incoming message");
    }

    switch(frame.commandId)
    {
        // static uint32_t _esp32bin_size = 0;
        // static bool is_ota_in_progress = false;
        // static uint32_t ota_start_ts = 0;
        // static bool is_ota_started_with_aws = false;
        // static bool is_ota_starated_with_mqtt = false;
        case CMD_OTA_START:
        {
            LOG_MSG_DEBUG("OTA Start Command Received");
            HsysOtaId_t otaId;
            uint32_t otaSize;

            if(is_ota_in_progress && (millis() - ota_start_ts < OTA_TIMEOUT))
            {
                LOG_MSG_DEBUG("OTA in progress");
                frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_BUSY);                
            }

            if(hsys_parse_ota_start_command_data(frame.data, frame.dataSize, &otaId, &otaSize))
            {
                LOG_MSG_DEBUG("OTA ID: %d, OTA Size: %d", otaId, otaSize);
                frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_OK);
                
                if(Update.begin(UPDATE_SIZE_UNKNOWN))
                {                    
                    _esp32bin_size = otaSize;
                    _ota_offset_expecting = 0;
                    is_ota_in_progress = true;
                    ota_start_ts = millis();
                    is_ota_started_with_mqtt = true;

                    LOG_MSG_DEBUG("OTA Update Started, update size %ld", Update.size());
                }
                else
                {
                    Update.abort();
                    LOG_MSG_ERROR("Update begin failed : %s", Update.errorString());
                    frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_INVALID_DATA);
                }
            }
            else
            {
                LOG_MSG_ERROR("Failed to parse OTA Start command data");
                frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_INVALID_DATA);
            }
        }
        break;

        case CMD_OTA_DATA:
        {
            if(!is_ota_in_progress || !is_ota_started_with_mqtt)
            {
                LOG_MSG_DEBUG("OTA not in progress or not started with MQTT");
                frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_INVALID_DATA);
                break;
            }

            // LOG_MSG_DEBUG("OTA Data Command Received");
            
            // bool hsys_parse_ota_data_command_data(const uint8_t* data, uint32_t size, 
                                    //  uint32_t* otaOffset, uint8_t* otaDataBuffer, uint16_t* dataSize) 
            uint16_t ota_chunk_size = 0;
            uint32_t ota_offset = 0;
            uint8_t ota_buffer[frame.dataSize] = {0};
            if(hsys_parse_ota_data_command_data(frame.data, frame.dataSize, &ota_offset, ota_buffer, &ota_chunk_size))
            {                
                if(_ota_offset_expecting != ota_offset)
                {
                    LOG_MSG_ERROR("OTA Offset Mismatch, Expected: %d, Received: %d", _ota_offset_expecting, ota_offset);
                    frame.dataSize = hsys_create_ota_data_response_data(frame.data, _ota_offset_expecting, CMD_STATUS_INVALID_DATA);
                    break;
                }

                if(Update.write(ota_buffer, ota_chunk_size) != ota_chunk_size) 
                {
                    LOG_MSG_ERROR("Update Write failed %s", Update.errorString());
                    frame.dataSize = hsys_create_ota_data_response_data(frame.data, _ota_offset_expecting, CMD_STATUS_OTA_ERROR);
                    break;
                }

                _ota_offset_expecting = ota_offset + ota_chunk_size;

                LOG_MSG_DEBUG("OTA Next Offset %ld OTA Offset: %ld, OTA Chunk Size: %ld", _ota_offset_expecting, ota_offset, ota_chunk_size);
                frame.dataSize = hsys_create_ota_data_response_data(frame.data, _ota_offset_expecting, CMD_STATUS_OK);
            }
            else
            {
                LOG_MSG_ERROR("Failed to parse OTA Data command data");
                frame.dataSize = hsys_create_ota_data_response_data(frame.data, _ota_offset_expecting, CMD_STATUS_INVALID_DATA);
            }
        }
        break;

        case CMD_OTA_COMPLETE:
        {
            LOG_MSG_DEBUG("OTA End Command Received");
            LOG_MSG_DEBUG("OTA Size Expected: %ld, OTA Size Received: %ld", _esp32bin_size, Update.size());

            if (Update.end(true)) 
            { // true to set the size to the current progress
                LOG_MSG_DEBUG("OTA End Success");
                ota_state = OTA_STATE_END;

                is_ota_in_progress = false;
                is_ota_started_with_mqtt = false;
            } 
            else 
            {
                LOG_MSG_ERROR("Update End failed %s", Update.errorString());
                ota_state = OTA_STATE_IDLE;
            }
            frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_OK);
            // Handle OTA end command
        }
        break;

        case CMD_OTA_GET_STATUS:
            LOG_MSG_DEBUG("OTA Get Status Command Received");
            frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_OK);
            // Handle OTA get status command
        break;
        case CMD_GET_FW_VERSION:
            LOG_MSG_DEBUG("Get Firmware Version Command Received");
            frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_OK);
            // Handle Get Firmware Version command
        break;
        case CMD_GET_FW_VERSION_SUB_1:
            LOG_MSG_DEBUG("Get Firmware Version Sub 1 Command Received");
            frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_OK);
            // Handle Get Firmware Version Sub 1 command
        break;
        default:            
            frame.dataSize = hsys_create_basic_response_data(frame.data, CMD_STATUS_OK);
            return ERROR_FAILED;
        break;
    }    

    uint32_t resp_frame_size = 0;
    bool is_ready = hsys_frame_serialize(&frame, otabuffer, ota_buffer_size, &resp_frame_size);
    if(!is_ready)
    {
        LOG_MSG_ERROR("Failed to serialize response frame");
        return ERROR_FAILED;
    }

    // LOG_DEBUG_BUFFER("TX: Payload: ", frame.data, frame.dataSize);
    // LOG_MSG_DEBUG("Response Size: %d", resp_frame_size);
    // LOG_DEBUG_BUFFER("TX: ", otabuffer, resp_frame_size);

    size_t encoded_size = Base64Encoder::calculateEncodedSize(resp_frame_size);
    uint8_t base64_encoded[encoded_size+1] = {0};

    // LOG_MSG_DEBUG("Encoded Size: %d", encoded_size);

    Base64Encoder::encode(otabuffer, resp_frame_size, (char *)base64_encoded, encoded_size);
    // LOG_MSG_DEBUG("TX Encoded : %s", (char *)base64_encoded);

    char uuid[SIZE_OF_UUID] = {0};  
    char topic[SIZE_OF_BASE_TOPIC + SIZE_OF_MQTT_NOTIF_TOPIC] = {0};
    uint8_t mac_address[8]; 

    board_get_board_id(uuid, mac_address, 8);
    char response_pipe_id_str[10] = {0};
    hsys_frame_get_response_pipe_id(&frame, response_pipe_id_str);
    sprintf(topic, "%s/v1/dev/response/%s/%s", "hsys",  uuid, response_pipe_id_str);
    app_mqtt_publish(topic, 0, (const char *)base64_encoded);

    return ERROR_FAILED;
}

#define APP_MQTT_NO_SUB_TOPICS              (2)
const char * get_app_mqtt_sub_topic(uint8_t idx, char * topic, fp_on_mqtt_msg_t * callback)
{
    if (idx < APP_MQTT_NO_SUB_TOPICS)
    {
        uint8_t mac_address[8];  
        char uuid[SIZE_OF_UUID] = {0};  
        board_get_board_id(uuid, mac_address, 8);

        switch(idx)
        {
            case 0:
                sprintf(topic, "%s/v1/dev/command/%s", "hsys",  uuid);
                *callback = app_mqtt_on_command;
                LOG_MSG_DEBUG("Subscribing to %s", topic);  
                return topic; 
            break;             
            case 1:
                sprintf(topic, "%s/v1/dev/request/%s", "hsys",  uuid);
                *callback = app_mqtt_on_msg_request;
                LOG_MSG_DEBUG("Subscribing to %s", topic);
                return topic;
            break;
            default:
                return NULL;
            break;
        }   
    }

    return NULL;
}

const app_mqtt_init_t _app_mqtt_init = 
{
    .fp_app_mqtt_on_event = app_mqtt_on_event, 
    .fp_get_mqtt_sub_topic = get_app_mqtt_sub_topic,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_MQTT],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &network_tasks
    },
};

const app_ota_init_t _app_ota_init = 
{
    .fp_app_ota_on_event = app_ota_on_event,
    .app_init = 
    {
        .event_table = &_event_tables[APP_ID_OTA],
        .fp_wake = hsys_taskrunner::wake_trampoline,
        .wake_context = &network_tasks
    }
};

void app_init()
{
    logger.log("Starting, FERP Com Unit, Ver %d.%d.%d.%d", 1,0,0,0);
    
    LOG_MSG_DEBUG("%ld", _app_wifi_init.app_init.event_table);
    LOG_MSG_DEBUG("%ld", &_event_tables[APP_ID_WIFI]);

    _app_config_load_default();
 
    uint8_t idx = 0;
    
    hsys_taskrunner::init();

    app_config_init(&_app_config_init); 
    app_wifi_init(&_app_wifi_init);
    app_cloud_init(&_app_cloud_init);
    app_webserver_init(&_app_webserver_init);
    app_fuel_init(&_app_fuel_init);
    app_esp07_init(&_app_esp07_init);
    app_print_btn_init(&_app_print_btn_init);
    app_default_btn_init(&_app_default_btn_init);
    app_hw_init(&_app_hw_init);
    app_timeman_init(&_app_timeman_init);

    // app_ota_init(&_app_ota_init);

    // app_ota_init(app_ota_on_event, &_event_tables[idx], 5);
    // idx++;

    // app_logging_init(app_logging_on_event, &_event_tables[idx], 5);
    // idx++;

    // app_led_init(app_led_on_event, &_event_tables[idx], 5);
    // idx++;

    // app_printer_init(app_printer_on_event, &_event_tables[APP_ID_BTN_PRINT], 5);
    // idx++;

    app_retransmit_init(&_app_retransmit_init);
    // idx++;

    // app_timing_init(app_timing_on_event, &_event_tables[idx], 5);
    // idx++;

    // app_screen_init(app_screen_on_event, &_event_tables[idx], 5);
    // idx++;
    
    app_internet_init(&_app_internet_init);
    app_mqtt_init(&_app_mqtt_init);

    app_buzzer_init(app_buzzer_on_event, &_event_tables[APP_ID_BUZZER], 5);

    app_sd_init(app_sd_on_event, &_event_tables[APP_ID_SD], 5);
    app_spiffs_init(app_spiffs_on_event, &_event_tables[APP_ID_SPIFFS], 5);

    _no_event_tables = APP_ID_MAX;
}

void app_run()
{
    LOG_MSG_DEBUG("Heap : %ld, Max : %ld", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
    hsys_task_delay(20000);
}