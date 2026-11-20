//Author: Hasini Gujjari
//date: 11/20/2026
//Written for RBE2020 Hw 5 -- Lab 5 Code prep assignment
//References: Professor Stander's lectures notes, lab4

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/adc.h"

#define PWM_GPIO            16
#define TOP                 999
#define TOP_COUNTER         1000.0f          // TOP + 1
#define PWM_PRR             5000.0f          // pulse repetition rate in Hz
#define PWM_INTERNAL_CLK    125000000.0f
#define PWM_PERIOD_US       (1000000.0f / PWM_PRR)
#define POTENTIOMETER_GPIO  26
#define POTENT_ADC_INP      0                // GPIO26 = ADC0
#define TIMER_US            62500            // 62.5 ms
#define ADC_REFV            3.3f
#define ADC_MAX             4095.0f          // 0xFFF

static volatile unsigned int avgCC = 0;
static volatile bool doneWithSixteen = false;  //if the repeated timer ran 16 times
static volatile uint slice_num, channel;  
static volatile unsigned int sumCC = 0;  
static volatile unsigned int  size  = 0;               // shared with the callback

// Repeating timer callback: read ADC every 62.5 ms, every 16 samples average and update PWM

bool timer_cb(struct repeating_timer *t) {

    sumCC += adc_read(); //add the 16 adc readings to a sum variable

    size++; //size refers to the count that the timer is being called

    if (size == 16) { 

        avgCC = (uint16_t)(sumCC >> 4);   // shift for division to calculate voltage average

        uint32_t level = ((uint32_t)avgCC * (TOP + 1)) / 0xFFF; //calculating level = avgCC

        pwm_set_chan_level(slice_num, channel, (uint16_t)level); 

        sumCC = 0; //set sum after 16 times
        size  = 0; //reset size after 16 times

        doneWithSixteen = true; 
    }

    return true;
}
//Main function main() initializes all ADC inputs, gpio potentiometer pins, and adds a timer
int main() {

    stdio_init_all();

    adc_init(); //initialize adc
    adc_gpio_init(POTENTIOMETER_GPIO); //initialize potentiometer gpio
    adc_select_input(POTENT_ADC_INP); //initilizing adc input

    gpio_set_function(PWM_GPIO, GPIO_FUNC_PWM); 
    gpio_set_drive_strength(PWM_GPIO, GPIO_DRIVE_STRENGTH_12MA);

    slice_num = pwm_gpio_to_slice_num(PWM_GPIO); //get slice number for pwm_gpio
    channel   = pwm_gpio_to_channel(PWM_GPIO);  //get a channel for the pwm_gpio

       //calculate the fractional div using top counter and pwm PPR
    float div = PWM_INTERNAL_CLK / (PWM_PRR * TOP_COUNTER);
    pwm_set_clkdiv(slice_num, div); //sets clock divider
    pwm_set_wrap(slice_num, TOP); //sets TOP value (highest num counter will reach)
    pwm_set_chan_level(slice_num, channel, 0); // start at 0%, sets compare level, controls duty cycle
    pwm_set_enabled(slice_num, true); //starts the counter running


    //add a repeating timer with period of TIMER_MS but negative to be exact
    struct repeating_timer timer;
    add_repeating_timer_us(-TIMER_US, timer_cb, NULL, &timer);

    //The while loop will ensure that everytime the timer runs out, voltage, duty cycle, pulse and ADC will be printed if the timer has been called 16 times
    while (true) {

        if (doneWithSixteen) {
            unsigned int avg = avgCC;   // local copy of the volatile

            float voltage    = avg * ADC_REFV / ADC_MAX;

            float duty_cycle = avg / ADC_MAX * 100.0f;

            float pulse_us   = duty_cycle / 100.0f * PWM_PERIOD_US;

            printf("ADC = 0x%03X, Voltage = %.3fV, Duty Cycle = %.2f%%, Pulse = %.2f usec\n",
                   avg, voltage, duty_cycle, pulse_us);

            doneWithSixteen = false;
        }
    }
}