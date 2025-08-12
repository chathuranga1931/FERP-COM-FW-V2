#ifndef EVENT_CORE_HEARTBEAT_HPP
#define EVENT_CORE_HEARTBEAT_HPP

#include "Message.hpp"
#include <string>
#include <ArduinoJson.h>

typedef struct {
    hs_string_64_t device;
    hs_string_16_t time;
    struct {
        int rssi;
        long uptime;
        hs_string_16_t hw_version;
        hs_string_16_t sw_version;
        hs_string_32_t local_ip;
        hs_string_32_t mac;
        hs_string_64_t wifi_ssid;
        hs_string_64_t wifi_password;
        hs_string_16_t dt_version;
        bool rtc_status;
        bool sd_status;
        uint32_t sd_size;
    } body;
    hs_string_64_t event;
} core_heartbeat_event_t;

class CubeSphereHB : public Message {
private:
    core_heartbeat_event_t event_data;

public:
    CubeSphereHB() = delete;
    explicit CubeSphereHB(const core_heartbeat_event_t& event_data);

    std::string to_json() const override;
    void from_json(const std::string& json_str) override;

    // Getter for event data
    core_heartbeat_event_t get_event_data() const;

    CubeSphereHB& operator=(const CubeSphereHB& other);
};

#endif // EVENT_CORE_HEARTBEAT_HPP
