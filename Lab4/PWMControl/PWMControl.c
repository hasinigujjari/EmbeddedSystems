//Author: Hasini Gujjari
//date: 11/15/2026
//Written for RBE2020 Hw 4 -- Lab 4 Code prep assignment
//References: Professor Stander's lectures notes

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/adc.h"

#define PWM_GPIO            0               //initialize PWM GPIO pin
#define TOP                 4094            // initialize TOP value 
#define TOP_COUNTER         4095.0f         // TOP + 1 (ticks per period, also ADC max)
#define PWM_PRR             10000.0f        // pulse repetition rate in Hz
#define PWM_INTERNAL_CLK    125000000.0f    // Pico W system clock in Hz
#define PWM_PERIOD_US       (1000000.0f / PWM_PRR) //PWM 1 period in microseconds 
#define POTENTIOMETER_GPIO  26 //initialize potentiometer pin
#define POTENT_ADC_INP      0               // GPIO26 = ADC0
#define TIMER_MS            1000                //set repeating timer to 1000 milliseconds
#define ADC_REFV            3.3f                //set reference ovltage of ADC to 3.3 V


static volatile bool time_called = false; //variable to indicate that the timer callback has been called

// Function timer_cb is a repeating timer callback that sets the time_called flag to true every TIMER_MS milliseconds

bool timer_cb(struct repeating_timer *t) {
    time_called = true; //after callback function is called, change variable to true
    return true;    // keep repeating
}

//Main function main() initializes all ADC inputs, gpio potentiometer pins, and adds a timer
int main() {
    stdio_init_all(); 

    adc_init(); //initialize adc
    adc_gpio_init(POTENTIOMETER_GPIO);  //initialize potentiometer gpio 
    adc_select_input(POTENT_ADC_INP);  //select input adc
\
    gpio_set_function(PWM_GPIO, GPIO_FUNC_PWM); 
    uint slice_num = pwm_gpio_to_slice_num(PWM_GPIO);  //get slice number for pwm_gpio
    uint channel = pwm_gpio_to_channel(PWM_GPIO);   //get a channel for the pwm_gpio

   //calculate the fractional div using top counter and pwm PPR
    float div = (float)PWM_INTERNAL_CLK / (PWM_PRR * (TOP_COUNTER));

    pwm_set_clkdiv(slice_num, div); //sets clock divider
    pwm_set_wrap(slice_num, TOP); //sets TOP value (highest num counter will reach)
    pwm_set_chan_level(slice_num, channel, 0);     // start at 0%, sets compare level, controls duty cycle
    pwm_set_enabled(slice_num, true); //starts the counter running

    //add a repeating timer with period of TIMER_MS
    struct repeating_timer timer;
    add_repeating_timer_ms(TIMER_MS, timer_cb, NULL, &timer);

    //The while loop will ensure that everytime the timer runs out, voltage, duty cycle, pulse and ADC will be printed
    while (true) {
        if (time_called) {
            time_called = false; //change back to false

            uint16_t CC = adc_read();     //read raw value of adc             // 0x000 - 0xFFF
            float voltage    = CC * ADC_REFV / TOP_COUNTER;   //convert adc reading to voltage
            float duty_cycle   = CC / TOP_COUNTER * 100.0f; //calculate duty cycle
            float pulse_us   = duty_cycle / 100.0f * PWM_PERIOD_US; //calculate the microseconds it will be on in a period

            pwm_set_chan_level(slice_num, channel, CC);   // level = ADC value

            printf("ADC = 0x%03X, Voltage = %.3fV, Duty Cycle = %.2f%%, Pulse = %.2f usec\n",
                   CC, voltage, duty_cycle, pulse_us);
        }
    }
}
 


