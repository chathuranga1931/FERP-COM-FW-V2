#ifndef RETRANSMIT_STATUS_HPP
#define RETRANSMIT_STATUS_HPP

#include "Message.hpp"
#include <string>
#include <ArduinoJson.h>

typedef struct {
    hs_string_32_t date_at_0;
    int idx_at_0;
    int idx_at_1;
    int idx_at_2;
} retransmit_status_t;

class RetransmitStatus : public Message {
private:
    retransmit_status_t status_data;

public:
    RetransmitStatus() = delete;
    explicit RetransmitStatus(const retransmit_status_t& status_data);

    std::string to_json() const override;
    void from_json(const std::string& json_str) override;

    // Getter for status data
    retransmit_status_t get_status_data() const;

    RetransmitStatus& operator=(const RetransmitStatus& other);
};

#endif // RETRANSMIT_STATUS_HPP
