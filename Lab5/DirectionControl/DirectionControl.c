//Author: Hasini Gujjari
//date: 11/20/2026
//Written for RBE2020 Hw 5 -- Lab 5 Code prep assignment
//References: Professor Stander's lectures notes; lab 4


#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"


#define PWM_PIN_A   0     // L293D channel 1A
#define PWM_PIN_B   1     // L293D channel 2A
#define ENABLE_PIN  2     // enable pin for channels 1 and 2
#define SWITCH_PIN  3     // SPDT switch input pin
#define BUTTON_PIN  4     // push button w/ external pull-up pin
#define PWM_INTERNAL_CLK    125000000.0f  
#define PWM_PRR 5000.0f   //PRR given
#define DUTY     0.70f //duty cycle given

//Function main will initialize all pins for input and output and will control motor direction
int main(void) {
    // initialize enable pin and set it to output
    gpio_init(ENABLE_PIN);
    gpio_set_dir(ENABLE_PIN, GPIO_OUT);

    // Initialize switch and button pins and set them to input
    gpio_init(SWITCH_PIN);
    gpio_set_dir(SWITCH_PIN, GPIO_IN);
   
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
  
    // GPIO0 and GPIO1 share one slice (channels A and B) but we are using gpio0 to access slice
    gpio_set_function(PWM_PIN_A, GPIO_FUNC_PWM);
    gpio_set_function(PWM_PIN_B, GPIO_FUNC_PWM);

    //getting slice number
    uint slice = pwm_gpio_to_slice_num(PWM_PIN_A);

    //solve for divider
    float div = PWM_INTERNAL_CLK / (PWM_PRR * 65536.0f);
    if (div < 1.0f)  { //div can't be less than 1 or it will mess up the counts

        div = 1.0f; 
    }
    //solve for TOP value using equation from class-- (counts)
    uint16_t TOP = (uint16_t)((PWM_INTERNAL_CLK/ (div * PWM_PRR)) - 1);

    //set the divider
    pwm_set_clkdiv(slice, div);

    //set top counts to wrap
    pwm_set_wrap(slice, TOP);

    //solve for CC
    uint16_t CC = (uint16_t)(DUTY * (TOP + 1));

    //set each channel level
    pwm_set_chan_level(slice, PWM_CHAN_A, CC);
    pwm_set_chan_level(slice, PWM_CHAN_B, 0);

    //enable the slice
    pwm_set_enabled(slice, true);

    //while loop checks if button is pressed and responds with setting each channel to the appropriate duty cycle; 
    while (true) {
        // Enable does what the SPDT switch does
        gpio_put(ENABLE_PIN, gpio_get(SWITCH_PIN));

        //
        if (gpio_get(BUTTON_PIN)) {       // not pressed
                
            pwm_set_chan_level(slice, PWM_CHAN_A, CC); //70% duty cycle
            pwm_set_chan_level(slice, PWM_CHAN_B, 0); // logic low level (0% duty cycle)

        } else {                              // pressed
            pwm_set_chan_level(slice, PWM_CHAN_A, 0);   //logic low 
            pwm_set_chan_level(slice, PWM_CHAN_B, CC); //70% duty cycle
        }

    }


}