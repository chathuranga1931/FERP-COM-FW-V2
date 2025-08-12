


#include <Arduino.h>
#include <ErriezDS1307.h>

#include "hsys_logger.h"
#include "ds1307.hpp"
#include "hsys_rtc.h"

#define __TAG__  "DS1307  "

ErriezDS1307 rtc;

int32_t ds1307_init(ds1307_init_t * init, ds1307_handle_t * handle){

    int32_t ret = ERROR_DS1307_OK;

    LOG_MSG_DEBUG("DS1307: Initializing...");

    rtc.begin();
    if(!rtc.isRunning()){
        rtc.clockEnable(true);
    }

    if(!rtc.isRunning()){
        LOG_MSG_ERROR("DS1307: Failed to start the clock");
        ret = ERROR_DS1307_INIT_FAILED;
    }
    else{
        LOG_MSG_DEBUG("DS1307: Clock started successfully");
    }

    LOG_MSG_DEBUG("DS1307: Initialized successfully");

    return ret;
}

int32_t ds1307_read_time(time_t * time_rtc){

    int32_t ret = ERROR_DS1307_OK;
    do{
        //load time from rtc
        // Read date/time
        time_t time_rtc_ = rtc.getEpoch();
        if (time_rtc_ == 0) {
            LOG_MSG_ERROR("TS: Read date/time from RTC failed");
            ret = ERROR_DS1307_READ_TIME_FAILED;
            break;
        }
        
        if(time_rtc_ == 946684800){
            // 2000-01-01T00:00:00Z
            LOG_MSG_ERROR("TS: RTC is not available, Or battery is dead");
            ret = ERROR_DS1307_BATTERY_DEAD;
            break;
        }

        memcpy(time_rtc, &time_rtc_, sizeof(time_t));
        ret = ERROR_DS1307_OK;       

    }while(false);
    
    return ret;
}

int32_t ds1307_set_time(time_t time_rtc){

    int32_t ret = ERROR_DS1307_OK;
    do{
        // Set date/time
        if (!rtc.setEpoch(time_rtc)) {
            LOG_MSG_ERROR("TS: Set date/time to RTC failed");
            ret = ERROR_DS1307_READ_TIME_FAILED;
            break;
        }
        
        LOG_MSG_DEBUG("TS: Set date/time to RTC successfully");

    }while(false);
    
    return ret;
}

bool ds1307_is_running(void) {
    return rtc.isRunning();
}
