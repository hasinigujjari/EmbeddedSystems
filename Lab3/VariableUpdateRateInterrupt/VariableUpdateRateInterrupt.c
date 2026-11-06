//Author: Hasini Gujjari
//date: 11/06/2026
//Written for RBE2020 Hw 3 -- Lab 3 Code prep assignment
//References: Professor Stander's lectures notes: Hardware Based Timing and GPIO interrupts

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"

//Define GPIO pins for each of the 7 segments of LED display (A-G)

#define LED_PIN_A 19
#define LED_PIN_B 18
#define LED_PIN_C 17
#define LED_PIN_D 16
#define LED_PIN_E 15
#define LED_PIN_F 14
#define LED_PIN_G 13

//Sets the blink rate/display rate of the LED to 2 seconds or 2000 milliseconds
#define DISPLAY_TIME_MS 2000

//Defines the bit masks for each of the 7 segments of the LED display 

#define A_MASK 0b00000001 //Bit 0
#define B_MASK 0b00000010 //Bit 1
#define C_MASK 0b00000100 //Bit 2
#define D_MASK 0b00001000 //Bit 3
#define E_MASK 0b00010000 //Bit 4
#define F_MASK 0b00100000 //Bit 5
#define G_MASK 0b01000000 //Bit 6



//LED state array: 1 means on, 0 means off
uint8_t led_state[7]= {
    0b00000011, // a and b will be on
    0b01000010, // b and g will be on
    0b01010000, // g and e will be on
    0b00011000, // e and d will be on
    0b00001100, // d and c will be on
    0b01000100, // c and g will be on
    0b01100000, // g and f will be on
};

struct repeating_timer my_timer; //create a repeating timer object
volatile uint32_t new_blink_ms = DISPLAY_TIME_MS; //volatile variable to track the new blink rate in milliseconds
volatile uint32_t step_num = 0; //initializes step number to 0 before entering loop and incremeting variable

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
//Function cb_timer is the callback function for the repeating timer -- calls updateLedState() and adjusts the blink rate based on the current step number.

bool cb_timer(struct repeating_timer *t) {

    updateLedState(step_num);

    step_num = (step_num+1) % 7; //increment step number and wrap around after 6

    if (step_num == 0) { //if we restarted a cycle, halve the display rate by shifting right by 1 bit

            new_blink_ms = new_blink_ms >> 1; //shift right by 1 bit to halve the display rate

            if (new_blink_ms == 0) { //if the new blink rate is 0, reset it to the original display time

                new_blink_ms = DISPLAY_TIME_MS;

            }

        }

    t-> delay_us = (int64_t)new_blink_ms * 1000; //update the delay of the timer to the new blink rate in microseconds

return true; // Return true to keep the timer running

}

void init_main() {
    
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

    add_repeating_timer_ms(DISPLAY_TIME_MS, cb_timer, NULL, &my_timer); //add repeating timer with display_time_MS interval and callback function cb_timer

}

// Main loop initalizes pins and enters a while loop that checks if 2 seconds have elapsed and updates the LED state accordingly
int main() {

    init_main(); //initialize pins and timer


    while (true) {

    }
}

