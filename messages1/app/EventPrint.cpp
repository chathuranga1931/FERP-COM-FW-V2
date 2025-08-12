
#include "EventPrint.hpp"

#define JSON_BUFFER_SIZE 512

// Constructor accepting structure directly
EventPrint::EventPrint(const print_event_t& event_data) 
    : event_data(event_data) {}

// Convert object to JSON
std::string EventPrint::to_json() const {
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;

    doc["print_time"] = std::string(event_data.print_time.data);
    doc["print_note"] = std::string(event_data.print_note.data);
    doc["time_stamp"] = std::string(event_data.time_stamp.data);
    doc["unit_price"] = event_data.unit_price;
    doc["total_price"] = event_data.total_price;
    doc["volume_l"] = event_data.volume_l;
    doc["nozzle_id"] = std::string(event_data.nozzle_id.data);
    doc["fuel_type"] = std::string(event_data.fuel_type.data);

    std::string json_output;
    serializeJson(doc, json_output);
    return json_output;
}

// Populate object from JSON
void EventPrint::from_json(const std::string& json_str) {    
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    DeserializationError error = deserializeJson(doc, json_str);
    if (error) {
        return; // Handle error if needed
    }

    strncpy(event_data.print_time.data, doc["print_time"].as<std::string>().c_str(), event_data.print_time.size - 1);
    strncpy(event_data.print_note.data, doc["print_note"].as<std::string>().c_str(), event_data.print_note.size - 1);
    strncpy(event_data.time_stamp.data, doc["time_stamp"].as<std::string>().c_str(), event_data.time_stamp.size - 1);
    event_data.unit_price = doc["unit_price"].as<double>();
    event_data.total_price = doc["total_price"].as<double>();
    event_data.volume_l = doc["volume_l"].as<double>();
    strncpy(event_data.nozzle_id.data, doc["nozzle_id"].as<std::string>().c_str(), event_data.nozzle_id.size - 1);
    strncpy(event_data.fuel_type.data, doc["fuel_type"].as<std::string>().c_str(), event_data.fuel_type.size - 1);
}

// Getter for event data
print_event_t EventPrint::get_event_data() const {
    return event_data;
}

// Assignment operator
EventPrint& EventPrint::operator=(const EventPrint& other) {
    if (this != &other) {
        event_data = other.event_data;
    }
    return *this;
}
