

#include "app.h"

#include "hsys_wifi.h"
#include "hsys_logger.h"
#include "hsys_task.h"
#include "hsys_event.h"
#include "hsys_mutex.h"
#include "hsys_soft_timer.h"

#include "board.h"

#define __TAG__  "APP_WIFI"

#define APP_WIFI_EVENTS_READY_TO_START            (0x1 << 0)

static fp_app_wifi_on_event_t _on_event;

static hsys_mutex_handle_t _hsys_wifi_mutex_handle;
static hsys_timer_handle_t _periodic_timer;
static hsys_wifi_t _wifi;
static hsys_eventgroup_handle_t _app_wifi_event;
static bool _is_initialized = false;

uint8_t _retry_count;

static fp_wake_task_t _wake;
static void * _wake_context;

// static void _app_wifi_process(void * arg);
static void _on_config_event(app_config_event_t event, void * arg);
static void _timer_callback(void * arg);

#define LOCK_HSYS_WIFI() hsys_mutex_lock(_hsys_wifi_mutex_handle)
#define UNLOCK_HSYS_WIFI() hsys_mutex_unlock(_hsys_wifi_mutex_handle)

// void app_wifi_init(fp_app_wifi_on_event_t fp_app_wifi_on_event, event_table_t * event_table, fp_wake_task_t fp_wake, void * wake_context){
void app_wifi_init(const app_wifi_init_t * p_wifi_init){

    if(p_wifi_init->fp_app_wifi_on_event == NULL){
        LOG_MSG_ERROR("Critical Error!. app_wifi_init: fp_app_wifi_on_event is NULL");
        while(1);
    }
    _on_event = p_wifi_init->fp_app_wifi_on_event;

    if(p_wifi_init->app_init.event_table == NULL){
        LOG_MSG_ERROR("Critical Error!. app_wifi_init: event_table is NULL");
        while(1);
    }

    _hsys_wifi_mutex_handle = hsys_mutex_create();
    if(_hsys_wifi_mutex_handle == NULL){
        LOG_MSG_ERROR("Critical Error!. app_wifi_init: hsys_mutex_create failed");
        while (1);
    }

    if(NULL == p_wifi_init->app_init.fp_wake || NULL == p_wifi_init->app_init.wake_context){
        LOG_MSG_ERROR("Critical Error! : fp_wake is NULL");
        while (1);
    }

    _wake = p_wifi_init->app_init.fp_wake;
    _wake_context = p_wifi_init->app_init.wake_context;

    p_wifi_init->app_init.event_table->on_config_event = _on_config_event;    
    LOG_MSG_DEBUG("%ld", p_wifi_init->app_init.event_table);
    LOG_MSG_DEBUG("%ld", p_wifi_init->app_init.event_table->on_config_event);
    LOG_MSG_DEBUG("%ld", _on_config_event);

    _app_wifi_event = hsys_event_group_create();
    if(_app_wifi_event == NULL)
    {
        LOG_MSG_ERROR("Critical Error!. app_wifi_init: hsys_event_group_create failed");
        while (1);
    }
    
    _periodic_timer = hsys_timer_create("Periodic Timer", 15000, true, (void *)NULL, _timer_callback);
    hsys_start_timer(_periodic_timer);

    LOG_MSG_DEBUG("app_wifi_init : initialized");

    _is_initialized = true;
}

static void _on_config_event(app_config_event_t event, void * arg){

    LOG_MSG_DEBUG("on config event %d", (int)event);

    switch(event){        
        case APP_CONFIG_EVENT_LOADED:            
            if(_app_wifi_event){
                hsys_event_group_set_bits(_app_wifi_event, APP_WIFI_EVENTS_READY_TO_START);
            }
            break;
        default:
            break;
    }
    
    if(_wake){
        LOG_MSG_DEBUG("Wake From Config");
        _wake(_wake_context);
    }
}

void _on_hsys_wifi_event(hsys_wifi_event_t event, void * arg)
{
    static hsys_wifi_event_t event_prev = HSYS_WIFI_EVENT_SIZE;
    if(event_prev != event)
    {
        event_prev = event;
        if(_on_event)
        {
            _on_event((app_wifi_event_t)event, arg);
        }

        if(_wake){
            LOG_MSG_DEBUG("Wake From Hsys WiFi");
            _wake(_wake_context);
        }
        
        LOG_MSG_DEBUG("WiFi Event %d", (int)event);
    }

    // LOCK_HSYS_WIFI();
    switch(event)
    {
        case HSYS_WIFI_EVENT_STA_GOT_IP:
            _wifi.is_connected = true;
            _retry_count = 0;
            // LOG_MSG_DEBUG("Wifi connected");
        break;

        case HSYS_WIFI_EVENT_STA_DISCONNECTED:
            _wifi.is_connected = false;
            // LOG_MSG_DEBUG("Wifi disconnected");
        break;

        default:
        break;
    }
    // UNLOCK_HSYS_WIFI(); 
}

typedef enum 
{
    wifi_app_waiting_for_configs_to_load,
    wifi_app_load_config,
    wifi_app_init,
    wifi_app_connect, 
    wifi_app_reconnect,
    wifi_app_connecting,  
    wifi_app_monitoring,
}wifi_app_state_t;

void app_wifi_run(){

    if(!_is_initialized){
        return;
    }

    static wifi_app_state_t wifi_app_state = wifi_app_waiting_for_configs_to_load;
    static uint32_t event;
    static uint32_t ts_connect_rqst = board_millis();       
    hsys_wifi_init_t wifi_init;
    int32_t ret;
    
    bool need_one_iteration = true;
    while(need_one_iteration){
        need_one_iteration = false;

        LOG_MSG_DEBUG("Processing...");

        switch(wifi_app_state)
        {
            case wifi_app_waiting_for_configs_to_load:
            {
                // LOG_MSG_DEBUG("wifi_app_waiting_for_configs_to_load");
                event = hsys_event_group_wait_bits(_app_wifi_event, APP_WIFI_EVENTS_READY_TO_START, pdTRUE, pdFALSE, 0);
                if(APP_WIFI_EVENTS_READY_TO_START == event)
                {
                    wifi_app_state  = wifi_app_load_config;
                    need_one_iteration = true;
                }
            }
            break;

            case wifi_app_load_config:
            {
                LOG_MSG_DEBUG("Loading configuration for WIFI");         
                ret = app_config_get_wifi_init(&wifi_init, 2000);
                if(ret == ERROR_OK){
                    wifi_app_state = wifi_app_init;
                    need_one_iteration = true;
                }
                else{
                    LOG_MSG_ERROR("Critical Error!. get wifi_init failed");           
                }
            }     
            break;

            case wifi_app_init:
            {            
                LOG_MSG_DEBUG("HS Wifi Initializing");
                ret = hsys_wifi_init(wifi_init, &_wifi, _on_hsys_wifi_event);    
                if(ret == ERROR_OK)
                {
                    wifi_app_state = wifi_app_connect;
                    need_one_iteration = true;
                }
            }
            break;

            case wifi_app_connect:
            {
                hsys_wifi_connect();
                LOG_MSG_DEBUG("Connecting to WiFi");
                ts_connect_rqst = board_millis();
                wifi_app_state = wifi_app_connecting;
            } 
            break;
            
            case wifi_app_reconnect:
            {
                hsys_wifi_reconnect_station();
                ts_connect_rqst = board_millis();
                wifi_app_state = wifi_app_connecting;
                _retry_count++;
                
                if(_retry_count > USER_MAX_NO_WIFI_CONNECT_RETRY_COUNT)
                {
                    LOG_MSG_DEBUG("No Available Signal, Retry count exceeded");
                    _retry_count = 0;
                    _on_event(APP_WIFI_EVENT_NO_AVAILABLE_SIGNAL, NULL);
                }
            }
            break;

            case wifi_app_connecting:
            {
                if(_wifi.is_connected)
                {
                    wifi_app_state = wifi_app_monitoring;
                    LOG_MSG_DEBUG("Connected to WiFi, Monitoring");
                }
                else if(board_millis() - ts_connect_rqst >= 60000)
                {
                    wifi_app_state = wifi_app_reconnect;
                    LOG_MSG_DEBUG("Connecting to WiFi, Timed out, reconnecting");
                    need_one_iteration = true;
                }
            }
            break;

            case wifi_app_monitoring:
            {
                // LOCK_HSYS_WIFI();
                if(!_wifi.is_connected)
                {
                    // UNLOCK_HSYS_WIFI();
                    LOG_MSG_DEBUG("Reconnecting to WiFi");   
                    wifi_app_state = wifi_app_reconnect;
                    need_one_iteration = true;
                }                
                // UNLOCK_HSYS_WIFI();

                int8_t rssi;
                hsys_wifi_get_rssi(&rssi);
                _wifi.rssi = (int8_t)(_wifi.rssi*0.5 + rssi*0.5);

                static uint32_t ts_rssi_event;
                if((board_millis() - ts_rssi_event) >= 30000)
                {
                    ts_rssi_event = board_millis();                    
                    _on_event((app_wifi_event_t)HSYS_WIFI_EVENT_STA_RSSI_CHANGED, (void *)(&_wifi.rssi));
                    ts_rssi_event = millis();
                    LOG_MSG_DEBUG("RSSI Changed: %d", _wifi.rssi);
                }
            }
            break;

            default:
            break;
        }
    }
}

void _timer_callback(void * arg)
{    
    if(_wake){
        // LOG_MSG_DEBUG("Wake From Timer");
        _wake(_wake_context);
    }
}