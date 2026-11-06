//Author: Hasini Gujjari
//date: 11/06/2026
//Written for RBE2020 Hw 3 -- Lab 3 Code prep assignment
//References: Professor Stander's Lecture notes: GPIO interrupts, Hardware Timers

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

#define INPUT_PIN 0

#define DEBOUNCE_TIME_MS 10 //Debounce time in milliseconds


//Defines the bit masks for each of the 7 segments of the LED display 
#define A_MASK 0b00000001 //Bit 0
#define B_MASK 0b00000010 //Bit 1
#define C_MASK 0b00000100 //Bit 2
#define D_MASK 0b00001000 //Bit 3
#define E_MASK 0b00010000 //Bit 4
#define F_MASK 0b00100000 //Bit 5
#define G_MASK 0b01000000 //Bit 6


//Array that defines the state of each segment of the LED display (1 is On, 0 is off)
uint8_t led_state[16]= {
    0b00111111, // 0: a, b, c, d, e, f will be on
    0b00000110, // 1: b, c will be on
    0b01011011, // 2: a,b,g,e,d will be on
    0b01001111, // 3: a, b, g, c, d will be on
    0b01100110, // 4: f, g, b, c will be on
    0b01101101, // 5: a, f, g, c, d will be on
    0b01111101, // 6: a, f, g, e, d, c will be on
    0b00000111, // 7: a, b, c will be on
    0b01111111, // 8: a, b, c, d, e, f, g will be on
    0b01101111, // 9: a, b, c, d, f, g will be on
    0b01110111, // A: a, b, c, e, f, g will be on
    0b01111100, // b: c, d, e, f, g will be on
    0b00111001, // C: a, d, e, f will be on
    0b01011110, // d: b, c, d, e, g will be on
    0b01111001, // E: a, d, e, f, g will be on
    0b01110001  // F: a, e, f, g will be on
};

volatile int step_num = 0; //volatile variable to hold the current step number
volatile bool HasDebounced = false; //volatile variable that updates if the button has been debounced
volatile bool NeedDisplayUpdate = false; //volatile variable that updates if the LED display needs to be updated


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

//Callback function cb_alarm is called when the debounce time has elapsed; it resets HasDebounced and updates step num if button is still pressed.
int64_t cb_alarm(alarm_id_t id, void *user_data) {

    HasDebounced = false; //reset HasDebounced to false after the debounce time has elapsed

    if(gpio_get(INPUT_PIN) == 1) {//button is still pressed after the debounce time has elapsed

        step_num = (step_num+1)%16; //increment step_num and wrap around to 0 after reaching 15

        NeedDisplayUpdate = true; //display needs to be updated after the button press
    }

    return 0; // Return 0 to indicate that the alarm should not be repeated
}

void cb_button(uint gpio, uint32_t events) {

    if (!HasDebounced) { //hasDebounced starts false so it will be true when flipped

        HasDebounced = true;

        add_alarm_in_ms(DEBOUNCE_TIME_MS, cb_alarm, NULL, false); //add an alarm to call cb_alarm after the debounce time has elapsed
    }
}

//Function init_main initializes the GPIO pins for the LED display and sets up the interrupt for the button press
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
    gpio_init(INPUT_PIN);   
        
    //set the direction of the GPIO pins to output  
    gpio_set_dir(LED_PIN_A, GPIO_OUT);
    gpio_set_dir(LED_PIN_B, GPIO_OUT);
    gpio_set_dir(LED_PIN_C, GPIO_OUT);
    gpio_set_dir(LED_PIN_D, GPIO_OUT);
    gpio_set_dir(LED_PIN_E, GPIO_OUT);
    gpio_set_dir(LED_PIN_F, GPIO_OUT);
    gpio_set_dir(LED_PIN_G, GPIO_OUT); 

    //set input pin direction to input
    gpio_set_dir(INPUT_PIN, GPIO_IN); 

    //set the drive strength of the GPIO pins to 2mA
    gpio_set_drive_strength(LED_PIN_A, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_B, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_C, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_D, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_E, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_F, GPIO_DRIVE_STRENGTH_2MA);
    gpio_set_drive_strength(LED_PIN_G, GPIO_DRIVE_STRENGTH_2MA);


    //sets up the interrupt for the button press on the input pin
    gpio_set_irq_enabled_with_callback(INPUT_PIN, (GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL), true, cb_button);

}


//Main function calls init_main and then enters an infinite loop that checks if the LED display needs to be updated and updates it
int main() {
    
    init_main();

    while (true) {
        
        if (NeedDisplayUpdate) {
            NeedDisplayUpdate = false;
            updateLedState(step_num);
            printf("Button press at %lld ms, step_num %d\n",time_us_64() / 1000, step_num);
        }

    }
    return 0;
}
