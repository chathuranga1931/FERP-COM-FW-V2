
#include <Arduino.h>
#include <AsyncMqttClient.h>
#include <IPAddress.h>

#include "hsys_logger.h"

#include "hsys_mqtt.h"

#define __TAG__  "HS_MQTT "

#define EXEC_IF_NOT_NULL(x, ...) 		((x != NULL) ? x(__VA_ARGS__): (void)-1)

static AsyncMqttClient mqttClient;
static fp_on_mqtt_event_t _on_mqtt_event_cb = nullptr;
// static hsys_mqtt_t _mqtt_config;

void onMqttConnect(bool sessionPresent) {

    LOG_MSG_DEBUG("Connected to MQTT, Session present: %d", sessionPresent);
    EXEC_IF_NOT_NULL(_on_mqtt_event_cb, HSYS_MQTT_EVENT_ON_CONNECT, nullptr);
}

int32_t hsys_mqtt_subscribe(const char *topic, uint8_t qos) {    
    
    int32_t ret = 0;
    do{

        if((mqttClient.connected() == false) || (topic == nullptr)) {
            ret = -1;
            break;
        }

        uint16_t packetIdSub = mqttClient.subscribe(topic, qos);
        // LOG_MSG_DEBUG("Subscribing to topic: " + std::string(topic) + 
        //     " at QoS " + std::to_string(qos) + 
        //     ", packetId: " + std::to_string(packetIdSub));

    }while(false);
    return ret;
}

int32_t hsys_mqtt_publish(const char * topic, uint8_t qos, const char * payload) {
    
    int32_t ret = 0;
    do{

        if((mqttClient.connected() == false)
            || (topic == nullptr)
            || (payload == nullptr)) {
            ret = -1;
            break;
        }

        uint16_t packetIdSub = mqttClient.publish(topic, qos, true, payload);
        // LOG_MSG_DEBUG("Published to topic: " + std::string(topic) + 
        //     " at QoS " + std::to_string(qos) + 
        //     " with payload: " + std::string(payload) + 
        //     ", packetId: " + std::to_string(packetIdSub));

    }while(false);
    return ret;
} 

void onMqttDisconnect(AsyncMqttClientDisconnectReason reason) {
    LOG_MSG_DEBUG("Disconnected from MQTT.");
    EXEC_IF_NOT_NULL(_on_mqtt_event_cb, HSYS_MQTT_EVENT_ON_DISCONNECT, nullptr);
}

void onMqttSubscribe(uint16_t packetId, uint8_t qos) {
    LOG_MSG_DEBUG("Subscribe acknowledged.");
    // LOG_MSG_DEBUG("  packetId: ");
    // LOG_MSG_DEBUG(std::to_string(packetId));
    // LOG_MSG_DEBUG("  qos: ");
    // LOG_MSG_DEBUG(std::to_string(qos));
    EXEC_IF_NOT_NULL(_on_mqtt_event_cb, HSYS_MQTT_EVENT_ON_SUBSCRIBE, nullptr);
}

void onMqttUnsubscribe(uint16_t packetId) {
    LOG_MSG_DEBUG("Unsubscribe acknowledged.");
    // LOG_MSG_DEBUG("  packetId: ");
    // LOG_MSG_DEBUG(std::to_string(packetId));
    EXEC_IF_NOT_NULL(_on_mqtt_event_cb, HSYS_MQTT_EVENT_ON_UNSUBSCRIBE, nullptr);
}

void onMqttMessage(char* topic, char* payload, AsyncMqttClientMessageProperties properties, size_t len, size_t index, size_t total) {

    // LOG_MSG_DEBUG("Message received. %ld", len);
    // LOG_DEBUG_BUFFER("Message: ", payload, (uint8_t)len);

    mqtt_rx_message_t mqtt_rx_message = {
        .topic = topic,
        .payload = payload,
        .qos = properties.qos,
        .dup = properties.dup,
        .retain = properties.retain,
        .len = len, 
        .index = index,
        .total = total
    };

    EXEC_IF_NOT_NULL(_on_mqtt_event_cb, HSYS_MQTT_EVENT_ON_MESSAGE, (void *)&mqtt_rx_message);
}

void onMqttPublish(uint16_t packetId) {
    LOG_MSG_DEBUG("Publish acknowledged packetId: %d", packetId);
    EXEC_IF_NOT_NULL(_on_mqtt_event_cb, HSYS_MQTT_EVENT_ON_PUBLISH, nullptr);
}

int32_t hsys_mqtt_connect(hsys_mqtt_t * mqtt_handle){
    LOG_MSG_DEBUG("Connecting to MQTT... %s : %ld " , mqtt_handle->host, mqtt_handle->port);

    if(DEFAULT_MQTT_HOST_TYPE == MQTT_HOST_TYPE_IP){
        mqttClient.setServer(IPAddress((const uint8_t *)mqtt_handle->host), mqtt_handle->port);         
    }
    else{
        mqttClient.setServer(mqtt_handle->host, mqtt_handle->port); 
    }
    mqttClient.connect();

    return 0;
}

int32_t hsys_mqtt_disconnect(hsys_mqtt_t * mqtt_handle){

    LOG_MSG_DEBUG("Disconnecting from MQTT... ");    
    mqttClient.disconnect();

    return 0;
}

bool hsys_mqtt_is_connected(hsys_mqtt_t * mqtt_handle){

    LOG_MSG_DEBUG("Check for Connectivity... ");    
    return mqttClient.connected();
}

int32_t hsys_mqtt_init(hsys_mqtt_init_t mqtt_config_init, hsys_mqtt_t * mqtt_handle, fp_on_mqtt_event_t on_mqtt_event_cb){

    mqtt_handle->port = mqtt_config_init.port;
    memcpy(mqtt_handle->host, mqtt_config_init.host, SIZE_OF_MQTT_HOST);

    mqttClient.onConnect(onMqttConnect);
    mqttClient.onDisconnect(onMqttDisconnect);
    mqttClient.onSubscribe(onMqttSubscribe);
    mqttClient.onUnsubscribe(onMqttUnsubscribe);
    mqttClient.onMessage(onMqttMessage);
    mqttClient.onPublish(onMqttPublish);

    _on_mqtt_event_cb = on_mqtt_event_cb;

    return 0;
}