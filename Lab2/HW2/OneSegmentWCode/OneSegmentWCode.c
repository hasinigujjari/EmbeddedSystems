#include <stdio.h>
#include "pico/stdlib.h"
#define LED_PIN_G 13
#define BLINK_RATE_US 1000000

// Global variables to track the start time and blink rate
absolute_time_t startTimeUS = 0;

absolute_time_t blinkRateUS = BLINK_RATE_US;

uint32_t led_state = 0;

// Function isElapsed checks if the elapsed time has exceeded the blink rate
bool isElapsed() {
    absolute_time_t currentTimeUS = get_absolute_time();
    //check if the elapsed time is greater than the blink rate
    if (absolute_time_diff_us(startTimeUS, currentTimeUS) > blinkRateUS) {

        return true;

    } else {

        return false;
    }
}


// Function startSwTimer initializes the start time for the software timer
void startSwTimer() {
    //get current time
    startTimeUS = get_absolute_time();
}


// Function updateLEDState updates the state of the LED
void updateLEDState() {

    led_state = 0;  //inverts LED state
    gpio_put(LED_PIN_G, led_state); // Toggle the LED state

    printf("LED blinked at %lld ms, state %u \n", time_us_64()/1000, led_state); //print time in milliseconds and LED state
}
//Function main initializes the USB, GPIO pin for the LED, and enters a loop to toggle LED
int main() {

    //initialize USB 
    stdio_init_all();

    //initialize GPIO pin for the LED
    gpio_init(LED_PIN_G);

    //set the direction of the GPIO pin to output
    gpio_set_dir(LED_PIN_G, GPIO_OUT);

    //set the drive strength of the GPIO pin to 8mA
    gpio_set_drive_strength(LED_PIN_G, GPIO_DRIVE_STRENGTH_2MA);

    startSwTimer();

    gpio_put(LED_PIN_G, 1);


    while (true) {
        
        //if time elapsed, toggle LED state and update the GPIO pin
        if(isElapsed()) {
            //start timer before updating the LED state
            startSwTimer();

            //update the LED state
            updateLEDState();
        }
    }

    return 0;

}
