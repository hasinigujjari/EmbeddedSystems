//Author: Hasini Gujjari
//date: 11/15/2026
//Written for RBE2020 Hw 4 -- Lab 4 Code prep assignment
//References: Professor Stander's lectures notes
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"
#include "hardware/adc.h"

#define X_GPIO  27 // GPIO pin for X-axis Joystick input
#define Y_GPIO  28 // GPIO pin for Y-axis Joystick input
#define X_INPUT  1    //ADC input channel for X-axis Joystick
#define Y_INPUT   2 //ADC input channel for Y-axis Joystick
#define TIMER_MS  200 //wait time in milliseconds for the timer callback

#define NUM_ROWS   8 //number of rows in the LED matrix
#define NUM_COLS   8  //number of columns in the LED matrix

const uint ROW_GPIO_PINS[8] = {14, 13, 12, 11, 10, 9, 8, 7};     //Rows start at GPIO Pin 14 and go down
const uint COL_GPIO_PINS[8] = {22, 21, 20, 19, 18, 17, 16, 15};     //columns start at GPIO Pin 22 and go down

#define ADC_SHIFT 9     //shift right by 9 to convert 12-bit ADC value to 8-bit value (0-255) for 8x8 matrix


static volatile bool time_called = false;  //variable to indicate that the timer callback has been called

// Function timer_cb is a repeating timer callback that sets the time_called flag to true every TIMER_MS milliseconds

bool timer_cb(struct repeating_timer *t) {
    time_called = true;

    return true;    // keep repeating
}


//Function initializeMatrix initializes the GPIO pins for the LED matrix

void initializeMatrix(void) {
    for (int i = 0; i < 8; i++) {

        gpio_init(ROW_GPIO_PINS[i]); //initialize the GPIO pins for the row
        gpio_init(COL_GPIO_PINS[i]);  //initialize the GPIO pins for the column
        gpio_set_dir(ROW_GPIO_PINS[i], GPIO_OUT); //set the GPIO pins as output
        gpio_set_dir(COL_GPIO_PINS[i], GPIO_OUT); //set the GPIO pins as output
        gpio_set_drive_strength(ROW_GPIO_PINS[i], GPIO_DRIVE_STRENGTH_8MA);
        gpio_set_drive_strength(COL_GPIO_PINS[i], GPIO_DRIVE_STRENGTH_8MA);
        gpio_put(ROW_GPIO_PINS[i], 0);        // drive it low
        gpio_put(COL_GPIO_PINS[i], 1);  // drive it high
    }
}

//Function updateLEDMatrix updates the LED matrix based on the row and column values passed to it

//void updateLEDMatrix(uint16_t row, uint16_t col) {

   // for (int i = 0; i < NUM_ROWS; i++) {
     //   gpio_put(ROW_GPIO_PINS[i], 0);
      //  gpio_put(COL_GPIO_PINS[i], 1);
    
   // }

   // gpio_put(ROW_GPIO_PINS[row], 1);
    //gpio_put(COL_GPIO_PINS[col], 0);

//}

//Main function initializes the ADC, sets up the repeating timer, and continuously reads the joystick inputs to update the LED matrix
//int main() {

    //initialize the stdio and ADC
   // stdio_init_all();

    //adc_init();
    //adc_gpio_init(X_GPIO); //initialize the GPIO pin for the X-axis Joystick input
    //adc_gpio_init(Y_GPIO); //initialize the GPIO pin for the Y-axis Joystick input


    //initialize the LED matrix
    //initializeMatrix();

    //set up and add the repeating timer
    //struct repeating_timer timer;
    //add_repeating_timer_ms(TIMER_MS, timer_cb, NULL, &timer);

    //main loop continuously reads the joystick inputs and updates the LED matrix

    //while (true) {

        //if the timer callback has been called, read the joystick inputs and update the LED matrix
        //if (time_called) {
          //  time_called = false; //put it back to false


            //select X_input adc to read it
        //adc_select_input(X_INPUT); 
        //uint16_t x_adc = adc_read();       

            //select Y_input adc to read it
        //adc_select_input(Y_INPUT);
        //uint16_t y_adc = adc_read();
            
            //shift from 12 bits to 8 bits to keep only significant ones
        //uint16_t row = x_adc >> ADC_SHIFT;
        //uint16_t col = y_adc >> ADC_SHIFT;

            //update display
        //printf("(%d, %d)", row, col);
        //updateLEDMatrix(row, col);
       // updateLEDMatrix(1,1);
        //}


    int main() {
        stdio_init_all();
        initializeMatrix();

    // Turn on all columns, then activate the first row (index 0).
       for (int i = 0; i < NUM_ROWS; i++) {
            gpio_put(ROW_GPIO_PINS[i], 0);
            gpio_put(COL_GPIO_PINS[i], 0);
        }
            gpio_put(ROW_GPIO_PINS[2], 1);

    // Keep the row lit while debugging.
        while (true) {
        tight_loop_contents();
        } 

    }



