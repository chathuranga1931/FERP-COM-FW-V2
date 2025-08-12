

#include <Arduino.h>
#include <stdio.h>
#include <driver/gpio.h>
#include <driver/uart.h>
#include "board.h"
#include "hsys_logger.h"

#include "drivers/DS1307/ds1307.hpp"

#include <Wire.h>

#define __TAG__  "BOARD   "

static QueueHandle_t button_event_queue;

void button_event_task(void* pvParameters);

static button_event_cb_info_t cb_default_button_release;
static button_event_cb_info_t cb_default_button_press;
static button_event_cb_info_t cb_print1_button_release;
static button_event_cb_info_t cb_print1_button_press;
static button_event_cb_info_t cb_print2_button_release;
static button_event_cb_info_t cb_print2_button_press;
static button_event_cb_info_t cb_nozzle1_start;
static button_event_cb_info_t cb_nozzle1_stop;
static button_event_cb_info_t cb_nozzle2_start;
static button_event_cb_info_t cb_nozzle2_stop;

// ISR-Safe function to get time in milliseconds
uint32_t IRAM_ATTR get_time_from_isr_us()
{
    return micros();  // Convert microseconds to milliseconds
}

int IRAM_ATTR process_button_event(int last_button_state, int current_button_state, button_events_t press_event, button_events_t release_event){

    button_event_t event;
    event.timestamp_us = get_time_from_isr_us(); // Get the timestamp in microseconds

    if ((current_button_state == LOW && last_button_state == HIGH) 
    || (current_button_state == LOW && last_button_state == UNKNOWN)){
        // Falling edge detected
        event.event_type = release_event;
    } else if ((current_button_state == HIGH && last_button_state == LOW) 
    || (current_button_state == HIGH && last_button_state == UNKNOWN)){
        // Rising edge detected
        event.event_type = press_event;
    } else {
        // No valid edge detected
        return last_button_state;
    }

    last_button_state = current_button_state; // Update last state

    // Send the event to the queue
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xQueueSendFromISR(button_event_queue, &event, &xHigherPriorityTaskWoken);

    if (xHigherPriorityTaskWoken) {
        portYIELD_FROM_ISR();
    }

    return last_button_state;
}

void IRAM_ATTR button_default_isr_handler() {
    static int last_button_state = UNKNOWN; // Assume initial state is HIGH (not pressed)
    int current_button_state = digitalRead(DEFAULT_BUTTON_GPIO_PIN); // Read current button state

    last_button_state = process_button_event(
        last_button_state, 
        current_button_state, 
        DEFAULT_BUTTON_EVENT_RELEASE,
        DEFAULT_BUTTON_EVENT_PRESS         
    );
}

void IRAM_ATTR button_print1_isr_handler() {
    static int last_button_state = UNKNOWN; // Assume initial state is HIGH (not pressed)
    int current_button_state = digitalRead(PRINT1_BUTTON_GPIO_PIN); // Read current button state

    last_button_state = process_button_event(
        last_button_state, 
        current_button_state, 
        PRINT1_BUTTON_EVENT_PRESS,
        PRINT1_BUTTON_EVENT_RELEASE
    );
}

void IRAM_ATTR button_print2_isr_handler() {

    static int last_button_state = UNKNOWN; // Assume initial state is HIGH (not pressed)
    int current_button_state = digitalRead(PRINT2_BUTTON_GPIO_PIN); // Read current button state

    last_button_state = process_button_event(
        last_button_state, 
        current_button_state, 
        PRINT2_BUTTON_EVENT_PRESS,
        PRINT2_BUTTON_EVENT_RELEASE
    );    
}

void IRAM_ATTR input_nozzle1_isr_handler() {
    static int last_button_state = UNKNOWN; // Assume initial state is HIGH (not pressed)
    int current_button_state = digitalRead(NOZZLE1_GPIO_PIN); // Read current button state

    last_button_state = process_button_event(
        last_button_state, 
        current_button_state,
        NOZZLE1_STOP, 
        NOZZLE1_START 
    );
}

void IRAM_ATTR input_nozzle2_isr_handler() {
    static int last_button_state = UNKNOWN; // Assume initial state is HIGH (not pressed)
    int current_button_state = digitalRead(NOZZLE2_GPIO_PIN); // Read current button state

    last_button_state = process_button_event(
        last_button_state, 
        current_button_state, 
        NOZZLE2_STOP,
        NOZZLE2_START
    );
}

/**
 * @brief Initialize board
 *
 * This function initializes the board, including the I2C, inputs, outputs, LEDs, and UART2.
 *
 */
void board_init(){

	Wire.begin(I2C_SDA, I2C_SCL, 100000);
    init_board();
    
    button_event_queue = xQueueCreate(10, sizeof(button_event_t));
    
    attachInterrupt(digitalPinToInterrupt(DEFAULT_BUTTON_GPIO_PIN), button_default_isr_handler, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PRINT1_BUTTON_GPIO_PIN), button_print1_isr_handler, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PRINT2_BUTTON_GPIO_PIN), button_print2_isr_handler, CHANGE);
    attachInterrupt(digitalPinToInterrupt(NOZZLE1_GPIO_PIN), input_nozzle1_isr_handler, CHANGE);
    attachInterrupt(digitalPinToInterrupt(NOZZLE2_GPIO_PIN), input_nozzle2_isr_handler, CHANGE);
    
    ds1307_init(NULL, NULL);
}

void board_get_mac_address(uint8_t *mac_address, uint8_t mac_address_len){

    if(mac_address == NULL){
        return;
    }

    if(mac_address_len <= 6){
        return;
    }

    esp_efuse_mac_get_default(mac_address);
    //A0:B7:65:ED:56:C4
    // mac_address[0] = 0xA0;
    // mac_address[1] = 0xB7;
    // mac_address[2] = 0x65;
    // mac_address[3] = 0xED;
    // mac_address[4] = 0x56;
    // mac_address[5] = 0xC4;
    // LOG_MSG_DEBUG("MAC Address: %02x:%02x:%02x:%02x:%02x:%02x", mac_address[0], mac_address[1], mac_address[2], mac_address[3], mac_address[4], mac_address[5]);
}

unsigned long board_millis(){
    return millis();
}


void board_get_board_id(char * board_id_str, uint8_t * board_id, uint8_t size){

    uint8_t board_id_tmp[8] = {0};
    esp_efuse_mac_get_default(board_id_tmp);

    // Allocate a buffer for the MAC string
    char mac_str[25]; // MAC format is "XX:XX:XX:XX:XX:XX" (17 chars + null terminator)
    // Format the MAC address
    snprintf(mac_str, sizeof(mac_str), "%02X%02X%02X%02X%02X%02X%02X%02X",
             board_id_tmp[0], board_id_tmp[1], board_id_tmp[2], board_id_tmp[3], board_id_tmp[4], board_id_tmp[5], board_id_tmp[6], board_id_tmp[7]);

    if(size >= 8){
        for(int i = 0; i < 8; i++){
            board_id[i] = board_id_tmp[i];
        }
    }

    if(board_id_str != NULL){
        strcpy(board_id_str, mac_str);
    }

    LOG_MSG_DEBUG("Board ID: %s", board_id_str);
}


/**
 * @brief Get the SD card SS pin.
 *
 * @return The SD card SS pin.
 */

uint8_t board_get_sd_card_ss_pin(){
    return SPI_CS_SD;
}

bool is_i2c_device_connected(uint8_t address){	
	
	Wire.beginTransmission(address);	
    byte error = Wire.endTransmission();

    if (error == 0) {
		return true;
    }
    else {
		return false;	
    }    
}

// Task to handle button events
void board_process(void *arg) {
    button_event_t event;
    if (xQueueReceive(button_event_queue, &event, portMAX_DELAY)) {
        // LOG_MSG_DEBUG("Event Received @ %lld Event %d", event.timestamp_us, event.event_type);
        if (event.event_type == DEFAULT_BUTTON_EVENT_PRESS) {
            if(cb_default_button_press.cb_event){
                cb_default_button_press.cb_event(cb_default_button_press.arg, event.timestamp_us);
            }
        } else if (event.event_type == DEFAULT_BUTTON_EVENT_RELEASE) {
            if(cb_default_button_release.cb_event){
                cb_default_button_release.cb_event(cb_default_button_release.arg, event.timestamp_us);
            }
        } else if (event.event_type == PRINT1_BUTTON_EVENT_PRESS) {
            if(cb_print1_button_press.cb_event){
                cb_print1_button_press.cb_event(cb_print1_button_press.arg, event.timestamp_us);
            }
        } else if (event.event_type == PRINT1_BUTTON_EVENT_RELEASE) {
            if(cb_print1_button_release.cb_event){
                cb_print1_button_release.cb_event(cb_print1_button_release.arg, event.timestamp_us);
            }
        } else if (event.event_type == PRINT2_BUTTON_EVENT_PRESS) {
            if(cb_print2_button_press.cb_event){
                cb_print2_button_press.cb_event(cb_print2_button_press.arg, event.timestamp_us);
            }
        } else if (event.event_type == PRINT2_BUTTON_EVENT_RELEASE) {
            if(cb_print2_button_release.cb_event){
                cb_print2_button_release.cb_event(cb_print2_button_release.arg, event.timestamp_us);
            }
        } else if (event.event_type == NOZZLE1_START) {
            if(cb_nozzle1_start.cb_event){
                cb_nozzle1_start.cb_event(cb_nozzle1_start.arg, event.timestamp_us);
            }
        } else if (event.event_type == NOZZLE1_STOP) {
            if(cb_nozzle1_stop.cb_event){
                cb_nozzle1_stop.cb_event(cb_nozzle1_stop.arg, event.timestamp_us);
            }
        } else if (event.event_type == NOZZLE2_START) {
            if(cb_nozzle2_start.cb_event){
                cb_nozzle2_start.cb_event(cb_nozzle2_start.arg, event.timestamp_us);
            }
        } else if (event.event_type == NOZZLE2_STOP) {
            if(cb_nozzle2_stop.cb_event){
                cb_nozzle2_stop.cb_event(cb_nozzle2_stop.arg, event.timestamp_us);
            }
        }
    }
}

void board_register_cb_on_button_default_press(cb_button_events_t event, void * arg) {
    // LOG_MSG_DEBUG("Registered default button press callback ");
    cb_default_button_press.cb_event = event;
    cb_default_button_press.arg = arg;
}

void board_register_cb_on_button_default_release(cb_button_events_t event, void * arg) {
    // LOG_MSG_DEBUG("Registered default button release callback ");
    cb_default_button_release.cb_event  = event;
    cb_default_button_release.arg = arg;
}

void board_register_cb_on_button_print1_press(cb_button_events_t event, void * arg) {
    // LOG_MSG_DEBUG("Registered print1 button press callback ");
    cb_print1_button_press.cb_event = event;
    cb_print1_button_press.arg = arg;
}

void board_register_cb_on_button_print1_release(cb_button_events_t event, void * arg) {
    // LOG_MSG_DEBUG("Registered print1 button release callback ");
    cb_print1_button_release.cb_event  = event;
    cb_print1_button_release.arg = arg;
}

void board_register_cb_on_button_print2_press(cb_button_events_t event, void * arg) {
    // LOG_MSG_DEBUG("Registered print2 button press callback ");
    cb_print2_button_press.cb_event = event;
    cb_print2_button_press.arg = arg;
}

void board_register_cb_on_button_print2_release(cb_button_events_t event, void * arg) {
    // LOG_MSG_DEBUG("Registered print2 button release callback ");
    cb_print2_button_release.cb_event  = event;
    cb_print2_button_release.arg = arg;
}

void board_register_cb_on_button_nozzle1_start(cb_button_events_t event, void * arg) {
    cb_nozzle1_start.cb_event  = event;
    cb_nozzle1_start.arg = arg;
}
void board_register_cb_on_button_nozzle1_stop(cb_button_events_t event, void * arg) {
    cb_nozzle1_stop.cb_event  = event;
    cb_nozzle1_stop.arg = arg;
}
void board_register_cb_on_button_nozzle2_start(cb_button_events_t event, void * arg) {
    cb_nozzle2_start.cb_event  = event;
    cb_nozzle2_start.arg = arg;
}
void board_register_cb_on_button_nozzle2_stop(cb_button_events_t event, void * arg) {
    cb_nozzle2_stop.cb_event  = event;
    cb_nozzle2_stop.arg = arg;
}