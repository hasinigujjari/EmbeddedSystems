//Hasini Gujjari
// Lab 1 Blinking LED
// File was created on 10/22/2026
// File contains code to blink the LED on the Raspberry Pi Pico board at a specific rate. The code also counts the number of times LED blinks and prints the value in Base 10 and 16.
// References: https://alvinalexander.com/programming/printf-format-cheat-sheet/
#include <stdio.h>
#include "pico/stdlib.h"
#ifndef LED_DELAY_MS 
//if variable has not been defined yet, define it to be 250 milliseconds
#define LED_DELAY_MS 250 
#endif

// Initialize the LED pin for output; no arguments; returns PICO_OK if it is successful
int pico_led_init(void) {
#if defined(PICO_DEFAULT_LED_PIN)
    gpio_init(PICO_DEFAULT_LED_PIN); //initializes the LED pin
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT); //Sets LED pin to be an output pin
    return PICO_OK; //returns success code: 0 as in SDK

#else
    // if the LED pin is not defined, return an error code
    return PICO_ERROR_NO_DATA; 
#endif
}

// Turns the led on or off and takes in a boolean argument; returns nothing
//Boolean argument led_on is true if the LED should be on and false if it should be off
void pico_set_led(bool led_on) {
#if defined(PICO_DEFAULT_LED_PIN)
    gpio_put(PICO_DEFAULT_LED_PIN, led_on); //Sets the LED pin to be on or off depending on the boolean argument
#endif
}

//Main function that initializes the LED and blinks while counting the number of times it blinks. The count is printed in both Base 10 and Base 16.
int main() {
    stdio_init_all();
    pico_led_init(); //initalizes the LED pin
    uint8_t count = 0; //sets unsigned counter variable to 0
    while (true) {
        pico_set_led(true); //turns LED on
        sleep_ms(LED_DELAY_MS);
        count++; //increments the counter
        printf("Current Count: %u, 0x%02x\n",count,count); //prints the current count in Base 10 and Base 16
        pico_set_led(false); //turns LED off
        sleep_ms(LED_DELAY_MS); //sleeps for the specified delay time
    }
}