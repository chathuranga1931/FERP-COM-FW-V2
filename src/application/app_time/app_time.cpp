    

#include "stdint.h"
#include "stdbool.h"

#include "hsys_event.h"
#include "hsys_soft_timer.h"
#include "hsys_logger.h"

#include "utils/utils.hpp"

#include "app.h"

#define __TAG__  "APP_TMAN"

#define APP_TIMEMAN_EVENTS_FILESYSTEM_READY        (0x1 << 0)
#define APP_TIMEMAN_EVENTS_INTERNET_CONNECTED      (0x1 << 1)
#define APP_TIMEMAN_EVENTS_BACKUP_TIME             (0x1 << 2)


// Month names in flash
const static char monthNames_P[] = "JanFebMarAprMayJunJulAugSepOctNovDec";
// Day of the week names in flash
const static char dayNames_P[] = "SunMonTueWedThuFriSat";

static hsys_eventgroup_handle_t _app_timeman_events;
static fp_wake_task_t _wake;
static void * _wake_context;
static bool _is_initialized = false;
static fp_app_timeman_on_event_t _on_event;
static hsys_timer_handle_t _periodic_timer;   
static char content[256] = {0}; 

static const timeman_configs_t * _p_timeman_configs = NULL;

static void on_config_event(app_config_event_t event, void * arg);
static void on_internet_event(app_internet_event_t event, void * arg);
static void _timer_callback(void * arg);

int32_t app_timeman_init(const timeman_init_t * p_timeman_init){

    int32_t ret = ERROR_OK;

    if(p_timeman_init == NULL){
        LOG_MSG_ERROR("Critical Error!. Internet Monitor Null pointer reference, please check.., Critical Error");
        while (1);
    }
    _on_event = p_timeman_init->fp_app_timeman_on_event;

    if(p_timeman_init->app_init.event_table == NULL){
        LOG_MSG_ERROR("WIFI Null pointer reference, please check.., Critical Error");
        while (1);        
    }

    _app_timeman_events = hsys_event_group_create();


    if(NULL == p_timeman_init->app_init.fp_wake || NULL == p_timeman_init->app_init.wake_context){
        LOG_MSG_ERROR("Critical Error! : fp_wake is NULL");
        while (1);
    }

    if(NULL == p_timeman_init->p_configs){
        LOG_MSG_ERROR("Critical Error! : p_configs is NULL");
        while (1);
    }

    _wake = p_timeman_init->app_init.fp_wake;
    _wake_context = p_timeman_init->app_init.wake_context;
    _p_timeman_configs = p_timeman_init->p_configs;

    p_timeman_init->app_init.event_table->on_config_event = on_config_event;
    p_timeman_init->app_init.event_table->on_internet_event = on_internet_event;    
    _periodic_timer = hsys_timer_create("Periodic Timer", 300000, true, (void *)NULL, _timer_callback);

    _is_initialized = true;
    LOG_MSG_DEBUG("Timemanager : initialized");

    return ret;
}

void on_internet_event(app_internet_event_t event, void * arg){

    switch(event)
    {
        case APP_INTERNET_EVENT_CONNECTED:
            LOG_MSG_DEBUG("Internet connected");
            hsys_event_group_set_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_INTERNET_CONNECTED);
        break;

        default:
        break;
    }

    if(_wake)
    {
        LOG_MSG_DEBUG("Wake Task from Internet Event");
        _wake(_wake_context);
    }
}

void on_config_event(app_config_event_t event, void * arg){

    switch(event)
    {
        case APP_CONFIG_EVENT_LOADED:
            LOG_MSG_DEBUG("Config loaded");
            hsys_event_group_set_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_FILESYSTEM_READY);
        break;

        default:
        break;
    }

    if(_wake)
    {
        LOG_MSG_DEBUG("Wake Task from Config Event");
        _wake(_wake_context);
    }
}

typedef enum {
    TIMEMAN_STATE_WAITING_FOR_FILESYSTEM,
    TIMEMAN_STATE_LOAD_FROM_BACKUP_FILE,
    TIMEMAN_STATE_FAILED_TO_LOAD_FROM_BACKUP_FILE,
    TIMEMAN_STATE_SUCCESS_LOAD_FROM_BACKUP_FILE,

    TIMEMAN_STATE_LOAD_FROM_RTC,
    TIMEMAN_STATE_FAILED_LOAD_FROM_RTC,
    TIMEMAN_STATE_SUCCESS_LOAD_FROM_RTC,
    
    TIMEMAN_STATE_WAITING_FOR_INTERNET,
    TIMEMAN_STATE_SYNC_FROM_NTP,
    TIMEMAN_STATE_FAILED_TO_SYNC_FROM_NTP,
    TIMEMAN_STATE_SUCCESS_SYNC_FROM_NTP,

    TIMEMAN_STATE_UPDATE_RTC,
    TIMEMAN_STATE_UPDATE_BACKUP_FILE,

    TIMEMAN_STATE_READY,
} timeman_state_t;

bool timeman_update_backup_time(time_t time){

    JsonDocument root;

    memset(content, 0, sizeof(content)); // Clear the content buffer
    root["time"] = time;
    serializeJson(root, content, sizeof(content));
    size_t content_size = strlen(content);

    file_operation_config_t file_config;
    file_config.filepath = _p_timeman_configs->local_backup_filepath;
    file_config.content = content;
    file_config.content_size = &content_size;
    file_config.timeout_ms = 1000;
    sprintf(file_config.mode, "w"); // Open file in write mode

    LOG_MSG_DEBUG("Writing to backup file: %s", file_config.filepath);

    bool status = _p_timeman_configs->spiffs->fp_write(&file_config);
    if(!status){
        LOG_MSG_ERROR("Backup file write failed");        
    }

    return status;
}

bool timeman_read_backup_time(time_t * time)
{
    void * file_handler; 
    bool status = false;
    size_t content_size = sizeof(content) - 1; // Reserve space for null terminator
    memset(content, 0, sizeof(content)); // Clear the content buffer

    file_operation_config_t file_config;
    file_config.filepath = _p_timeman_configs->local_backup_filepath;
    file_config.content = content;
    file_config.content_size = &content_size;
    file_config.timeout_ms = 1000;
    sprintf(file_config.mode, "r"); // Open for reading and writing
    
    status = _p_timeman_configs->spiffs->fp_read(&file_config);
    if(!status)
    {
        LOG_MSG_ERROR("Failed to read backup file");
        return status;
    }

    LOG_MSG_DEBUG("Time: %s", content);

    JsonDocument root;
    deserializeJson(root, content, DeserializationOption::NestingLimit(20));

    if(root.containsKey("time"))
    {
        *time = root["time"].as<long>();
    }
    else
    {
        LOG_MSG_ERROR("No time found in backup file");
        status = false; // Indicate failure
    }

    return status;
}

void timeman_run(void)
{
    if(!_is_initialized)
    {
        return;
    }

    static uint32_t events = 0;
    static uint32_t last_events = 0;
    static timeman_state_t state = TIMEMAN_STATE_WAITING_FOR_FILESYSTEM;
    static time_t time_ntp;
    static time_t time_rtc; 
    static time_t last_working_time;   
    static bool status;

    LOG_MSG_DEBUG("Time Manager : %d", state);

    bool is_loop_once = true;    
    while(is_loop_once)
    {
        is_loop_once = false;

        switch(state)
        {
            case TIMEMAN_STATE_WAITING_FOR_FILESYSTEM:
            {    
                events = hsys_event_group_wait_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_FILESYSTEM_READY, false, false, 0);
                if(IS_EVENT(events, APP_TIMEMAN_EVENTS_FILESYSTEM_READY))
                {
                    hsys_event_group_clear_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_FILESYSTEM_READY);
                    LOG_MSG_DEBUG("Filesystem is ready");
                    state = TIMEMAN_STATE_LOAD_FROM_BACKUP_FILE;
                    is_loop_once = true; // Loop again to process the next state
                }
            }
            break;

            case TIMEMAN_STATE_LOAD_FROM_BACKUP_FILE:
            {
                status = timeman_read_backup_time(&last_working_time);
                if(!status){
                    LOG_MSG_ERROR("Failed to read time from backup file");
                    state = TIMEMAN_STATE_FAILED_TO_LOAD_FROM_BACKUP_FILE;
                    is_loop_once = true; // Loop again to process the next state
                    break;
                }

                LOG_MSG_DEBUG("Last working time loaded from backup file: %ld", last_working_time);
                _on_event(APP_TIMEMAN_READY, &last_working_time);
                
                state = TIMEMAN_STATE_SUCCESS_LOAD_FROM_BACKUP_FILE;
                is_loop_once = true; // Loop again to process the next state         
            }
            break;

            case TIMEMAN_STATE_FAILED_TO_LOAD_FROM_BACKUP_FILE:
            {
                state = TIMEMAN_STATE_LOAD_FROM_RTC;
                LOG_MSG_ERROR("Failed to load time from backup file, trying to load from RTC");
                is_loop_once = true; // Loop again to process the next state
            }
            break;

            case TIMEMAN_STATE_SUCCESS_LOAD_FROM_BACKUP_FILE:
            {
                LOG_MSG_DEBUG("Successfully loaded time from backup file, waiting for RTC or NTP sync");
                state = TIMEMAN_STATE_LOAD_FROM_RTC;
                is_loop_once = true; // Loop again to process the next state
            }
            break;

            case TIMEMAN_STATE_LOAD_FROM_RTC:
            {
                status = _p_timeman_configs->rtc->fp_rtc_read_time(&time_rtc);
                if(!status){
                    LOG_MSG_ERROR("Failed to get time from RTC");
                    state = TIMEMAN_STATE_FAILED_LOAD_FROM_RTC;
                    is_loop_once = true; // Loop again to process the next state
                    break;
                }

                timeman_update_backup_time(time_rtc);
                
                LOG_MSG_DEBUG("RTC: %ld", time_rtc);
                _on_event(APP_TIMEMAN_READY, &time_rtc);

                state = TIMEMAN_STATE_WAITING_FOR_INTERNET;
                is_loop_once = true; // Loop again to process the next state
            }
            break;

            case TIMEMAN_STATE_FAILED_LOAD_FROM_RTC:
            {
                LOG_MSG_ERROR("Failed to load time from RTC, waiting for internet");
                state = TIMEMAN_STATE_WAITING_FOR_INTERNET;
                is_loop_once = true; // Loop again to process the next state
            }         
            break;   

            case TIMEMAN_STATE_WAITING_FOR_INTERNET:
            {
                events = hsys_event_group_wait_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_INTERNET_CONNECTED, false, false, 0);
                if(IS_EVENT(events, APP_TIMEMAN_EVENTS_INTERNET_CONNECTED))
                {
                    hsys_event_group_clear_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_INTERNET_CONNECTED);
                    LOG_MSG_DEBUG("Internet is connected");
                    state = TIMEMAN_STATE_SYNC_FROM_NTP;
                    is_loop_once = true; // Loop again to process the next state
                }
            }
            break;

            case TIMEMAN_STATE_SYNC_FROM_NTP:
            {
                bool status = _p_timeman_configs->ntp->fp_hsys_ntp_init_default();
                // TODO start timer to retry NTP sync if it fails
                if(!status){
                    LOG_MSG_ERROR("Failed to initialize NTP");
                    state = TIMEMAN_STATE_FAILED_TO_SYNC_FROM_NTP;
                    break;
                }

                status = _p_timeman_configs->ntp->fp_hsys_ntp_sync_now();
                if(!status){
                    LOG_MSG_ERROR("Failed to sync time from NTP");
                    state = TIMEMAN_STATE_FAILED_TO_SYNC_FROM_NTP;
                    break;
                }

                status = _p_timeman_configs->ntp->fp_hsys_ntp_get_epochtime(&time_ntp);
                if(!status){
                    LOG_MSG_ERROR("Failed to get time from NTP");
                    state = TIMEMAN_STATE_FAILED_TO_SYNC_FROM_NTP;
                    break;
                }

                status = _p_timeman_configs->ntp->fp_hsys_ntp_deinit();
                if(!status){
                    LOG_MSG_ERROR("Failed to deinitialize NTP");
                }
                
                LOG_MSG_DEBUG("NTP: %ld", time_ntp);
                _on_event(APP_TIMEMAN_READY, &time_ntp);
                state = TIMEMAN_STATE_SUCCESS_SYNC_FROM_NTP;               
                
            }
            break;
 
            case TIMEMAN_STATE_FAILED_TO_SYNC_FROM_NTP:
            {
                LOG_MSG_ERROR("Failed to sync time from NTP, waiting for RTC update");
                state = TIMEMAN_STATE_UPDATE_RTC;
                is_loop_once = true; // Loop again to process the next state
            }
            break;

            case TIMEMAN_STATE_SUCCESS_SYNC_FROM_NTP:
            {
                LOG_MSG_DEBUG("Successfully synced time from NTP, updating RTC and backup file");
                state = TIMEMAN_STATE_UPDATE_RTC;
                is_loop_once = true; // Loop again to process the next state
            }
            break;

            case TIMEMAN_STATE_UPDATE_RTC:
            {
                _p_timeman_configs->rtc->fp_rtc_set_time(time_ntp);
                if(_p_timeman_configs->rtc->fp_rtc_read_time(&time_rtc)){
                    LOG_MSG_DEBUG("RTC updated successfully: %ld", time_rtc);
                }
                else{
                    LOG_MSG_ERROR("Failed to update RTC");
                }

                state = TIMEMAN_STATE_UPDATE_BACKUP_FILE;
                is_loop_once = true; // Loop again to process the next state
            }
            break;

            case TIMEMAN_STATE_UPDATE_BACKUP_FILE:
            {
                void * file_handler;
                status = timeman_update_backup_time(time_ntp);
                if(!status){
                    LOG_MSG_ERROR("Failed to update backup file");
                    state = TIMEMAN_STATE_READY; // Reset to ready state
                }

                hsys_start_timer(_periodic_timer);
                state = TIMEMAN_STATE_READY;
            }
            break;

            case TIMEMAN_STATE_READY:
                events = hsys_event_group_wait_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_BACKUP_TIME, false, false, 0);
                if(IS_EVENT(events, APP_TIMEMAN_EVENTS_BACKUP_TIME))
                {
                    hsys_event_group_clear_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_BACKUP_TIME);
                    LOG_MSG_DEBUG("Backup time event received");

                    status = timeman_update_backup_time(time_ntp);
                    if(!status){
                        LOG_MSG_ERROR("Failed to update backup time");
                    }
                    else{
                        LOG_MSG_DEBUG("Backup time updated successfully");
                    }
                }
            break;

            default:
            {
                LOG_MSG_ERROR("Unknown state: %d", state);
                state = TIMEMAN_STATE_READY; // Reset to ready state
            }
            break;
        }
    }
}


void _timer_callback(void * arg)
{
    if(_wake)
    {
        LOG_MSG_DEBUG("Wake From Timer");
        hsys_event_group_set_bits(_app_timeman_events, APP_TIMEMAN_EVENTS_BACKUP_TIME);
        _wake(_wake_context);
    }
}

