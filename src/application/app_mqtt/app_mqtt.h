
#include "string.h"

#include "ArduinoJson.h"

#ifndef APP_REQUESTS_H
#define APP_REQUESTS_H

#define APP_MQTT_REQUEST_MSG_NONE       (99999)

// typedef enum{
//     APP_MQTT_REQUEST_MSG_SET_DEVICE,
//     APP_MQTT_REQUEST_MSG_SET_APP,
//     APP_MQTT_REQUEST_MSG_SET_4TO20MA_ADC,
//     APP_MQTT_REQUEST_MSG_SET_4TO20MA_SENSOR,

//     APP_MQTT_REQUEST_MSG_GET_DEVICE,
//     APP_MQTT_REQUEST_MSG_GET_APP,
//     APP_MQTT_REQUEST_MSG_GET_4TO20MA_ADC,
//     APP_MQTT_REQUEST_MSG_GET_4TO20MA_SENSOR,

//     APP_MQTT_REQUEST_MSG_GET_SNSR_DT,

//     APP_MQTT_REQUEST_MSG_SET_SERL_LOG_LVL,
//     APP_MQTT_REQUEST_MSG_GET_SERL_LOG_LVL,
    
//     APP_MQTT_REQUEST_MSG_ENABLE_SENSOR_LOGS,
//     APP_MQTT_REQUEST_MSG_REBOOT,

//     APP_MQTT_NO_REQUEST_MSG_TYPES,
//     APP_MQTT_REQUEST_MSG_NONE,
// }app_mqtt_request_msg_type_t;

// const std::string _request_types[APP_MQTT_NO_REQUEST_MSG_TYPES] = {
//     "set_config_device",
//     "set_config_app",
//     "set_config_4to20ma_adc",
//     "set_config_4to20ma_sensor",

//     "get_config_device",
//     "get_config_app",
//     "get_config_4to20ma_adc",
//     "get_config_4to20ma_sensor",

//     "get_snsr_dt",
//     "set_serl_log_lvl",
//     "get_serl_log_lvl",

//     "enable_sensor_raw_logs",
//     "reboot"
// };


typedef int32_t (*fp_on_request)(const char * payload, uint16_t payload_len, char *response_payload);
#define MAX_JSON_NAME_LEN   32  // Adjust as needed

typedef struct {
    char request_json_name[MAX_JSON_NAME_LEN];
    fp_on_request on_request;
    uint32_t expected_response_max_bytes;
}app_mqtt_request_t;

int32_t app_mqtt_on_request(const char * payload, uint8_t * response_payload, uint32_t bytes);

#endif // APP_REQUESTS_H