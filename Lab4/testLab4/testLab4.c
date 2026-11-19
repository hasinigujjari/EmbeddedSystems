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

const uint  GPIO_ROW[8] = {18, 16, 15, 17, 13, 10, 12, 9};
const uint GPIO_COL[8] = {21, 8, 7, 14, 6, 22, 20, 19};

#define ADC_SHIFT 9     //shift right by 9 to convert 12-bit ADC value to 8-bit value (0-255) for 8x8 matrix

volatile bool time_called = false;

bool timer_cb(struct repeating_timer *t) {
    time_called = true;

    return true;    // keep repeating
}
//Function initializeMatrix initializes the GPIO pins for the LED matrix

void initializeMatrix(void) {
       

    for (int i = 0;i < 8; i++) {
        gpio_init(GPIO_ROW[i]);
        gpio_init(GPIO_COL[i]);
        gpio_set_dir(GPIO_ROW[i], GPIO_OUT); //set the GPIO pins as output
        gpio_set_dir(GPIO_COL[i], GPIO_OUT); //set the GPIO pins as output
        gpio_put(GPIO_ROW[i], 0);        // drive it low
        gpio_put(GPIO_COL[i], 1);  // drive it high
    
    }   
    
}

//Function updateLEDMatrix updates the LED matrix based on the row and column values passed to it

void updateLEDMatrix(uint16_t row, uint16_t col) {
    for (int i = 0; i < 8; i++) {
        gpio_put(GPIO_ROW[i], 0);

        for (int i = 0; i< 8; i++) {
            gpio_put(GPIO_COL[i], 1);
        }
    }

    gpio_put(GPIO_ROW[row], 1);
    gpio_put(GPIO_COL[col], 0);
}

//Main function initializes the ADC, sets up the repeating timer, and continuously reads the joystick inputs to update the LED matrix
int main() {

    stdio_init_all();

    adc_init();
    adc_gpio_init(X_GPIO); //initialize the GPIO pin for the X-axis Joystick input
    adc_gpio_init(Y_GPIO); //initialize the GPIO pin for the Y-axis Joystick input


    //initialize the LED matrix
    initializeMatrix();

    //set up and add the repeating timer
    struct repeating_timer timer;
    add_repeating_timer_ms(TIMER_MS, timer_cb, NULL, &timer);

    //main loop continuously reads the joystick inputs and updates the LED matrix

    while (true) {
        //if the timer callback has been called, read the joystick inputs and update the LED matrix
        if (time_called) {
           time_called = false; //put it back to false


            //select X_input adc to read it
            adc_select_input(X_INPUT); 
            uint16_t x_adc = adc_read();       

            //select Y_input adc to read it
            adc_select_input(Y_INPUT);
            uint16_t y_adc = adc_read();
            
            //shift from 12 bits to 8 bits to keep only significant ones
            uint16_t row = x_adc >> ADC_SHIFT;
            uint16_t col = y_adc >> ADC_SHIFT;

            //update display
            updateLEDMatrix(row, col);
    
        }  
    
     } 

}




