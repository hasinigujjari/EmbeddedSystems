//Author: Hasini Gujjari
//date: 11/30/2026
//Written for RBE2020 Hw 6 -- Lab 6 Code prep assignment
//References: Professor Stander's lectures notes: Motor Shaft encoders; lab 5


#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"


#define TOP_COUNTER         10000.0f          // TOP + 1
#define PWM_PRR             5000.0f          // pulse repetition rate in Hz
#define PWM_INTERNAL_CLK    125000000.0f
        
#define PWM_PIN_A               21 //In 1 connected to gpio 21
#define PWM_PIN_B               20 //In 2 connected to gpio 20
#define PWM_INPUT               1 //PWM input = gpio 1
#define INIT_STEPS              50 //initial step count
#define STEP_SIZE_CC            (TOP_COUNTER/INIT_STEPS) //2 percent of top counter

//input slice counting encoder pulses
static uint freq_slice;

//Function init_counter() initializes the input slice and configures it to count rising edges with counter
void init_counter() {
    //Get the slice number of the PWM input
    freq_slice = pwm_gpio_to_slice_num(PWM_INPUT);

    //connect the gpio to the PWM module
    gpio_set_function(PWM_INPUT, GPIO_FUNC_PWM);

    //get the default PWM config
    pwm_config cfg = pwm_get_default_config();

    //set PWM to count on rising edges
    pwm_config_set_clkdiv_mode(&cfg, PWM_DIV_B_RISING);

    //set clock divider to 1 to count every edge
    pwm_config_set_clkdiv(&cfg, 1.0f);

    //initialize configure but set counter to false to not start yet
    pwm_init(freq_slice, &cfg, false);

    //make sure it is disabled
    pwm_set_enabled(freq_slice, false);

    //initialize counter to 0
    pwm_set_counter(freq_slice, 0);

}

//Function main() initializes the output channels, gets the encoder count from input and prints an X-Y graph 
int main(){
    stdio_init_all();

    //pwm output
    gpio_set_function(PWM_PIN_A, GPIO_FUNC_PWM);
    gpio_set_function(PWM_PIN_B, GPIO_FUNC_PWM);

    //getting slice number
    uint slice = pwm_gpio_to_slice_num(PWM_PIN_A);

    uint chan_a = pwm_gpio_to_channel(PWM_PIN_A);
    uint chan_b = pwm_gpio_to_channel(PWM_PIN_B);

    //solve for divider
    pwm_set_clkdiv(slice, 2.5);
    pwm_set_wrap(slice, 9999);


    //set each channel level to duty cycle being 0
    pwm_set_chan_level(slice, chan_a, 0);
    pwm_set_chan_level(slice, chan_b, 0);

    //enable the slice
    pwm_set_enabled(slice, true);

    //initialize the counter
    init_counter();

    
    while (true) {
        for(uint32_t CC = 0; CC<=TOP_COUNTER; CC+= STEP_SIZE_CC) {
            //write the current CC value to PWM output
            pwm_set_chan_level(slice, chan_a, CC);
            pwm_set_chan_level(slice, chan_b, 0);

            //wait 1 second for speed to stabilize
            sleep_ms(1000);

            //clear PWM input count 
            pwm_set_counter(freq_slice, 0);

            //enable pwm input 
            pwm_set_enabled(freq_slice, true);


            //wait 1 second
            sleep_ms(1000);

            //disable pwm input counter
            pwm_set_enabled(freq_slice, false);

            //read the value for counts in input
            uint32_t encoder_count = pwm_get_counter(freq_slice);

            //print values to create an CC-Count plot
            printf(">cc:%u>encoder:%u|xy\n", CC, encoder_count);


        }
    }
}
