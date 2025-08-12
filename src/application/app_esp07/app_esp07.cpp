

#include "app.h"

#include "hsys_logger.h"
#include "hsys_task.h"
#include "hsys_event.h"
#include "hsys_soft_timer.h"

#include "utils/utils.hpp"

#include "board.h"

#include "esp07/com_esp07.h"
#include "esp07/cmd_esp07.h"
#include "esp07/serial_flasher/serial_flasher.h"

#define __TAG__  "APP_ESP7"

typedef enum{
    esp07_state_wait_for_config_ready,
    esp07_waiting_for_reboot,
    esp07_wait_for_fw_update,
    esp07_running,
}esp07_state_t;

#define APP_ESP07_EVENT_CONFIG_LOADED                   (0x1 << 0)   

#define ESP07_RESET_TIMEOUT             500

static fp_app_esp07_on_event_t _on_event;
static hsys_task_handle_t _app_task_handle;
static hsys_eventgroup_handle_t _app_event;
static hsys_timer_handle_t _periodic_timer;
static bool _is_initialized = false;

static esp07_state_t esp07_state = esp07_state_wait_for_config_ready;
unsigned long ts_esp07_reset = 0;

static fp_wake_task_t _wake;
static void * _wake_context;

static void _on_config_event(app_config_event_t event, void * arg);
static void _fuel_event_display_01(display_type_t type, uint8_t *data);
static void _fuel_event_display_02(display_type_t type, uint8_t *data);
static void _timer_callback(void * arg);

void app_esp07_init(const app_esp07_init_t * p_esp07_init){

    if(p_esp07_init->fp_app_esp07_on_event == NULL){
        LOG_MSG_ERROR("Critical Error!. app_cloud_init: fp_app_cloud_on_event is NULL");
        while(1);
    }
    _on_event = p_esp07_init->fp_app_esp07_on_event;

    if(p_esp07_init->app_init.event_table == NULL){
        LOG_MSG_ERROR("Critical Error!. app_wifi_init: event_table is NULL");
        while(1);
    }

    if(NULL == p_esp07_init->app_init.fp_wake || NULL == p_esp07_init->app_init.wake_context){
        LOG_MSG_ERROR("Critical Error! : fp_wake is NULL");
        while (1);
    }

    _wake = p_esp07_init->app_init.fp_wake;
    _wake_context = p_esp07_init->app_init.wake_context;  

    _app_event = hsys_event_group_create();
    
    p_esp07_init->app_init.event_table->on_config_event = _on_config_event;
    
    _periodic_timer = hsys_timer_create("Periodic Timer", 15000, true, (void *)NULL, _timer_callback);

    LOG_MSG_DEBUG("app_esp07_init : initialized");
    _is_initialized = true;
}

static void _on_config_event(app_config_event_t event, void * arg){

    if(APP_CONFIG_EVENT_LOADED == event){
        hsys_event_group_set_bits(_app_event, APP_ESP07_EVENT_CONFIG_LOADED);
        
        if(_wake){
            LOG_MSG_DEBUG("Wake From Config");
            _wake(_wake_context);
        }
    }    
}

void app_esp07_run(void){

    // LOG_MSG_DEBUG("app_esp07_run %d", (int)esp07_state);

    if(!_is_initialized){
        return;
    }

    static uint32_t wait_events;
    static uint32_t events;
    switch(esp07_state){

        case esp07_state_wait_for_config_ready:
        {
            wait_events = APP_ESP07_EVENT_CONFIG_LOADED;
            events = hsys_event_group_wait_bits(_app_event, wait_events, pdFALSE, pdFALSE, 0);
            if(IS_EVENT(events, APP_ESP07_EVENT_CONFIG_LOADED)){
                
                hsys_event_group_clear_bits(_app_event, APP_ESP07_EVENT_CONFIG_LOADED);
                
                display_type_t dt;
                int32_t ret = app_config_get_display_type((uint32_t *)(&dt), 3000);
                
                if(ret != ESP_OK){
                    LOG_MSG_ERROR("Failed to get display type, ret = %d", ret);
                }
                
                init_comms_esp07(_fuel_event_display_01, _fuel_event_display_02, dt);    
                gpio_set_reset_esp07(false);
                
                esp07_state = esp07_waiting_for_reboot;
                ts_esp07_reset = millis();
                
                hsys_start_timer(_periodic_timer);
            }
        }
        break;

        case esp07_waiting_for_reboot:
        {
            if((millis() - ts_esp07_reset) > ESP07_RESET_TIMEOUT){
                display_type_t dt;
                int32_t ret = app_config_get_display_type((uint32_t *)(&dt), 3000);
                if(ret != ESP_OK){
                    LOG_MSG_ERROR("Failed to get display type, ret = %d", ret);
                }
                esp07_set_display_type(dt);
                start_serial_flash(false);
            
                char esp07_version[SIZE_OF_ESP07_FW_VERSION] = {0};
                esp07_get_fw_version((char *)(esp07_version));

                LOG_MSG_DEBUG("ESP07 Firmware Version: %s", esp07_version);
                _on_event(APP_ESP07_EVENT_FW_VERSION_LOADED, (void *)esp07_version);
                // publish esp07 firmware version
            
                esp07_get_fw_name();
                esp07_get_fw_timedate();
                
                esp07_set_display_type(dt);

                esp07_state = esp07_running;

                hsys_stop_timer(_periodic_timer);
                LOG_MSG_DEBUG("ESP07 is running");
            }
        }
        break;

        case esp07_wait_for_fw_update:
        break;

        case esp07_running:
        break;

        default:
        break;
    }

    // LOG_MSG_DEBUG("app_esp07_run : Completed");
}

static void _fuel_event_display_01(display_type_t type, uint8_t *data){
    
    static app_esp07_display_data_t display_1_data = {0};
    display_1_data.type = type;

    switch (type){
		case DIS_CHINESE_8_DIGIT:
            if(NULL != data){
                const chn_8_digit_t *dis = (chn_8_digit_t *)data;
                display_1_data.data.flags.start_stop = dis->flags.start_stop;
                display_1_data.data.errors = dis->errors;
                display_1_data.data.unit_price = dis->unit_price;
                display_1_data.data.total_price = dis->total_price;
                display_1_data.data.volume_l = dis->volume_l;
            }
		break;
		case DIS_CENSTAR_7_DIGIT:
            if(NULL != data){
                const cens_7_digit_t *dis = (cens_7_digit_t *)data;
                display_1_data.data.errors = dis->errors;
                display_1_data.data.unit_price = dis->unit_price;
                display_1_data.data.total_price = dis->total_price;
                display_1_data.data.volume_l = dis->volume_l;
            }
		break;
		case DIS_WAYNE_6_DIGIT:
            if(NULL != data){
                const wyn_6_digit_t *dis = (wyn_6_digit_t *)data;
                display_1_data.data.errors = dis->errors;
                display_1_data.data.unit_price = dis->unit_price;
                display_1_data.data.total_price = dis->total_price;
                display_1_data.data.volume_l = dis->volume_l;
            }
		break;
		case DIS_CENSTAR_6_DIGIT:
            if(NULL != data){
                const cens_6_digit_t *dis = (cens_6_digit_t *)data;
                display_1_data.data.errors = dis->errors;
                display_1_data.data.unit_price = dis->unit_price;
                display_1_data.data.total_price = dis->total_price;
                display_1_data.data.volume_l = dis->volume_l;
            }
		break;
		case DIS_SANKI_6_DIGIT:
            if(NULL != data){
                const sanki_6_digit_t *dis = (sanki_6_digit_t *)data;
                display_1_data.data.errors = dis->errors;
                display_1_data.data.unit_price = dis->unit_price;
                display_1_data.data.total_price = dis->total_price;
                display_1_data.data.volume_l = dis->volume_l;
            }
		break;
		default:
            return;
			break;
    }  
    
    if(NULL != _on_event){
        // LOG_MSG_DEBUG("Display 1 Data Ready");
        _on_event(APP_ESP07_EVENT_DISPLAY1_DATA_READY, (void *)&display_1_data);
    }
}

static void _fuel_event_display_02(display_type_t type, uint8_t *data){

    static app_esp07_display_data_t display_2_data = {0};
    display_2_data.type = type;

    switch (type){
		case DIS_CHINESE_8_DIGIT:
            if(NULL != data){
                const chn_8_digit_t *dis = (chn_8_digit_t *)data;
                display_2_data.data.flags.start_stop = dis->flags.start_stop;
                display_2_data.data.errors = dis->errors;
                display_2_data.data.unit_price = dis->unit_price;
                display_2_data.data.total_price = dis->total_price;
                display_2_data.data.volume_l = dis->volume_l;
            }
		break;
		case DIS_CENSTAR_7_DIGIT:
            if(NULL != data){
                const cens_7_digit_t *dis = (cens_7_digit_t *)data;
                display_2_data.data.errors = dis->errors;
                display_2_data.data.unit_price = dis->unit_price;
                display_2_data.data.total_price = dis->total_price;
                display_2_data.data.volume_l = dis->volume_l;
            }
		break;
		case DIS_WAYNE_6_DIGIT:
            if(NULL != data){
                const wyn_6_digit_t *dis = (wyn_6_digit_t *)data;
                display_2_data.data.errors = dis->errors;
                display_2_data.data.unit_price = dis->unit_price;
                display_2_data.data.total_price = dis->total_price;
                display_2_data.data.volume_l = dis->volume_l;
            }
		break;
		case DIS_CENSTAR_6_DIGIT:
            if(NULL != data){
                const cens_6_digit_t *dis = (cens_6_digit_t *)data;
                display_2_data.data.errors = dis->errors;
                display_2_data.data.unit_price = dis->unit_price;
                display_2_data.data.total_price = dis->total_price;
                display_2_data.data.volume_l = dis->volume_l;
            }
		break;
		case DIS_SANKI_6_DIGIT:
            if(NULL != data){
                const sanki_6_digit_t *dis = (sanki_6_digit_t *)data;
                display_2_data.data.errors = dis->errors;
                display_2_data.data.unit_price = dis->unit_price;
                display_2_data.data.total_price = dis->total_price;
                display_2_data.data.volume_l = dis->volume_l;
            }
		break;
		default:
            return;
			break;
    }
    
    if(NULL != _on_event){
        // LOG_MSG_DEBUG("Display 2 Data Ready");
        _on_event(APP_ESP07_EVENT_DISPLAY2_DATA_READY, (void *)&display_2_data);
    }
}

void _timer_callback(void * arg)
{    
    if(_wake){
        // LOG_MSG_DEBUG("Wake From Timer");
        _wake(_wake_context);
    }
}
