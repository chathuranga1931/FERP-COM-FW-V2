#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <ArduinoJson.h>
#include <string>

struct hs_string_16_s{
    static constexpr uint32_t size = 16;
    char data[16];
};
typedef hs_string_16_s hs_string_16_t;

struct  hs_string_32_s {
    static constexpr uint32_t size = 32;
    char data[32];
};
typedef hs_string_32_s hs_string_32_t;

struct hs_string_64_s {
    static constexpr uint32_t size = 64;
    char data[64];
};
typedef hs_string_64_s hs_string_64_t;

struct  hs_string_128_s {
    static constexpr uint32_t size = 128;
    char data[128];
};
typedef hs_string_128_s hs_string_128_t;

struct  hs_string_256_s {
    static constexpr uint32_t size = 256;
    char data[256];
};
typedef hs_string_256_s hs_string_256_t;

class Message {
public:
    virtual std::string to_json() const = 0;
    virtual void from_json(const std::string& json_str) = 0;
    virtual ~Message() = default;
};

#endif // MESSAGE_HPP
