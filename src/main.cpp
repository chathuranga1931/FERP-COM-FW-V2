#include <Arduino.h>

#define ARDUHAL_LOG_LEVEL (5)

#include "bsp/board.h"
#include "app.h"

void setup(){
	board_init();
	app_init();
}

void loop(){
	app_run();
}

