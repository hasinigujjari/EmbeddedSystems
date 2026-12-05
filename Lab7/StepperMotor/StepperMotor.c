 //Author: Hasini Gujjari
//date: 12/5/26
//Written for RBE2020 Hw 7 -- Lab 7 Code prep assignment
//References: Professor Stander's lecture on Stepper Motors, and previous lab code for timers (lab2)


#include <stdio.h>
#include "pico/stdlib.h"
#define GPIO_A 2
#define GPIO_B 3
#define GPIO_C 4
#define GPIO_D 5
#define BUTTON_PIN 6 // Define the GPIO pin for the button


#define STEPS_PER_REV_360 2048 //steps per revolution for 360 degrees
#define STEPS_PER_REV_180 1024
#define STEPS_PER_REV_45 (STEPS_PER_REV_180 / 4)

#define SLEEP_TIME_MS 20

#define WAIT_RATE_US 1000000 // 1 second in microseconds

//Set the time we started the timer to 0 microseconds
absolute_time_t start_time_US = 0;
//Set display rate to display rate enum to determine how long the timer is set for
absolute_time_t waitRateUS = WAIT_RATE_US;


int step_index = 0; 
uint position = 0;

static bool hasDebounced = false; // flag to track if the button has been debounced

//wave drive sequence for stepper motor
const uint8_t wave_drive_sequence[4][4] = {
    {1, 0, 0, 0},
    {0, 1, 0, 0},
    {0, 0, 1, 0},
    {0, 0, 0, 1}
};

//Function apply_pulse sets the GPIO pins to the specified values to control the stepper motor
void apply_pulse(int in1, int in2, int in3, int in4) {

gpio_put(GPIO_A, in1);
gpio_put(GPIO_B, in2);
gpio_put(GPIO_C, in3);
gpio_put(GPIO_D, in4);

}

//Function rotate_motor rotates the stepper motor in a given direction
void rotate_motor(int stepCount, int direction) {

    for (int i = 0; i < stepCount; i++) {

        step_index += direction;

        if (step_index >= 4) {
            step_index = 0;
        } 

        if (step_index < 0) {
            step_index = 3;
        } 

        apply_pulse(wave_drive_sequence[step_index][0],
                    wave_drive_sequence[step_index][1],
                    wave_drive_sequence[step_index][2],
                    wave_drive_sequence[step_index][3]);

        sleep_ms(SLEEP_TIME_MS); 
    }

    apply_pulse( 0, 0, 0, 0); //resets the GPIO pins to 0 after the motor has rotated

}

//Function startSwTimer initializes the start time of the timer to the current time in microseconds
void startSwTimer() {
    //initializes start time global variable to current time
    start_time_US = get_absolute_time();

}

//Function isTimeElapsed checks current time and returns true if 1 second has elapsed since the last time the timer was started
bool isTimeElapsed() {

    //gets the current time in microseconds
    absolute_time_t current_time = get_absolute_time();

    //checks if the difference between the current time and the start time is greater than the display rate 
    if (absolute_time_diff_us(start_time_US, current_time) >= waitRateUS) {

        return true;

    } else {

        return false;
    }
}

//Main function initializes GPIO pins, sets up the button, and adjusts the stepper motor position based on button presses
int main(){
    stdio_init_all();

    //initialize GPIO pins and set to output
    gpio_init(GPIO_A);
    gpio_init(GPIO_B);
    gpio_init(GPIO_C); 
    gpio_init(GPIO_D); 

    gpio_set_dir(GPIO_A, GPIO_OUT);
    gpio_set_dir(GPIO_B, GPIO_OUT);
    gpio_set_dir(GPIO_C, GPIO_OUT);
    gpio_set_dir(GPIO_D, GPIO_OUT);

    //initialize button pin and set to input
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);

    // Set the initial position of the stepper motor to 0 degrees
    apply_pulse( 0, 0, 0, 0);
    //rotate the stepper motor 180 CCW for "home" position
    rotate_motor(STEPS_PER_REV_180, -1); // Rotate 180 degrees counter clockwise

    //starts timer before entering loop
    startSwTimer();

    position = 0;

    printf("Position = %.2f degrees\n", (float)position);

    while (true) {

    // Check if button is pressed 
    if (gpio_get(BUTTON_PIN) == 0) {

        if (!hasDebounced) { //if the button has not been debounced, wait for debounce time

            sleep_ms(SLEEP_TIME_MS); 

            
            if (gpio_get(BUTTON_PIN) == 0) { //if the button is still pressed after debounce time, set hasDebounced to true and rotate the motor

                hasDebounced = true;

                if (position < 180) {

                    position += 45;

                    rotate_motor(STEPS_PER_REV_45, 1); //rotate 45 degrees clockwise

                } 
                else if (position == 180) {

                    position = 0;

                    rotate_motor(STEPS_PER_REV_180, -1); //if position is 180, rotate to home position CCW
                }

                printf("Position = %.2f degrees\n",(float)position);
            }
        }
    }

    else {
        //if the button is not pressed, reset the debounce flag
        hasDebounced = false;
    }

    // Print position once every second
    if (isTimeElapsed()) {
        printf("Position = %.2f degrees\n",(float)position);

        startSwTimer(); //start timer after one second
    }

}


}
