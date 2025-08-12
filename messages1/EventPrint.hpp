#ifndef EVENT_PRINT_HPP
#define EVENT_PRINT_HPP

#include "Message.hpp"
#include <string>
#include <ArduinoJson.h>

typedef struct {
    hs_string_16_t print_time;
    hs_string_16_t print_note;
    hs_string_16_t time_stamp;
    double unit_price;
    double total_price;
    double volume_l;
    hs_string_16_t nozzle_id;
    hs_string_16_t fuel_type;
} print_event_t;

class EventPrint : public Message {
private:
    print_event_t event_data;

public:
    EventPrint() = delete;
    explicit EventPrint(const print_event_t& event_data);

    std::string to_json() const override;
    void from_json(const std::string& json_str) override;

    // Getter for event data
    print_event_t get_event_data() const;

    EventPrint& operator=(const EventPrint& other);
};

#endif // EVENT_PRINT_HPP
