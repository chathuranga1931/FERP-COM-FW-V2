
#include <Arduino.h>

const int gpio_btn=A0;
const int gpio_led_green=2;

const int gpio_table [6][2] = {
    {7, A1},
    {8, A2},
    {9, A3},
    {10, A4},
    {11, A5},
    {6, 3},
};

void setup(){

    for(int i=0; i<6; i++){
        pinMode(gpio_table[i][1], INPUT_PULLUP);
        pinMode(gpio_table[i][0], OUTPUT);
    }

    pinMode(gpio_btn, INPUT_PULLUP);
    pinMode(gpio_led_green, OUTPUT);

    Serial.begin(115200);

}

bool button_pressed = false;

void loop(){

    while(digitalRead(gpio_btn) == HIGH);
    delay(25);

    if( digitalRead(gpio_btn) == LOW) {
        delay(25);
        while(digitalRead(gpio_btn) == LOW);
        button_pressed=true;
    }


    if(button_pressed){

        digitalWrite(gpio_led_green, LOW);
        for(int i=0; i<6; i++){
            digitalWrite(gpio_table[i][0], LOW);
        }
        Serial.println("Button Released..., Starting test");

        for(int i=0; i<4; i++){
            digitalWrite(gpio_led_green, HIGH);
            delay(250);
            digitalWrite(gpio_led_green, LOW);
            delay(250);
        }
        digitalWrite(gpio_led_green, LOW);

        int reading_table[6] = {0};
        int error_detected = 0;

        for(int i=0; i<6; i++){

            digitalWrite(gpio_table[i][0], HIGH);
            delay(250);
            if(digitalRead(gpio_table[i][1]) == HIGH){
                Serial.println(String(i) + " : Read(HIGH) OK");
            }
            else{
                Serial.println(String(i) + " : Read(HIGH) FAIL");
                reading_table[i] = 1;
                error_detected = 1;
                digitalWrite(gpio_table[i][0], LOW);
                continue;
            }

            digitalWrite(gpio_table[i][0], LOW);
            delay(250);
            if(digitalRead(gpio_table[i][1]) == LOW){
                Serial.println(String(i) + " : Read(LOW) OK");
            }
            else{
                Serial.println(String(i) + " : Read(LOW) FAIL");
                reading_table[i] = 1;
                error_detected = 1;
                continue;
            }
            digitalWrite(gpio_table[i][0], LOW);
        }

        if(error_detected == 0){
            digitalWrite(gpio_led_green, HIGH);
        }
        else{
            for(int i=0; i<6; i++){
                digitalWrite(gpio_table[i][0], reading_table[i]);
            }
        }

        button_pressed = false;
    }
    
}