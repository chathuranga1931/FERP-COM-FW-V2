
#ifndef HSYS_MQTT_H
#define HSYS_MQTT_H

#include <stdio.h>
#include <stdbool.h>
#include <string>

#include "user_config.h"


typedef struct {
    char host[SIZE_OF_MQTT_HOST];
    uint32_t port;
    // char device_type[SIZE_OF_DEVICE_TYPE];
    // char device_uuid[SIZE_OF_UUID];
    // char device_group[SIZE_OF_DEVICE_GROUP];

    // char base_topic[SIZE_OF_BASE_TOPIC];
    // uint8_t encryptionKey[SIZE_OF_ENCRYPTION_KEY];
}hsys_mqtt_init_t;

typedef struct {
    bool is_connected;
    char host[SIZE_OF_MQTT_HOST];
    uint32_t port;
}hsys_mqtt_t;

typedef enum{
    HSYS_MQTT_EVENT_NONE = 0,
    HSYS_MQTT_EVENT_ON_CONNECT,
    HSYS_MQTT_EVENT_ON_DISCONNECT,
    HSYS_MQTT_EVENT_ON_SUBSCRIBE,
    HSYS_MQTT_EVENT_ON_UNSUBSCRIBE,
    HSYS_MQTT_EVENT_ON_MESSAGE,
    HSYS_MQTT_EVENT_ON_PUBLISH,

    HSYS_MQTT_EVENT_SIZE,
}mqtt_event_t;

typedef struct {
    char * topic;
    char * payload;
    uint8_t qos;
    bool dup;
    bool retain;
    size_t len;
    size_t index;
    size_t total;
}mqtt_rx_message_t;

typedef void (*fp_on_mqtt_event_t)(mqtt_event_t event, void * arg);

int32_t hsys_mqtt_init(hsys_mqtt_init_t mqtt_config_init, hsys_mqtt_t * mqtt_handle, fp_on_mqtt_event_t on_mqtt_event_cb);
int32_t hsys_mqtt_connect(hsys_mqtt_t * mqtt_handle);
int32_t hsys_mqtt_subscribe(const char * topic, uint8_t qos);
int32_t hsys_mqtt_publish(const char * topic, uint8_t qos, const char * payload);
int32_t hsys_mqtt_disconnect(hsys_mqtt_t * mqtt_handle);
bool hsys_mqtt_is_connected(hsys_mqtt_t * mqtt_handle);

#endif // HSYS_MQTT_H