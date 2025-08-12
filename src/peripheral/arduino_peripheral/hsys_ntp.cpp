#include "hsys_ntp.h"
#include <NTPClient.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <string.h>

// Static variables
static WiFiUDP ntpUDP;
static NTPClient* timeClient = nullptr;
static bool is_initialized = false;
static bool is_synced = false;
static hsys_ntp_config_t current_config;

const hsys_ntp_config_t default_config = {
    "pool.ntp.org",    // primary_server
    "time.nist.gov",   // backup_server
    3600,              // sync_interval
    0                  // timezone_offset
};

hsys_ntp_error_t hsys_ntp_init_default(void) {

    return hsys_ntp_init(&default_config);
}

hsys_ntp_error_t hsys_ntp_init(const hsys_ntp_config_t* config) {
    if (config == nullptr) {
        return HSYS_NTP_ERROR_INVALID_PARAMETER;
    }

    if (is_initialized) {
        hsys_ntp_deinit();
    }

    memcpy(&current_config, config, sizeof(hsys_ntp_config_t));
    
    timeClient = new NTPClient(ntpUDP, config->primary_server, config->timezone_offset, config->sync_interval * 1000);
    timeClient->begin();

    is_initialized = true;
    return HSYS_NTP_OK;
}

hsys_ntp_error_t hsys_ntp_sync_now(void) {
    if (!is_initialized || timeClient == nullptr) {
        return HSYS_NTP_ERROR_INIT_FAILED;
    }

    if (timeClient->forceUpdate()) {
        is_synced = true;
        return HSYS_NTP_OK;
    }

    // Try backup server if primary fails
    delete timeClient;
    timeClient = new NTPClient(ntpUDP, current_config.backup_server, 
                              current_config.timezone_offset, 
                              current_config.sync_interval * 1000);
    
    timeClient->begin();
    if (timeClient->forceUpdate()) {
        is_synced = true;
        return HSYS_NTP_OK;
    }

    is_synced = false;
    return HSYS_NTP_ERROR_SYNC_FAILED;
}

hsys_ntp_error_t hsys_ntp_get_time(struct tm* time_info) {
    if (!is_initialized || timeClient == nullptr || !time_info) {
        return HSYS_NTP_ERROR_INVALID_PARAMETER;
    }

    timeClient->update();
    time_t epoch = timeClient->getEpochTime();
    struct tm* timeinfo = localtime(&epoch);
    memcpy(time_info, timeinfo, sizeof(struct tm));

    return HSYS_NTP_OK;
}

hsys_ntp_error_t hsys_ntp_get_epochtime(time_t * epoch_time) {

    if (!is_initialized || timeClient == nullptr || epoch_time == nullptr) {
        return HSYS_NTP_ERROR_INVALID_PARAMETER;
    }

    *epoch_time = timeClient->getEpochTime();
    return HSYS_NTP_OK;
}

bool hsys_ntp_is_synchronized(void) {
    return is_synced;
}

hsys_ntp_error_t hsys_ntp_format_time(const struct tm* time_info, 
                                     const char* format, 
                                     char* buffer, 
                                     size_t buffer_size) {
    if (!time_info || !format || !buffer || buffer_size == 0) {
        return HSYS_NTP_ERROR_INVALID_PARAMETER;
    }

    if (strftime(buffer, buffer_size, format, time_info) == 0) {
        return HSYS_NTP_ERROR_INVALID_PARAMETER;
    }

    return HSYS_NTP_OK;
}

hsys_ntp_error_t hsys_ntp_deinit(void) {
    if (timeClient != nullptr) {
        timeClient->end();
        delete timeClient;
        timeClient = nullptr;
    }
    
    is_initialized = false;
    is_synced = false;
    return HSYS_NTP_OK;
}

bool hsys_ntp_get_epochtime_wrapper(time_t * epoch_time) {
    return hsys_ntp_get_epochtime(epoch_time) == HSYS_NTP_OK;
}

bool hsys_ntp_init_default_wrapper(void) {
    return hsys_ntp_init_default() == HSYS_NTP_OK;
}

bool hsys_ntp_init_wrapper(const hsys_ntp_config_t * config) {
    return hsys_ntp_init(config) == HSYS_NTP_OK;
}

bool hsys_ntp_sync_now_wrapper(void) {
    return hsys_ntp_sync_now() == HSYS_NTP_OK;
}

bool hsys_ntp_get_time_wrapper(struct tm * time_info) {
    return hsys_ntp_get_time(time_info) == HSYS_NTP_OK;
}

bool hsys_ntp_is_synchronized_wrapper(void) {
    return hsys_ntp_is_synchronized();
}

bool hsys_ntp_format_time_wrapper(const struct tm * time_info, 
                                  const char * format, 
                                  char * buffer, 
                                  size_t buffer_size) {
    return hsys_ntp_format_time(time_info, format, buffer, buffer_size) == HSYS_NTP_OK;
}

bool hsys_ntp_deinit_wrapper(void) {
    return hsys_ntp_deinit() == HSYS_NTP_OK;
}

