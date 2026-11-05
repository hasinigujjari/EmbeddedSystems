//Author: Hasini Gujjari
//date: 10/30/26
//Written for RBE2020 Hw 2 -- Lab 2 Code prep assignment
//References: software_polling.c, Professor Stander's lecture on Software Based Timing

#include <stdio.h>
#include "pico/stdlib.h"

//Define GPIO pins for each of the 7 segments of LED display (A-G)

#define LED_PIN_A 19
#define LED_PIN_B 18
#define LED_PIN_C 17
#define LED_PIN_D 16
#define LED_PIN_E 15
#define LED_PIN_F 14
#define LED_PIN_G 13

//Sets the blink rate/display rate of the LED to 1 second 
#define DISPLAY_RATE_US 1000000

//Defines the bit masks for each of the 7 segments of the LED display 

#define A_MASK 0b00000001 //Bit 0
#define B_MASK 0b00000010 //Bit 1
#define C_MASK 0b00000100 //Bit 2
#define D_MASK 0b00001000 //Bit 3
#define E_MASK 0b00010000 //Bit 4
#define F_MASK 0b00100000 //Bit 5
#define G_MASK 0b01000000 //Bit 6

//Set the time we started the timer to 0 microseconds
absolute_time_t start_time_US = 0;
//Set display rate to display rate enum to determine how long the timer is set for
absolute_time_t displayRateUS = DISPLAY_RATE_US;

//Array that defines the state of each segment of the LED display (1 is On, 0 is off)
uint8_t led_state[16]= {
    0b00111111, // 0: a, b, c, d, e, f will be on
    0b00000110, // 1: b, c will be on
    0b01011011, // 2: a,b,g,e,d will be on
    0b01001111, // 3: a, b, g, c, d will be on
    0b01100110, // 4: f, g, b, c will be on
    0b01101101, // 5: a, f, g, c, d will be on
    0b01111101, // 6: a, f, g, e, d, c will be on
    0b00000111, // 7: a, b, c will be on
    0b01111111, // 8: a, b, c, d, e, f, g will be on
    0b01101111, // 9: a, b, c, d, f, g will be on
    0b01110111, // A: a, b, c, e, f, g will be on
    0b01111100, // b: c, d, e, f, g will be on
    0b00111001, // C: a, d, e, f will be on
    0b01011110, // d: b, c, d, e, g will be on
    0b01111001, // E: a, d, e, f, g will be on
    0b01110001  // F: a, e, f, g will be on
};

//Function startSwTimer initializes the start time of the timer to the current time in microseconds
void startSwTimer() {
    //initializes start time global variable to current time
    start_time_US = get_absolute_time();

}

// Function isTimeElapsed checks current time and returns true if 1 second has elapsed since the last time the timer was started
bool isTimeElapsed() {

    //gets the current time in microseconds
    absolute_time_t current_time = get_absolute_time();

    //checks if the difference between the current time and the start time is greater than the display rate 
    if (absolute_time_diff_us(start_time_US, current_time) >= displayRateUS) {

        return true;

    } else {

        return false;
    }
}

//Function updateLedState updates the state of the LED display based on the current step number

void updateLedState(int step_num) {

    //toggle LED state and update the GPIO pins

    gpio_put(LED_PIN_A, !(led_state[step_num] & A_MASK)); 
    gpio_put(LED_PIN_B, !(led_state[step_num] & B_MASK));
    gpio_put(LED_PIN_C, !(led_state[step_num] & C_MASK));
    gpio_put(LED_PIN_D, !(led_state[step_num] & D_MASK));
    gpio_put(LED_PIN_E, !(led_state[step_num] & E_MASK));
    gpio_put(LED_PIN_F, !(led_state[step_num] & F_MASK));
    gpio_put(LED_PIN_G, !(led_state[step_num] & G_MASK));

    printf("LED blinked at %lld ms, step_num %u \n", time_us_64()/1000, step_num); //print time in milliseconds and step number
}

// Main loop initializes the GPIO pins for the LED display and enters a loop that checks if 1 second has elapsed and updates the state of the LED display accordingly
int main() {
    //initialize USB
    stdio_init_all();

    //initialize GPIO pins for each of the 7 segments of the LED display
    gpio_init(LED_PIN_A);
    gpio_init(LED_PIN_B);
    gpio_init(LED_PIN_C);
    gpio_init(LED_PIN_D);
    gpio_init(LED_PIN_E);
    gpio_init(LED_PIN_F);
    gpio_init(LED_PIN_G);
        
    //set the direction of the GPIO pins to output  
    gpio_set_dir(LED_PIN_A, GPIO_OUT);
    gpio_set_dir(LED_PIN_B, GPIO_OUT);
    gpio_set_dir(LED_PIN_C, GPIO_OUT);
    gpio_set_dir(LED_PIN_D, GPIO_OUT);
    gpio_set_dir(LED_PIN_E, GPIO_OUT);
    gpio_set_dir(LED_PIN_F, GPIO_OUT);
    gpio_set_dir(LED_PIN_G, GPIO_OUT); 

    //set the drive strength of the GPIO pins to 2mA
    gpio_set_drive_strength(LED_PIN_A, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_B, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_C, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_D, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_E, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_F, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_G, GPIO_DRIVE_STRENGTH_2MA);

    //starts timer before entering loop
    startSwTimer();

    //initializes step number to 0 before entering loop and incremeting variable
    int step_num = 0;

    while (true) {
        // checks if 1 second has elapsed and isTimeElapsed() returns true
        if(isTimeElapsed()) {

            //If true, start timer again
            startSwTimer();

            //update the state of the LED display based on the current step number
            updateLedState(step_num);

            //incrementing stepnumber depending on if we finished a cycle of 15 steps
            step_num = (step_num + 1) % 16; 
        }

    }

    return 0;
}
