
#include <Arduino.h>
#include <stdio.h>
#include <driver/gpio.h>
#include <driver/uart.h>
#include "board_2404.h"
#include "board.h"

#include "hsys_logger.h"

#define __TAG__  "BOARD   "

inline bool gpio_get_input1() { return gpio_get_level(INPUT1); }
inline bool gpio_get_input2() { return gpio_get_level(INPUT2); }
inline bool gpio_get_input3() { return gpio_get_level(INPUT3); }
inline bool gpio_get_input4() { return gpio_get_level(INPUT4); }
inline bool gpio_get_input5() { return gpio_get_level(INPUT5); }
inline bool gpio_get_switch() { return gpio_get_level(SWITCH); }

inline void gpio_set_output1(const bool level) { gpio_set_level(OUTPUT1, level); }
inline void gpio_set_output2(const bool level) { gpio_set_level(OUTPUT2, level); }
inline void gpio_set_output3(const bool level) { gpio_set_level(OUTPUT3, level); }
inline void gpio_set_output4(const bool level) { gpio_set_level(OUTPUT4, level); }
inline void gpio_set_output5(const bool level) { gpio_set_level(OUTPUT5, level); }
inline void gpio_set_output6(const bool level) { gpio_set_level(OUTPUT6, level); }
inline void gpio_set_en4g(const bool level) { gpio_set_level(EN_4G, level); }
void gpio_set_reset_esp07(const bool level) { gpio_set_level(RESET_ESP07, level); }

#define CPU_FREQ_MHZ (getCpuFrequencyMhz())  // Get CPU frequency in MHz
#define CYCLES_TO_US(cycles, freq_mhz) ((cycles) / (freq_mhz))  // Convert cycles to microseconds


void gpio_set_io0_esp07(const bool level) { 
    // gpio_set_direction(IO0_ESP07, GPIO_MODE_OUTPUT);
    gpio_set_level(IO0_ESP07, level); 
}
void gpio_set_mode_output_io0_esp07()
{
    gpio_reset_pin(IO0_ESP07);
    gpio_set_direction(IO0_ESP07, GPIO_MODE_OUTPUT);
    gpio_set_level(IO0_ESP07, false);
}
void gpio_reset_io0_esp07()
{
    gpio_reset_pin(IO0_ESP07);
}

void gpio_set_chiprst()
{
    gpio_reset_pin(RESET_ESP32);
    gpio_set_direction(RESET_ESP32, GPIO_MODE_OUTPUT);
    gpio_set_level(RESET_ESP32, false);
}

// // Variables for debouncing`
// volatile unsigned long last_interrupt_time = 0;

// void IRAM_ATTR button_default_isr_handler() {
//     static int last_button_state = HIGH; // Assume initial state is HIGH (not pressed)
//     int current_button_state = digitalRead(DEFAULT_BUTTON_GPIO_PIN); // Read current button state

//     button_event_t event;
//     event.timestamp_us = get_time_from_isr_us(); // Get the timestamp in microseconds

//     if (current_button_state == LOW && last_button_state == HIGH) {
//         // Falling edge detected
//         event.event_type = DEFAULT_BUTTON_EVENT_PRESS;
//     } else if (current_button_state == HIGH && last_button_state == LOW) {
//         // Rising edge detected
//         event.event_type = DEFAULT_BUTTON_EVENT_RELEASE;
//     } else {
//         // No valid edge detected
//         return;
//     }

//     last_button_state = current_button_state; // Update last state

//     // Send the event to the queue
//     BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//     xQueueSendFromISR(button_event_queue, &event, &xHigherPriorityTaskWoken);

//     if (xHigherPriorityTaskWoken) {
//         portYIELD_FROM_ISR();
//     }
// }

// void IRAM_ATTR button_print1_isr_handler() {
//     static int last_button_state = HIGH; // Assume initial state is HIGH (not pressed)
//     int current_button_state = digitalRead(PRINT1_BUTTON_GPIO_PIN); // Read current button state

//     button_event_t event;
//     event.timestamp_us = get_time_from_isr_us(); // Get the timestamp in microseconds

//     if (current_button_state == LOW && last_button_state == HIGH) {
//         // Falling edge detected
//         event.event_type = PRINT1_BUTTON_EVENT_RELEASE;
//     } else if (current_button_state == HIGH && last_button_state == LOW) {
//         // Rising edge detected
//         event.event_type = PRINT1_BUTTON_EVENT_PRESS;
//     } else {
//         // No valid edge detected
//         return;
//     }

//     last_button_state = current_button_state; // Update last state

//     // Send the event to the queue
//     BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//     xQueueSendFromISR(button_event_queue, &event, &xHigherPriorityTaskWoken);

//     if (xHigherPriorityTaskWoken) {
//         portYIELD_FROM_ISR();
//     }
// }

// void IRAM_ATTR button_print2_isr_handler() {
//     static int last_button_state = HIGH; // Assume initial state is HIGH (not pressed)
//     int current_button_state = digitalRead(PRINT2_BUTTON_GPIO_PIN); // Read current button state

//     button_event_t event;
//     event.timestamp_us = get_time_from_isr_us(); // Get the timestamp in microseconds

//     if (current_button_state == LOW && last_button_state == HIGH) {
//         // Falling edge detected
//         event.event_type = PRINT2_BUTTON_EVENT_RELEASE;
//     } else if (current_button_state == HIGH && last_button_state == LOW) {
//         // Rising edge detected
//         event.event_type = PRINT2_BUTTON_EVENT_PRESS;
//     } else {
//         // No valid edge detected
//         return;
//     }

//     last_button_state = current_button_state; // Update last state

//     // Send the event to the queue
//     BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//     xQueueSendFromISR(button_event_queue, &event, &xHigherPriorityTaskWoken);

//     if (xHigherPriorityTaskWoken) {
//         portYIELD_FROM_ISR();
//     }
// }

// void IRAM_ATTR input_nozzle1_isr_handler() {
//     static int last_button_state = HIGH; // Assume initial state is HIGH (not pressed)
//     int current_button_state = digitalRead(NOZZLE1_GPIO_PIN); // Read current button state

//     button_event_t event;
//     event.timestamp_us = get_time_from_isr_us(); // Get the timestamp in microseconds

//     if (current_button_state == LOW && last_button_state == HIGH) {
//         // Falling edge detected
//         event.event_type = NOZZLE1_START;
//     } else if (current_button_state == HIGH && last_button_state == LOW) {
//         // Rising edge detected
//         event.event_type = NOZZLE1_STOP;
//     } else {
//         // No valid edge detected
//         return;
//     }

//     last_button_state = current_button_state; // Update last state

//     // Send the event to the queue
//     BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//     xQueueSendFromISR(button_event_queue, &event, &xHigherPriorityTaskWoken);

//     if (xHigherPriorityTaskWoken) {
//         portYIELD_FROM_ISR();
//     }
// }

// void IRAM_ATTR input_nozzle2_isr_handler() {
//     static int last_button_state = HIGH; // Assume initial state is HIGH (not pressed)
//     int current_button_state = digitalRead(NOZZLE2_GPIO_PIN); // Read current button state

//     button_event_t event;
//     event.timestamp_us = get_time_from_isr_us(); // Get the timestamp in microseconds

//     if (current_button_state == LOW && last_button_state == HIGH) {
//         // Falling edge detected
//         event.event_type = NOZZLE2_START;
//     } else if (current_button_state == HIGH && last_button_state == LOW) {
//         // Rising edge detected
//         event.event_type = NOZZLE2_STOP;
//     } else {
//         // No valid edge detected
//         return;
//     }

//     last_button_state = current_button_state; // Update last state

//     // Send the event to the queue
//     BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//     xQueueSendFromISR(button_event_queue, &event, &xHigherPriorityTaskWoken);

//     if (xHigherPriorityTaskWoken) {
//         portYIELD_FROM_ISR();
//     }
// }

esp_err_t init_board()
{
    logger.init();
    
    esp_err_t ret = ESP_OK;
    //Set Inputs
    gpio_reset_pin(INPUT1);
    gpio_set_direction(INPUT1, GPIO_MODE_INPUT);
    gpio_reset_pin(INPUT2);
    gpio_set_direction(INPUT2, GPIO_MODE_INPUT);
    gpio_reset_pin(INPUT3);
    gpio_set_direction(INPUT3, GPIO_MODE_INPUT);
    gpio_reset_pin(INPUT4);
    gpio_set_direction(INPUT4, GPIO_MODE_INPUT);
    gpio_reset_pin(INPUT5);
    gpio_set_direction(INPUT5, GPIO_MODE_INPUT);
    // gpio_reset_pin(SWITCH);
    // gpio_set_direction(SWITCH, GPIO_MODE_INPUT);
    gpio_reset_pin(VIN_LOW);
    gpio_set_direction(VIN_LOW, GPIO_MODE_INPUT);

    //Set Outputs
    gpio_reset_pin(OUTPUT1);
    gpio_set_direction(OUTPUT1, GPIO_MODE_OUTPUT);
    gpio_set_level(OUTPUT1, false);
    gpio_reset_pin(OUTPUT2);
    gpio_set_direction(OUTPUT2, GPIO_MODE_OUTPUT);
    gpio_set_level(OUTPUT2, false);
    gpio_reset_pin(OUTPUT3);
    gpio_set_direction(OUTPUT3, GPIO_MODE_OUTPUT);
    gpio_set_level(OUTPUT3, false);
    gpio_reset_pin(OUTPUT4);
    gpio_set_direction(OUTPUT4, GPIO_MODE_OUTPUT);
    gpio_set_level(OUTPUT4, false);
    gpio_reset_pin(OUTPUT5);
    gpio_set_direction(OUTPUT5, GPIO_MODE_OUTPUT);
    gpio_set_level(OUTPUT5, false);
    gpio_reset_pin(OUTPUT6);
    gpio_set_direction(OUTPUT6, GPIO_MODE_OUTPUT);
    gpio_set_level(OUTPUT6, false);
    gpio_reset_pin(EN_4G);
    gpio_set_direction(EN_4G, GPIO_MODE_OUTPUT);
    gpio_set_level(EN_4G, false);
    gpio_reset_pin(SPI_CS_SD);
    gpio_set_direction(SPI_CS_SD, GPIO_MODE_OUTPUT);
    gpio_set_level(SPI_CS_SD, false);
    gpio_reset_pin(RESET_ESP07);
    gpio_set_direction(RESET_ESP07, GPIO_MODE_OUTPUT);
    gpio_set_level(RESET_ESP07, false);
    gpio_reset_pin(IO0_ESP07);// this input is using in ESP07 as display tap signal input

    //Init UART2
    if(uart_is_driver_installed(UART_NUM_2))
        uart_driver_delete(UART_NUM_2);
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };
    uart_set_pin(UART_NUM_2, UART2_TX, UART2_RX, GPIO_NUM_NC, GPIO_NUM_NC);
    uart_driver_install(UART_NUM_2, 512, 512, 0, NULL, 0);
    uart_param_config(UART_NUM_2, &uart_config);

    return ret;
}

void board_restart(){
    ESP.restart();
}

void board_buz_on(){
    gpio_set_level(OUTPUT2, true);
}

void board_buz_off(){
    gpio_set_level(OUTPUT2, false);
}

