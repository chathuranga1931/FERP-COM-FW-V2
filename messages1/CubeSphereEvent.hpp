// cs_msg_event_pumped.hpp
#ifndef CS_MSG_EVENT_PUMPED_HPP
#define CS_MSG_EVENT_PUMPED_HPP

#include "Message.hpp"
#include <ArduinoJson.h>
#include <vector>

struct EventBody {
    double L;
    hs_string_16_t T;
    double P;
    double U;
};

struct EventTags {
    hs_string_64_t test_data;
};

struct cubesphere_event_t {
    hs_string_128_t device;
    hs_string_64_t time;
    EventBody body;
    hs_string_64_t event;
    EventTags tags;
};

class CubeSphereEvent : public Message {
public:
    CubeSphereEvent() = delete;
    CubeSphereEvent(const cubesphere_event_t& event);
    std::string to_json() const override;
    void from_json(const std::string& json_str) override;
    cubesphere_event_t get_event_data() const;
private:
    cubesphere_event_t event;
};

#endif // CS_MSG_EVENT_PUMPED_HPP