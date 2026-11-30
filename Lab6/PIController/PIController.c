//Author: Hasini Gujjari
//date: 11/30/2026
//Written for RBE2020 Hw 6 -- Lab 6 Code prep assignment
//References: Professor Stander's lectures notes: 15-18; lab 5


#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define GPIO_PUSH   16 //push button gpio

#define CPR 64 //counts per revolution
#define RPM_SETPOINT 100 //RPM
#define TIMER_MS 200 //wait time for timer in ms
#define ENC_COUNT_100 (RPM_SETPOINT * CPR * (TIMER_MS / 1000.0f) / 60.0f) //gives set counts for encoder


#define PWM_PRR             5000.0f          // pulse repetition rate in Hz
#define PWM_INTERNAL_CLK    125000000.0f
        
#define PWM_PIN_A               0 //channel A connected to gpio 0
#define PWM_PIN_B               1 //channel B connected to gpio 1
#define PWM_INPUT               3 //PWM input = gpio 3

#define KP                  50.0f //will tune in lab
#define KI                  0.0f //start with it being 0

static uint freq_slice; //pwm input counter
static uint32_t current_cc; //contains current cc value
static  uint slice; //pwm slice
static float ierror = 0.0f;


static volatile bool printFlag = false;  //print flag boolean
static volatile bool PI_reset = false; //PI controller reset flag
static volatile uint32_t savedCC;
static volatile uint32_t savedCount;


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

//Function timer_cb() is a callback function that resets CC and error if controller is reset, and also updates and saves CC 
bool timer_cb(repeating_timer_t*rt) {
    //disable the PWM input counter
    pwm_set_enabled(freq_slice, false);
    //reading encoder count value
    uint32_t encoder_count = pwm_get_counter(freq_slice);

    //if PI controller is reset, set CC and integrated error to 0
    if (PI_reset) {

        current_cc= 0;

        float ierror = 0.0;
    } else {
        //calculate error: set - actual
        float error = ENC_COUNT_100 - encoder_count; 

        float p_out = KP * error; //proportional term

         error += error; //add error to integrated error

        float iout = ierror* KI; //integral term

        float next_cc = (uint16_t) current_cc + p_out + iout; //new CC value after error caculations

        pwm_set_chan_level(slice, PWM_CHAN_A, next_cc); //update CC value 

        current_cc = next_cc; //save CC value
    }

    if(!printFlag) { //if printFlag is false, save CC value and encoder counts into seperate variables

        savedCC = current_cc;
        savedCount = encoder_count;
        printFlag = true; //time to print
    }

    //clear and restart the counter
    pwm_set_counter(freq_slice, 0);
    pwm_set_enabled(freq_slice, true);
 
return true;
    
}


//Function main initializes all pwm outputs and inputs, adds a repeating timer and ensures statements are printed depending on button press status
int main(){

    stdio_init_all();

    gpio_init(GPIO_PUSH);
    gpio_set_dir(GPIO_PUSH, GPIO_IN);
    
     //pwm output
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


    //set each channel level to duty cycle being 0
    pwm_set_chan_level(slice, PWM_CHAN_A, 0);
    pwm_set_chan_level(slice, PWM_CHAN_B, 0);

    //enable the slice
    pwm_set_enabled(slice, true);

    //initialize counter 
    init_counter();
    pwm_set_enabled(freq_slice, true); 

    //add a repeating timer with timer of 200 ms
    repeating_timer_t timer;    
    add_repeating_timer_ms(-TIMER_MS, timer_cb, NULL, &timer);

    while (true) {
        if(gpio_get(GPIO_PUSH) == 0) { //if button is pressed
            PI_reset = true; //reset controller
        } else {
            PI_reset = false;
        }

        if(printFlag) { //if we need to print
            float rpm = ((float)savedCount*CPR * (TIMER_MS / 1000.0f)) / 60.0f;
            printf(">rpm:%.2f\n>count:%u\n>cc:%u\n", rpm, savedCount, savedCC); //print statement

            printFlag = false; //reset print flag
        }



        
    }
}
