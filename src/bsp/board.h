
#ifndef _BOARD_H_
#define _BOARD_H_

#include <Arduino.h>
/* GPIO Configs */

#if defined(FERP_COM_2308)
    #include "com-boards/2308/board_2308.h"
#elif defined(FERP_COM_2404)
    #include "com-boards/2404/board_2404.h"
#endif

#define GPIO_BTN_DEFAULT    INPUT5
#define GPIO_N_RESET_ESP07  RESET_ESP07

typedef void (*cb_button_events_t)(void * arg, uint64_t timestamp_us);
typedef struct {
    cb_button_events_t cb_event;
    void * arg;
}button_event_cb_info_t;

// Define an event type for button actions
typedef enum {
    DEFAULT_BUTTON_EVENT_PRESS,
    DEFAULT_BUTTON_EVENT_RELEASE,
    PRINT1_BUTTON_EVENT_PRESS,
    PRINT1_BUTTON_EVENT_RELEASE,
    PRINT2_BUTTON_EVENT_PRESS,
    PRINT2_BUTTON_EVENT_RELEASE,
    NOZZLE1_START,
    NOZZLE1_STOP,
    NOZZLE2_START,
    NOZZLE2_STOP,
} button_events_t;

// Define an event structure to include a timestamp
typedef struct {
    button_events_t event_type;
    uint64_t timestamp_us; // Timestamp in microseconds
} button_event_t;

void board_init(void);
void board_process(void * arg);

bool is_i2c_device_connected(uint8_t address);

void board_register_cb_on_button_default_press(cb_button_events_t event, void * arg);
void board_register_cb_on_button_default_release(cb_button_events_t event,void * arg);
void board_register_cb_on_button_print1_press(cb_button_events_t event, void * arg);
void board_register_cb_on_button_print1_release(cb_button_events_t event, void * arg);
void board_register_cb_on_button_print2_press(cb_button_events_t event, void * arg);
void board_register_cb_on_button_print2_release(cb_button_events_t event, void * arg);

void board_register_cb_on_button_print2_release(cb_button_events_t event, void * arg);
void board_register_cb_on_button_nozzle1_start(cb_button_events_t event, void * arg);
void board_register_cb_on_button_nozzle1_stop(cb_button_events_t event, void * arg);
void board_register_cb_on_button_nozzle2_start(cb_button_events_t event, void * arg);
void board_register_cb_on_button_nozzle2_stop(cb_button_events_t event, void * arg);

void board_buz_on();
void board_buz_off();

void board_restart();
unsigned long board_millis();
void board_get_mac_address(uint8_t *mac_address, uint8_t mac_address_len);
void board_get_board_id(char * board_id_str, uint8_t * board_id, uint8_t size);
uint8_t board_get_sd_card_ss_pin();
// void board_get_board_id(std::string * board_id_str, uint8_t * board_id, uint8_t size);

#endif //_BOARD_H_