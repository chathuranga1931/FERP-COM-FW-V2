
#ifndef __APP_H__
#define __APP_H__

#include <Arduino.h>

#include "user_config.h"
#include "hsys_wifi.h"
#include "hsys_mqtt.h"
#include "hsys_config.h"

#include "app_mqtt/app_mqtt.h"
#include "drivers/hsys_rtc.h"
#include "peripheral/hsys_ntp.h"

#define DEVICE_TYPE ("ferp-com")

#define ERROR_APP_NOT_INITIALIZED  (1)
#define ERROR_APP_NULL             (2)
#define ERROR_APP_BUSY             (3)
#define ERROR_APP_SPIFF_NO_FILE         (4)
#define ERROR_APP_CLOUD_INVALID_MAC_ADDRESS  (4)
#define ERROR_APP_CLOUD_NO_NONCE   (5)
#define ERROR_APP_CLOUD_GET_AGENT_CONFIG_FAILED (6)
#define ERROR_APP_CLOUD_GET_NOZZLE_CONFIG_FAILED (7)
#define ERROR_APP_INVALID_JSON  (8)
#define ERROR_APP_INVALID_ARGUMENTS (11)


#define DEFAULT_CLOUD_URL 		("https://http-ingress-alw5epn3aq-el.a.run.app/api/v1/device/data")
#define DEFAULT_WIFI_SSID 		("FERP-SSID")
#define DEFAULT_WIFI_PW 		("FERP-PASSWORD")
#define DEFAULT_NOZZEL_ID 		("P01")
#define DEFAULT_FUEL_TYPE 		("1")
#define DEFAULT_FUEL_TYPE_STR	("Petrol 92")
#define DEFAULT_PRINTER_URL		("http://192.168.1.5/print")
#define DEFAULT_DISPLAY_TYPE 	0 //(DIS_NONE)
#define DEFAULT_WIFI_MODE       WIFI_MODE_STATION
#define DEFAULT_RSSI_NO_LEVELS  (5)

#define DEFAULT_PRINT_COPY_COUNT 					(1)
#define DEFAULT_PRINTER_PRINT_DELAY_MS 				(4000)

#define APP_MQTT_SUBTOPIC_MAX_SIZE          (128)

// typedef struct{
//     uint32_t mode;
//     char ssid[SIZE_OF_WIFI_SSID];
//     char password[SIZE_OF_WIFI_PASSWORD];
//     uint8_t rssi_no_levels;
// }app_wifi_init_t;

typedef struct{
    char nozzel_id_for_print[SIZE_OF_NOZZELID];
    char fuel_type_str_for_print[SIZE_OF_FUEL_TYPE_STR]; 
}app_nozzle_init_t;


typedef struct {    
	char uuid[SIZE_OF_UUID]; // = "3df3176c-9d64-4b48-8651-5ef503ebaabb";
	char nozzle_id[SIZE_OF_NOZZELID];
	char fuel_type[SIZE_OF_FUEL_TYPE];
	char fuel_type_str[SIZE_OF_FUEL_TYPE_STR];
}app_fix_nozzle_config_t;

typedef struct{    
    char device_group[SIZE_OF_DEVICE_GROUP];
    bool enable_hb = true;
	uint32_t hb_interval_s = 60; 
    uint32_t hb_interval_secs;
    uint32_t display_type;
    uint32_t dt_log_rate = 0;
    uint32_t stabilize_delay_ms = 1000;
    char printer_url[SIZE_OF_NTWK_BASE_URL];  
    app_nozzle_init_t nozzle[NO_NOZZELS];     
    bool enable_nid_print = false; 
    bool enable_nid_cloud = false;
    char url[SIZE_OF_NTWK_BASE_URL]; // = "https://http-ingress-alw5epn3aq-el.a.run.app/api/v1/device/data";
	char secret[SIZE_OF_SECRET];
	char agent_uuid[SIZE_OF_UUID];
	char basic_authentication_base64[SIZE_OF_SECRET];
    app_fix_nozzle_config_t fix_nzzle[NO_NOZZELS];  
}app_settings_init_t;

// typedef struct{
//     uint32_t port;
//     uint32_t host_mode; //URL or IP
//     char host[SIZE_OF_MQTT_HOST];
//     char subscribe[SIZE_OF_MQTT_TOPIC];
//     char publish[SIZE_OF_MQTT_TOPIC];
// }app_mqtt_config_t;

// typedef struct{
//     std::string mac;
//     hs_string_16_t fw_ver;
//     hs_string_32_t board_uuid;
//     hs_string_32_t board_name;
//     hs_string_32_t hw_ver;
//     hs_string_32_t device_type;  
// }app_device_t;

typedef struct{
    bool serial_log_enabled;
    uint32_t serial_log_level;
    bool udp_log_enabled; 
    uint32_t udp_log_level;
    char udp_server_ip[SIZE_OF_IP_ADDRESS];
    uint32_t udp_server_port;
}app_logging_t;


typedef struct {
	char url [SIZE_OF_NTWK_BASE_URL]; //"http://192.168.1.5/print";	//"http://ferp-iot-printer12121212"; hostname of the device
	uint32_t print_copy_count = DEFAULT_PRINT_COPY_COUNT;
	uint32_t print_delay_ms = DEFAULT_PRINTER_PRINT_DELAY_MS;
}printer_configs_t;

typedef struct {
    hsys_wifi_init_t wifi;
    app_settings_init_t app;
    printer_configs_t printer;
    hsys_mqtt_init_t mqtt;
    app_logging_t logging;
    char group[SIZE_OF_DEVICE_GROUP];
}app_config_t; 

typedef struct{
    unsigned long time_updated;
    uint64_t unit_pricex100;
    uint64_t total_pricex100;
    uint64_t volume_lx1000;
    bool start_stop;
    bool select_p;
    bool select_l;
} display_data_t;

typedef struct __attribute__((packed))
{
    uint8_t type;
    struct{
        struct 
        {
            uint8_t start_stop : 1;
            uint8_t select_p : 1;
            uint8_t select_l : 1;
            uint8_t select_ll : 1;
            uint8_t rest : 4;
        }flags;
        union
        {
            struct
            {
                uint8_t index : 1;				// mark error if index is not matching
                uint8_t unitprice : 1; 			// mark error if unit price indexes are not matching
                uint8_t totprice : 1;			// mark error if total price indexes are not matching
                uint8_t volume : 1;				// mark error if volume indexes are not matching
                uint8_t price_gap : 1;		    // mark error if price volume has a gap
                uint8_t rest : 3;
            }error;
            uint8_t errors;
        };	
        union
        {
            struct
            {
                uint32_t total_price;
                uint32_t volume_l;
            };
            uint64_t total_liters;
        };
        uint32_t unit_price;  
    }data;
} app_esp07_display_data_t;

typedef enum{
    APP_WIFI_EVENT_START = HSYS_WIFI_EVENT_SIZE,
    APP_WIFI_EVENT_NO_AVAILABLE_SIGNAL,
}app_wifi_event_t;

typedef enum{
    APP_CONFIG_EVENT_LOADED,

}app_config_event_t;

typedef enum{
    APP_CLOUD_EVNT_NETWORK_CONFIG_READY,
    APP_CLOUD_EVNT_NETWORK_CONFIG_FAILED_RETRING,
    APP_CLOUD_EVNT_FUEL_PUMPED_FAILED,
    APP_CLOUD_EVNT_FUEL_PUMPED_SUCCESS,
}app_cloud_event_t;

typedef enum {

} app_hw_event_t;

typedef enum {

}app_logging_event_t;

typedef enum {

}app_led_event_t;

typedef enum {

}app_printer_event_t;

typedef enum {
    APP_PRINT1_BUTTON_SORT_PRESSED,
    APP_PRINT1_BUTTON_LONG_PRESSED,
    APP_PRINT2_BUTTON_SORT_PRESSED,
    APP_PRINT2_BUTTON_LONG_PRESSED
}app_print_btn_event_t;

typedef enum {
    APP_DEFAULT_BTN_SHORT_PRESSED,
    APP_DEFAULT_BTN_LONG_PRESSED,
}app_default_btn_event_t;

typedef enum {
    // Same events as HSYS MQTT Events
    APP_MQTT_EVENT_ON_CONNECT = HSYS_MQTT_EVENT_ON_CONNECT,
    APP_MQTT_EVENT_ON_DISCONNECT = HSYS_MQTT_EVENT_ON_DISCONNECT,
    APP_MQTT_EVENT_NONE = HSYS_MQTT_EVENT_SIZE,
}app_mqtt_event_t;

typedef enum{
    APP_INTERNET_EVENT_CONNECTED,
    APP_INTERNET_EVENT_DISCONNECTED,
}app_internet_event_t;

typedef enum{
    APP_TIMEMAN_READY,
}app_timeman_event_t;

typedef enum{    
}app_buzzer_event_t;

typedef enum{    
}app_timing_event_t;

typedef enum{

}app_screen_event_t;

typedef enum{
    APP_FUEL_EVENT_PUMPING_STARTED,
    APP_FUEL_EVENT_PUMPING_STOPPED,
    APP_FUEL_EVENT_PUMPED,
}app_fuel_event_t;

typedef enum{

}app_retransmission_event_t;

typedef enum{

}app_ota_event_t;

typedef enum{
    APP_PUMP_STARTED,
    APP_PUMP_STOPPED,
}app_pump_event_t;

typedef enum{
    APP_ESP07_EVENT_FW_VERSION_LOADED,
    APP_ESP07_EVENT_DISPLAY1_DATA_READY,
    APP_ESP07_EVENT_DISPLAY2_DATA_READY,

}app_esp07_event_t;

typedef enum{
    APP_SPIFFS_EVNT_SPIFFS_READY,
}app_spiffs_event_t;

typedef enum {
    APP_SD_EVNT_SD_READY,
}app_sd_event_t;

typedef enum {
    APP_WEB_SERVER_EVENT_NONE = 0,
    APP_WEB_SERVER_EVENT_STARTED,
    APP_WEB_SERVER_EVENT_CONFIG_UPDATED,
}app_webserver_event_t;

typedef enum {
    APP_SYS_EVENT_REBOOT_SCHEDULED_IN_X_SECONDS = 0,
}app_sys_event_t;

// typedef void (*fp_app_pump_on_event_t)(app_pump_event_t event, void * arg);
typedef void (*fp_app_esp07_on_event_t)(app_esp07_event_t event, void * arg);
typedef void (*fp_app_wifi_on_event_t)(app_wifi_event_t event, void * arg);
typedef void (*fp_app_config_on_event_t)(app_config_event_t event, void * arg);
typedef void (*fp_app_ota_on_event_t)(app_ota_event_t event, void * arg);
typedef void (*fp_app_cloud_on_event_t)(app_cloud_event_t event, void * arg);
typedef void (*fp_app_hw_on_event_t)(app_hw_event_t event, void * arg);
typedef void (*fp_app_logging_on_event_t)(app_logging_event_t event, void * arg);
typedef void (*fp_app_led_on_event_t)(app_led_event_t event, void * arg);
typedef void (*fp_app_printer_on_event_t)(app_printer_event_t event, void * arg);
typedef void (*fp_app_print_btn_on_event_t)(app_print_btn_event_t event, void * arg);
typedef void (*fp_app_default_btn_on_event_t)(app_default_btn_event_t event, void * arg);
typedef void (*fp_app_buzzer_on_event_t)(app_buzzer_event_t event, void * arg);
typedef void (*fp_app_timing_on_event_t)(app_timing_event_t event, void * arg);
typedef void (*fp_app_screen_on_event_t)(app_screen_event_t event, void * arg);
typedef void (*fp_app_fuel_on_event_t)(app_fuel_event_t event, void * arg);
typedef void (*fp_app_retransmission_on_event_t)(app_retransmission_event_t event, void * arg);
typedef void (*fp_app_spiffs_on_event_t)(app_spiffs_event_t event, void * arg);
typedef void (*fp_app_sd_on_event_t)(app_sd_event_t event, void * arg);
typedef void (*fp_app_webserver_on_event_t)(app_webserver_event_t event, void * arg);
typedef void (*fp_app_sys_on_event_t)(app_sys_event_t event, void * arg);
typedef void (*fp_app_mqtt_on_event_t)(app_mqtt_event_t event, void * arg);
typedef void (*fp_app_internet_on_event_t)(app_internet_event_t event, void * arg);
typedef void (*fp_app_timeman_on_event_t)(app_timeman_event_t event, void * arg);

typedef void (*fp_wake_task_t)(void * arg);

typedef struct{
    fp_app_fuel_on_event_t on_fuel_event;
    fp_app_esp07_on_event_t on_esp07_event;
    fp_app_wifi_on_event_t on_wifi_event;
    fp_app_hw_on_event_t on_hw_event;
    fp_app_config_on_event_t on_config_event;
    fp_app_ota_on_event_t on_ota_event;
    fp_app_cloud_on_event_t on_cloud_event;
    fp_app_logging_on_event_t on_logging_event;
    fp_app_led_on_event_t on_led_event;
    fp_app_printer_on_event_t on_printer_event;
    fp_app_print_btn_on_event_t on_print_btn_event;
    fp_app_default_btn_on_event_t on_default_btn_event;
    fp_app_buzzer_on_event_t on_buzzer_event;
    fp_app_timing_on_event_t on_timing_event;
    fp_app_screen_on_event_t on_screen_event;
    fp_app_retransmission_on_event_t on_retransmission_event;
    fp_app_spiffs_on_event_t on_spiffs_event;
    fp_app_sd_on_event_t on_sd_event;
    fp_app_webserver_on_event_t on_webserver_event;
    fp_app_sys_on_event_t on_sys_event;
    fp_app_mqtt_on_event_t on_mqtt_event;
    fp_app_internet_on_event_t on_internet_event;
    fp_app_timeman_on_event_t on_timeman_event;
}event_table_t;

typedef struct {
    event_table_t * event_table;
    fp_wake_task_t fp_wake;
    void * wake_context;
}app_init_t;

typedef struct {
    fp_app_config_on_event_t fp_app_config_on_event;
    config_t * config_table;
    uint16_t config_table_size;
    app_init_t app_init;
}app_config_init_t;

typedef struct {
    int32_t (*fp_on_cloud_register_rqst)(void * arg);
    int32_t (*fp_on_cloud_event_startup_rqst)(void * arg);
    int32_t (*fp_on_cloud_event_status_updated)(void * arg);
    int32_t (*fp_on_cloud_event_hb_rqst)(void * arg);
    int32_t (*fp_on_cloud_event_reconnect_rqst)(void * arg);
    int32_t (*fp_on_cloud_event_pumped_rqst)(void * arg);
    int32_t (*fp_on_cloud_event_printed_rqst)(void * arg);
}cloud_driver_t;

typedef struct {
    fp_app_cloud_on_event_t fp_app_cloud_on_event;
    const cloud_driver_t * drv;
    app_init_t app_init;
}app_cloud_init_t;

typedef struct {
    fp_app_wifi_on_event_t fp_app_wifi_on_event;
    app_init_t app_init;
}app_wifi_init_t;


typedef struct {
    int32_t (*fp_on_esp32bin_file_received)(const char * filename, size_t index, uint8_t *data, size_t len, bool final);
    const char * (*fp_on_esp32bin_file_get_status_string)(void);
    int32_t (*fp_on_esp07bin_file_received)(const char * filename, size_t index, uint8_t *data, size_t len, bool final);
    const char * (*fp_on_esp07bin_file_get_status_string)(void);
}web_server_cb_t;

typedef struct {    
    fp_app_webserver_on_event_t fp_app_webserver_on_event;
    web_server_cb_t * cb_table;
    app_init_t app_init;
}app_webserver_init_t;

typedef struct {
    fp_app_internet_on_event_t fp_app_internet_on_event;
    app_init_t app_init;
}app_internet_init_t;

typedef struct {
    fp_app_esp07_on_event_t fp_app_esp07_on_event;
    app_init_t app_init;
}app_esp07_init_t;

typedef struct {
    fp_app_fuel_on_event_t fp_app_fuel_on_event;
    app_init_t app_init;
}app_fuel_init_t;

typedef struct {
    fp_app_print_btn_on_event_t fp_app_print_btn_on_event;
    app_init_t app_init;
}app_print_btn_init_t;

typedef struct {
    fp_app_default_btn_on_event_t fp_app_default_btn_on_event;
    app_init_t app_init;
}app_default_btn_init_t;

typedef struct {
    fp_app_retransmission_on_event_t fp_app_retransmission_on_event;
    app_init_t app_init;
}app_retransmit_init_t;

typedef struct {
    fp_app_hw_on_event_t fp_app_hw_on_event;
    app_init_t app_init;
}app_hw_init_t;


typedef int32_t (*fp_on_mqtt_msg_t)(const uint8_t * payload, uint16_t payload_len);
typedef const char * (*fp_get_mqtt_sub_topic_t)(uint8_t idx, char * path, fp_on_mqtt_msg_t * callback);
typedef struct {
    fp_app_mqtt_on_event_t fp_app_mqtt_on_event;
    // const app_mqtt_request_t * p_request_table;
    // uint16_t no_request_table_entries;
    fp_get_mqtt_sub_topic_t fp_get_mqtt_sub_topic;
    // int32_t (*fp_app_mqtt_set_config_cb)(const char * config, const void * value, uint16_t bytes, hsys_type_t type, uint32_t timeout_ms);
    // int32_t (*fp_app_mqtt_get_config_cb)(const char * config, void * value, uint16_t * pBytes, hsys_type_t * pType, uint32_t timeout_ms);    
    app_init_t app_init;
}app_mqtt_init_t;

// typedef struct {    
//     typedef void (*fp_on_)(app_internet_event_t event, void * arg);
// }ota_handler_t;

typedef struct {
    fp_app_ota_on_event_t fp_app_ota_on_event;
    app_init_t app_init;
}app_ota_init_t;

typedef struct {
    const char * filepath;
    const char * content;
    size_t * content_size;
    uint32_t timeout_ms;
    char mode[4]; // e.g., "r", "w", "a"
} file_operation_config_t;

typedef struct {
    bool (*fp_write)(file_operation_config_t * config);
    bool (*fp_read)(file_operation_config_t * config);
}hsys_spiffs_t;

typedef struct {
    const char * local_backup_filepath;
    const hsys_spiffs_t * spiffs;
    const hsys_rtc_t * rtc;
    const hsys_ntp_t * ntp;
}timeman_configs_t;

typedef struct {
    const timeman_configs_t * p_configs;
    fp_app_timeman_on_event_t fp_app_timeman_on_event;
    app_init_t app_init;
}timeman_init_t;

int32_t app_mqtt_publish(const char * topic, uint8_t qos, const char * payload);

void app_config_init(const app_config_init_t * p_config_init);
void app_cloud_init(const app_cloud_init_t * p_cloud_init);
void app_wifi_init(const app_wifi_init_t * p_wifi_init);
void app_webserver_init(const app_webserver_init_t * p_webserver_init);
void app_internet_init(const app_internet_init_t * p_internet_init);
void app_esp07_init(const app_esp07_init_t * p_esp07_init);
void app_fuel_init(const app_fuel_init_t * p_fuel_init);
void app_print_btn_init(const app_print_btn_init_t * p_print_btn_init); 
void app_default_btn_init(const app_default_btn_init_t * p_default_btn_init); 
void app_retransmit_init(const app_retransmit_init_t * p_retransmit_init); 
void app_hw_init(const app_hw_init_t * p_retransmit_init); 
void app_mqtt_init(const app_mqtt_init_t * p_mqtt_init); //fp_app_mqtt_on_event_t fp_app_config_on_event, event_table_t * event_table, int32_t priority);

void app_ota_init(fp_app_ota_on_event_t fp_app_ota_on_event, event_table_t * event_table, int32_t priority);
void app_logging_init(fp_app_logging_on_event_t fp_app_logging_on_event, event_table_t * event_table, int32_t priority);
void app_led_init(fp_app_led_on_event_t fp_app_led_on_event, event_table_t * event_table, int32_t priority);
void app_printer_init(fp_app_printer_on_event_t fp_app_printer_on_event, event_table_t * event_table, int32_t priority);


void app_buzzer_init(fp_app_buzzer_on_event_t fp_app_buzzer_on_event, event_table_t * event_table, int32_t priority);
void app_timing_init(fp_app_timing_on_event_t fp_app_timing_on_event, event_table_t * event_table, int32_t priority);
void app_screen_init(fp_app_screen_on_event_t fp_app_screen_on_event, event_table_t * event_table, int32_t priority);
void app_spiffs_init(fp_app_spiffs_on_event_t fp_app_spiffs_on_event, event_table_t * event_table, int32_t priority);
void app_sd_init(fp_app_sd_on_event_t fp_app_sd_on_event, event_table_t * event_table, int32_t priority);
void app_sys_init(fp_app_sys_on_event_t fp_app_wifi_on_event, event_table_t * event_table, int32_t priority);

int32_t app_spiffs_append_line(String file_path, String line, uint32_t timeout_ms);
int32_t app_spiffs_create_file(String file_path, uint32_t timeout_ms);
int32_t app_spiffs_delete_file(String file_path, uint32_t timeout_ms);
int32_t app_spiffs_write_file(String file_path, String content, uint32_t timeout_ms);
int32_t app_spiffs_read_file(String file_path, String & content, uint32_t timeout_ms);

int32_t app_config_get_config_json(String & config_json, uint32_t timeout_ms);
int32_t app_config_set_config_json(String & config_json, uint32_t timeout_ms);
int32_t app_config_get_mqtt_init(hsys_mqtt_init_t * mqtt_init, uint32_t timeout_ms);
int32_t app_config_get_app_settings(app_settings_init_t * app_settings_init, uint32_t timeout_ms);
// int32_t app_config_get_device(app_device_t * app_device, uint32_t timeout_ms);
int32_t app_config_get_mac_str(char * mac, uint32_t timeout_ms);
int32_t app_config_get_uuid(char * uuid, uint32_t timeout_ms);
int32_t app_config_get_display_type(uint32_t * display_type, uint32_t timeout_ms);

int32_t app_config_get_config(const char * config_name, void * config_value, uint32_t timeout_ms);

int32_t app_config_get_wifi_init(hsys_wifi_init_t * wifi_init, uint32_t timeout_ms);
int32_t app_config_set(const char * config_name, const void * config_value, uint16_t bytes, hsys_type_t type, uint32_t timeout_ms);
int32_t app_config_get(const char * config_name, void * config_value, uint16_t * bytes, hsys_type_t * type, uint32_t timeout_ms);

// const app_config_t * app_config_get();


void app_default_btn_run();
void app_print_run();
void app_internet_run();
void app_wifi_run();
void app_config_run();
void app_cloud_run();
void app_hw_run();
void app_webserver_run();
void app_esp07_run();
void app_fuel_run();
void app_retransmit_run();
void app_mqtt_run();

void app_init();
void app_run();


int32_t app_timeman_init(const timeman_init_t * p_timeman_init);
int32_t timeman_get_last_working(time_t * time);
int32_t timeman_update_last_working_time(void);
void timeman_run(void);

bool hsys_spiffs_write(file_operation_config_t * config);
bool hsys_spiffs_read(file_operation_config_t * config);

#endif /* _APP_H_ */