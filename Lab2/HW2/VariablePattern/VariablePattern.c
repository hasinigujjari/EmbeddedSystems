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

//Set the time we started the timer to 0 microseconds
absolute_time_t start_time_US = 0;

//tracks display time in milliseconds using the enum constant
uint32_t display_time_MS = DISPLAY_TIME_MS;

//Converts milliseconds to microseconds for timer check
uint64_t displayRateUS = (uint64_t)DISPLAY_TIME_MS * 1000;

//LED state array 
uint8_t led_state[7]= {
    0b00000011, // a and b will be on
    0b01000010, // b and g will be on
    0b01010000, // g and e will be on
    0b00011000, // e and d will be on
    0b00001100, // d and c will be on
    0b01000100, // c and g will be on
    0b01100000, // g and f will be on
};

//Function startSwTimer initializes the start time of the timer to the current time in microseconds
void startSwTimer() {
    //initializes start time global variable to current time
    start_time_US = get_absolute_time();

}

// Function isTimeElapsed checks current time and returns true if 2 seconds have elapsed since the last time the timer was started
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

// Main loop initalizes pins and enters a while loop that checks if 2 seconds have elapsed and updates the LED state accordingly
int main()
{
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
        // checks if 2 seconds have elapsed and isTimeElapsed() returns true
        if(isTimeElapsed()) {

            //If true, start timer again
            startSwTimer();

            //update the state of the LED display based on the current step number
            updateLedState(step_num);

            //incrementing stepnumber if/else statement depending on if we finished a cycle of 6 steps
            if (step_num == 6) { //if we are at the last step, reset step number to 0 and halve the display rate

                step_num = (step_num) % 6; //mod 6 to return to 0

                display_time_MS = display_time_MS >> 1; //halve the display rate by shifting right by 1 bit

                if (display_time_MS == 0) {
                    display_time_MS = DISPLAY_TIME_MS;
                }
                
                //Convert milliseconds to microseconds for timer check
                displayRateUS = (uint64_t)display_time_MS * 1000;

            } else {

                step_num = step_num +1; //increment step number by 1
            }
        }
    }
}
