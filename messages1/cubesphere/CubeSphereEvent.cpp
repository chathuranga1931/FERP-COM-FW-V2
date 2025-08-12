
#include "CubeSphereEvent.hpp"

#define JSON_BUFFER_SIZE 1024

CubeSphereEvent::CubeSphereEvent(const cubesphere_event_t& event) : event(event) {}

std::string CubeSphereEvent::to_json() const {    
    DynamicJsonDocument doc(JSON_BUFFER_SIZE);
    JsonObject jsonEvent = doc.createNestedObject("event");
    jsonEvent["device"] = std::string(event.device.data);
    jsonEvent["time"] = std::string(event.time.data);
    jsonEvent["event"] = std::string(event.event.data);
    
    JsonObject jsonBody = jsonEvent.createNestedObject("body");
    jsonBody["L"] = event.body.L;
    jsonBody["T"] = std::string(event.body.T.data);
    jsonBody["P"] = event.body.P;
    jsonBody["U"] = event.body.U;
    
    std::string output;
    serializeJson(doc, output);
    return output;
}

void CubeSphereEvent::from_json(const std::string& json_str) {
    
    DynamicJsonDocument doc(JSON_BUFFER_SIZE);
    deserializeJson(doc, json_str);

    JsonObject jsonEvent = doc["event"];
    strncpy(event.device.data, jsonEvent["time"].as<std::string>().c_str(), event.device.size - 1);
    strncpy(event.event.data, jsonEvent["event"].as<std::string>().c_str(), event.event.size - 1);
    strncpy(event.time.data, jsonEvent["time"].as<std::string>().c_str(), event.time.size - 1);
    
    JsonObject jsonBody = jsonEvent["body"];
    event.body.L = jsonBody["L"].as<double>();
    strncpy(event.body.T.data, jsonBody["T"].as<std::string>().c_str(), event.body.T.size - 1);
    event.body.P = jsonBody["P"].as<double>();
    event.body.U = jsonBody["U"].as<double>();   

}

cubesphere_event_t CubeSphereEvent::get_event_data() const {
    return event;
}
