
#include "app.h"

#include "hsys_logger.h"
#include "hsys_event.h"

#include "utils/utils.hpp"

#define __TAG__  "APP_RTXM"

#define APP_RETXMIT_EVENT_CONFIG_READY          (0x1 << 0)
#define APP_RETXMIT_EVENT_SD_CARD_READY         (0x1 << 1)
#define APP_RETXMIT_EVENT_PUMP_EVENT_FAILED     (0x1 << 2)

static bool _is_initialized = false;
static fp_app_retransmission_on_event_t _on_event;

static hsys_eventgroup_handle_t _app_event;

static fp_wake_task_t _wake;
static void * _wake_context;

static void _on_cloud_event(app_cloud_event_t event, void * arg);

void app_retransmit_init(const app_retransmit_init_t * p_retransmit_init){

    if(p_retransmit_init->fp_app_retransmission_on_event == NULL){
        LOG_MSG_ERROR("Critical Error! : button default");
        while (1);
    }

    if(NULL == p_retransmit_init->app_init.fp_wake || NULL == p_retransmit_init->app_init.wake_context){
        LOG_MSG_ERROR("Critical Error! : fp_wake is NULL");
        while (1);
    }

    _on_event = p_retransmit_init->fp_app_retransmission_on_event;
    
    
    _wake = p_retransmit_init->app_init.fp_wake;
    _wake_context = p_retransmit_init->app_init.wake_context;
    
    _app_event = hsys_event_group_create();
    p_retransmit_init->app_init.event_table->on_cloud_event = _on_cloud_event;

    _is_initialized = true;

    LOG_MSG_DEBUG("app_retransmit_init : initialized");
}

static void _on_cloud_event(app_cloud_event_t event, void * arg){
    
    switch(event)
    {
        case APP_CLOUD_EVNT_FUEL_PUMPED_FAILED:
            LOG_MSG_DEBUG("Retransmission started");
            hsys_event_group_set_bits(_app_event, APP_RETXMIT_EVENT_PUMP_EVENT_FAILED);
        break;

        default:
            LOG_MSG_DEBUG("Unhandled retransmission event: %d", (int)event);
        break;
    }
    
    if(_wake){
        _wake(_wake_context);
    }
}

typedef enum {
    APP_RETXMIT_STATE_WAITING = 0,
    APP_RETXMIT_STATE_RUNNING,
} app_retransmit_state_t;

void app_retransmit_run(){

    if(!_is_initialized)
    {
        return;
    }

    static app_retransmit_state_t rtx_state = APP_RETXMIT_STATE_WAITING;
    static uint32_t events;

    switch(rtx_state)
    {
        case APP_RETXMIT_STATE_WAITING:
            LOG_MSG_DEBUG("Retransmission waiting for event");
            rtx_state = APP_RETXMIT_STATE_RUNNING;
        break;

        case APP_RETXMIT_STATE_RUNNING:
        {
            events = hsys_event_group_wait_bits(_app_event, 
                APP_RETXMIT_EVENT_PUMP_EVENT_FAILED,
                pdFALSE, pdFALSE, 0);
            if(IS_EVENT(events, APP_RETXMIT_EVENT_PUMP_EVENT_FAILED))
            {
                hsys_event_group_clear_bits(_app_event, APP_RETXMIT_EVENT_PUMP_EVENT_FAILED);
                LOG_MSG_DEBUG("Retransmission event received, starting retransmission");
            }
        }
        break;

        default:
            LOG_MSG_DEBUG("Unhandled retransmission event");
        break;
    }
}