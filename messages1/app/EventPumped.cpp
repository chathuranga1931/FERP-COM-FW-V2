
#include "EventPumped.hpp"

#define JSON_BUFFER_SIZE 256

EventPumped::EventPumped(const nozzle_event_t &_event)
    : event_data(_event) {

    }

std::string EventPumped::to_json() const {
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    doc["time"] = event_data.time_stamp;
    doc["U"] = event_data.unit_pricex100;
    doc["T"] = event_data.total_pricex100;
    doc["L"] = event_data.volume_lx1000;

    std::string json_str;
    serializeJson(doc, json_str);
    return json_str;
}

void EventPumped::from_json(const std::string& json_str) {
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    DeserializationError error = deserializeJson(doc, json_str);
    if (error) {
        return;
    }

    event_data.time_stamp = doc["time"];
    event_data.unit_pricex100 = doc["U"];
    event_data.total_pricex100 = doc["T"];
    event_data.volume_lx1000 = doc["L"];
}

nozzle_event_t EventPumped::get_event_data() const {
    return event_data;
}

EventPumped& EventPumped::operator=(const EventPumped& other){
    if (this != &other) { // Prevent self-assignment
        event_data.time_stamp =  other.event_data.time_stamp;
        event_data.unit_pricex100 =  other.event_data.unit_pricex100;
        event_data.total_pricex100 = other.event_data.total_pricex100;
        event_data.volume_lx1000 = other.event_data.volume_lx1000;
    }
    return *this;
}
