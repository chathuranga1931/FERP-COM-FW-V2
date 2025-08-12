#include "RetransmitStatus.hpp"

#define JSON_BUFFER_SIZE 128

// Constructor accepting structure directly
RetransmitStatus::RetransmitStatus(const retransmit_status_t& status_data) 
    : status_data(status_data) {}

// Convert object to JSON
std::string RetransmitStatus::to_json() const {
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;

    doc["date_at_0"] = std::string(status_data.date_at_0.data); 
    doc["idx_at_0"] = status_data.idx_at_0;
    doc["idx_at_1"] = status_data.idx_at_1;
    doc["idx_at_2"] = status_data.idx_at_2;

    std::string json_output;
    serializeJson(doc, json_output);
    return json_output;
}

// Populate object from JSON
void RetransmitStatus::from_json(const std::string& json_str) {
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    DeserializationError error = deserializeJson(doc, json_str);
    if (error) {
        return; // Handle error if needed
    }

    strncpy(status_data.date_at_0.data, doc["date_at_0"].as<std::string>().c_str(), status_data.date_at_0.size - 1);
    status_data.idx_at_0 = doc["idx_at_0"].as<int>();
    status_data.idx_at_1 = doc["idx_at_1"].as<int>();
    status_data.idx_at_2 = doc["idx_at_2"].as<int>();
}

// Getter for status data
retransmit_status_t RetransmitStatus::get_status_data() const {
    return status_data;
}

// Assignment operator
RetransmitStatus& RetransmitStatus::operator=(const RetransmitStatus& other) {
    if (this != &other) {
        strncpy(status_data.date_at_0.data, other.status_data.date_at_0.data, status_data.date_at_0.size - 1);
        status_data.idx_at_0 = other.status_data.idx_at_0;
        status_data.idx_at_1 = other.status_data.idx_at_1;
        status_data.idx_at_2 = other.status_data.idx_at_2;
    }
    return *this;
}
