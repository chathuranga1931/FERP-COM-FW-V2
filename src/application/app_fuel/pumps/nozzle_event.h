
#ifndef NOZZLE_EVENT_H
#define NOZZLE_EVENT_H

#include <stdint.h>

typedef struct {
    uint8_t n_idx;
    long time_stamp;
    uint16_t unit_pricex100;
    uint16_t total_pricex100;
    uint16_t volume_lx1000;
} nozzle_event_t;

#endif // NOZZLE_EVENT_H