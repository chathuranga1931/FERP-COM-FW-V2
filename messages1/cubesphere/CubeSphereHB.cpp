
#include "CubeSphereHB.hpp"

#define JSON_BUFFER_SIZE 1024

// Constructor accepting structure directly
CubeSphereHB::CubeSphereHB(const core_heartbeat_event_t& event_data) 
    : event_data(event_data) {}

// Convert object to JSON
std::string CubeSphereHB::to_json() const {
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    
    doc["device"] = std::string(event_data.device.data);
    doc["time"] = std::string(event_data.time.data);
    JsonObject body = doc.createNestedObject("body");
    body["rssi"] = event_data.body.rssi;
    body["uptime"] = event_data.body.uptime;
    body["hw_version"] = std::string(event_data.body.hw_version.data);
    body["sw_version"] = std::string(event_data.body.sw_version.data);
    body["local_ip"] = std::string(event_data.body.local_ip.data);
    body["mac"] = std::string(event_data.body.mac.data);
    body["wifi_ssid"] = std::string(event_data.body.wifi_ssid.data);
    body["wifi_password"] = std::string(event_data.body.wifi_password.data);
    body["dt_version"] = std::string(event_data.body.dt_version.data);
    body["rtc_status"] = event_data.body.rtc_status;
    body["sd_status"] = event_data.body.sd_status;
    body["sd_size"] = event_data.body.sd_size;
    doc["event"] = std::string(event_data.event.data);

    std::string json_output;
    serializeJson(doc, json_output);
    return json_output;
}

// Populate object from JSON
void CubeSphereHB::from_json(const std::string& json_str) {
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    DeserializationError error = deserializeJson(doc, json_str);
    if (error) {
        return; // Handle error if needed
    }

    strncpy(event_data.device.data, doc["device"].as<std::string>().c_str(), event_data.time.size - 1);
    strncpy(event_data.time.data, doc["time"].as<std::string>().c_str(), event_data.time.size - 1);    
    event_data.body.rssi = doc["body"]["rssi"].as<int>();
    event_data.body.uptime = doc["body"]["uptime"].as<long>();
    strncpy(event_data.body.hw_version.data, doc["body"]["hw_version"].as<std::string>().c_str(), event_data.body.hw_version.size - 1);
    strncpy(event_data.body.sw_version.data, doc["body"]["sw_version"].as<std::string>().c_str(), event_data.body.sw_version.size - 1);
    strncpy(event_data.body.local_ip.data, doc["body"]["local_ip"].as<std::string>().c_str(), event_data.body.local_ip.size - 1);
    strncpy(event_data.body.mac.data, doc["body"]["mac"].as<std::string>().c_str(), event_data.body.mac.size - 1);
    strncpy(event_data.body.wifi_ssid.data, doc["body"]["wifi_ssid"].as<std::string>().c_str(), event_data.body.wifi_ssid.size - 1);
    strncpy(event_data.body.wifi_password.data, doc["body"]["wifi_password"].as<std::string>().c_str(), event_data.body.wifi_password.size - 1);
    strncpy(event_data.body.dt_version.data, doc["body"]["dt_version"].as<std::string>().c_str(), event_data.body.dt_version.size - 1);
    event_data.body.rtc_status = doc["body"]["rtc_status"].as<bool>();
    event_data.body.sd_status = doc["body"]["sd_status"].as<bool>();
    event_data.body.sd_size = doc["body"]["sd_size"].as<uint32_t>();
    strncpy(event_data.event.data, doc["event"].as<std::string>().c_str(), event_data.event.size - 1);
}

// Getter for event data
core_heartbeat_event_t CubeSphereHB::get_event_data() const {
    return event_data;
}

// Assignment operator
CubeSphereHB& CubeSphereHB::operator=(const CubeSphereHB& other) {
    if (this != &other) {
        event_data = other.event_data;
    }
    return *this;
}
