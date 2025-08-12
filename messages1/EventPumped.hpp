#ifndef EVENT_PUMPED_HPP
#define EVENT_PUMPED_HPP

#include "Message.hpp"
#include <string>

typedef struct {
    uint8_t n_idx;
    long time_stamp;
    uint16_t unit_pricex100;
    uint16_t total_pricex100;
    uint16_t volume_lx1000;
} nozzle_event_t;

class EventPumped : public Message {
private:
    nozzle_event_t event_data;

public:
    EventPumped() = delete;
    EventPumped(const nozzle_event_t &_event);

    std::string to_json() const override;
    void from_json(const std::string& json_str) override;

    // Getter for event data
    nozzle_event_t get_event_data() const;

    EventPumped& operator=(const EventPumped& other);
};

// Function prototype
std::string convert_to_json(const EventPumped& event);

#endif // EVENT_PUMPED_HPP
