
#include <stdint.h>
#include <stdbool.h>

#include "ESP32Ping.h"  // Include the Ping library

#include "hsys_logger.h"

#include "hsys_task.h"
#include "hsys_event.h"
#include "hsys_queue.h"
#include "hsys_mutex.h"
#include "hsys_soft_timer.h"

#include "board.h"

#include "app.h"

#define __TAG__  "APP_INT "

#define INTMON_EVENT_WIFI_CONNECTED               (0x1 << 0)
#define INTMON_EVENT_WIFI_DISCONNECTED            (0x1 << 1)

// IP to Ping (Google's DNS server)
const char* host = "8.8.8.8";

// static device_t * _device;
static bool _is_initialized = false;
static hsys_eventgroup_handle_t _app_int_events;
static hsys_timer_handle_t _periodic_timer;

static bool _is_wifi_connected = false;

static fp_wake_task_t _wake;
static void * _wake_context;

static void _timer_callback(void * arg);
static void _on_wifi_event(app_wifi_event_t event, void * arg);

static fp_app_internet_on_event_t _on_event;
static bool _is_ping_timeout = false;

static void app_processing();

static void _on_wifi_event(app_wifi_event_t event, void * arg){

    switch(event)
    {
        case HSYS_WIFI_EVENT_STA_GOT_IP:
            _is_wifi_connected = true;
            hsys_event_group_set_bits(_app_int_events, INTMON_EVENT_WIFI_CONNECTED);
            LOG_MSG_DEBUG("Internet Monitor WiFI Ready");
        break;

        case HSYS_WIFI_EVENT_STA_DISCONNECTED:
            _is_wifi_connected = false;
            hsys_event_group_set_bits(_app_int_events, INTMON_EVENT_WIFI_DISCONNECTED);
            LOG_MSG_DEBUG("Internet Monitor WiFI disconnected");
        break;

        case HSYS_WIFI_EVENT_STA_RSSI_CHANGED:
        break;

        default:
        break;
    }

    if(_wake)
    {
        LOG_MSG_DEBUG("Wake Task");
        _wake(_wake_context);
    }
}

void app_internet_init(const app_internet_init_t * p_internet_init){
// void app_internet_init(fp_app_internet_on_event_t fp_app_internet_on_event, event_table_t * event_table, fp_wake_task_t fp_wake, void * wake_context){
    
    if(NULL == p_internet_init->fp_app_internet_on_event){
        LOG_MSG_ERROR("Critical Error!. Internet Monitor Null pointer reference, please check.., Critical Error");
        while (1);
    }
    _on_event = p_internet_init->fp_app_internet_on_event;

    if(p_internet_init->app_init.event_table == NULL){
        LOG_MSG_ERROR("WIFI Null pointer reference, please check.., Critical Error");
        while (1);        
    }

    _app_int_events = hsys_event_group_create();

    if(NULL == p_internet_init->app_init.fp_wake || NULL == p_internet_init->app_init.wake_context){
        LOG_MSG_ERROR("Critical Error! : fp_wake is NULL");
        while (1);
    }

    _wake = p_internet_init->app_init.fp_wake;
    _wake_context = p_internet_init->app_init.wake_context;

    // _app_main_task_handle = hsys_task_create(
    //     _app_main_task,  // Task function
    //     "Internet Monitor Task",         // Task name
    //     4*1024,              // Stack size
    //     NULL,                // Parameters
    //     priority                    // Priority
    // );

    _periodic_timer = hsys_timer_create("Periodic Timer", 30000, true, (void *)NULL, _timer_callback);
    hsys_start_timer(_periodic_timer);
    
    p_internet_init->app_init.event_table->on_wifi_event = _on_wifi_event;  
    
    _is_initialized = true;
    LOG_MSG_DEBUG("Internet Monitor initialized.");
}

enum app_state_t
{
    APP_WAIT_FOR_READY,
    APP_PROCESSING,
};

app_state_t state = APP_PROCESSING;

app_state_t wait_for_ready(app_state_t state)
{
    const uint32_t wait_events = (INTMON_EVENT_WIFI_CONNECTED);
    static uint32_t events;
    events = hsys_event_group_wait_bits(_app_int_events, wait_events, pdTRUE, pdFALSE, 0);

    if(events == wait_events) 
    {
        LOG_MSG_DEBUG("State : Ready --> Monitoring");        
        app_processing();
        state = APP_PROCESSING;
    }

    return state;
}

static void app_processing()
{
    static uint32_t internet_status = -1;
    if(_is_wifi_connected && _is_ping_timeout)
    {
        _is_ping_timeout = false;
        bool is_pinged = Ping.ping(host);
        // if(is_pinged)
        // {
        //     LOG_MSG_DEBUG("Pinged Success");
        // }
        // else 
        // {
        //     LOG_MSG_DEBUG("Pinged Failed");
        // }

        if(is_pinged & (internet_status != APP_INTERNET_EVENT_CONNECTED))
        {
            LOG_MSG_DEBUG("Internet Connected");

            // configTime(19800, 0, "pool.ntp.org", "time.nist.gov"); // Set NTP
            // while (time(nullptr) < 100000) {
            //     delay(100);
            // }

            // // Print the current time
            // time_t now = time(nullptr);
            // struct tm timeinfo;
            // localtime_r(&now, &timeinfo); // thread-safe version for ESP32

            // char buf[64];
            // // 2025-05-24T19:59:21+05:30
            // strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", &timeinfo);            

            // LOG_MSG_DEBUG("NTP Time Set: %s", buf);

            if(_on_event)
            {
                _on_event(APP_INTERNET_EVENT_CONNECTED, NULL);    
            }            
            internet_status = APP_INTERNET_EVENT_CONNECTED;
        }
        else if(!is_pinged & (internet_status != APP_INTERNET_EVENT_DISCONNECTED))
        {
            LOG_MSG_DEBUG("Internet Disconnected");
            if(_on_event)
            {
                _on_event(APP_INTERNET_EVENT_DISCONNECTED, NULL);
            }
            internet_status = APP_INTERNET_EVENT_DISCONNECTED;
        }
    }
}

void app_internet_run()
{
    if(!_is_initialized)
    {
        return;
    }

    switch(state)
    {
        // case APP_WAIT_FOR_READY:
        //     LOG_MSG_DEBUG("Wait For Ready");
        //     state = wait_for_ready(state);
        // break;

        case APP_PROCESSING:
        default:
            LOG_MSG_DEBUG("Processing...");
            app_processing();
        break;
    }
}

void _timer_callback(void * arg)
{
    if(_wake)
    {
        // LOG_MSG_DEBUG("Wake From Timer");
        _is_ping_timeout = true;
        _wake(_wake_context);
    }
}
