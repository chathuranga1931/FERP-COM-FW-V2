
#include <Arduino.h>

#include "hsys_time.h"

uint64_t hsys_time_get_time_ms(void){
    return millis();
}