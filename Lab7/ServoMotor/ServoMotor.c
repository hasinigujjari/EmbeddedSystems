 //Author: Hasini Gujjari
//date: 12/5/26
//Written for RBE2020 Hw 7 -- Lab 7 Code prep assignment
//References: Professor Stander's lecture on Servo Motors, and example MP6050 code
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define SERVO_PIN 1 // GPIO pin for the servo motor
#define STEPS_PER_G 16384.0f //raw measurements counts per g for the MPU6050 sensor +=2g config 
#define READ_RATE_MS 100 // Read rate in milliseconds
#define SERVO_RIGHT_MOST_US 2000 // 2ms pulse for the rightmost position
#define SERVO_LEFT_MOST_US 1000 // 1ms pulse for the leftmost position
#define DIV 125.0f // PWM clock divider
#define TOP 19999 // PWM wrap value for a 20ms period
#define START_POS 1500 // Initial position of the servo (1.5ms pulse)
#define WAIT_RATE_US 100000 // Wait rate in microseconds (100ms)


const uint8_t MPU6050_address = 0x68; // I2C address of the MPU6050 sensor
const uint8_t PWR_MGMT_1 = 0x6B; // Power management register address
const uint8_t ACCEL_XOUT_H = 0x3B; // Accelerometer register address for the Y-axis high byte
const uint8_t ACCEL_CONFIG = 0x1C; // Accelerometer configuration register address

static uint slice_num; //pwm input counter
absolute_time_t start_time_US; //variable to store the start time of the software timer



const uint SDA = 18;
const uint SCL = 19;

// Initialize timer
void startSwTimer() {
     start_time_US = get_absolute_time();
}

bool isTimeElapsed() {

    absolute_time_t current_time = get_absolute_time();

    if (absolute_time_diff_us(start_time_US, current_time)>= WAIT_RATE_US) {
        return true;
    }

    return false;
}

//function initializeMPU6050 initializes the MPU6050 sensor by setting up I2C communication and waking up the sensor from sleep mode
void initializeMPU6050() {
    //initialze I2C
    i2c_init(i2c0, 400000); // Initialize I2C at 400kHz
    gpio_set_function(SDA, GPIO_FUNC_I2C); // Set GPIO 4 as I2C SDA
    gpio_set_function(SCL, GPIO_FUNC_I2C); // Set GPIO 5 as I2C SCL

    
    uint8_t data[] = {PWR_MGMT_1, 0x00};
    uint8_t accel_config[2] = {ACCEL_CONFIG, 0x00}; // Set accelerometer range to ±2g
    i2c_write_blocking(i2c0, MPU6050_address, data, 2, false); //writing 0 clears sleep bit and wakes up the MPU6050
    i2c_write_blocking(i2c0, MPU6050_address, accel_config, 2, false); // Set the accelerometer range to ±2g

}

//function readAccelY reads the Y-axis acceleration from the MPU6050 sensor and returns it in g
float readAccelY() {

    uint8_t accel_data[2];
    i2c_write_blocking(i2c0, MPU6050_address, &ACCEL_XOUT_H, 1, true); // Set the register pointer to ACCEL_YOUT_H
    i2c_read_blocking(i2c0, MPU6050_address, accel_data, 2, false); // Read 2 bytes of accelerometer data

    int16_t ay = (accel_data[0] << 8) | accel_data[1]; // Combine the two bytes into a single 16-bit value with bit shift and or operation
    return (float)ay / STEPS_PER_G; // Convert to g
}

//function initializePWMServo initializes the PWM for the servo motor
void initializePWMServo() {

    gpio_set_function(SERVO_PIN, GPIO_FUNC_PWM); // Set the servo pin to PWM function

    slice_num = pwm_gpio_to_slice_num(SERVO_PIN); // Get the PWM slice number for the servo pin

    pwm_set_clkdiv(slice_num, DIV); // Set the PWM clock divider to 64

    pwm_set_wrap(slice_num, TOP); // Set the PWM wrap

    pwm_set_chan_level(slice_num, PWM_CHAN_A, START_POS); // Set the PWM duty cycle to 1.5ms

    pwm_set_enabled(slice_num, true); // Enable the PWM output
}

// Function servoMovement sets the duty cycle of the servo based on the Y-axis acceleration
int servoMovement(float accelY) {
    //pulse = 1000ay + 1500 linear relationship between ay and pulse width
    float pulse = (accelY * 1000) + 1500;

    pwm_set_chan_level(slice_num, PWM_CHAN_A, (uint16_t)pulse); // Set the PWM duty cycle based on the pulse
    return (uint16_t)pulse;
}
 
//Main function initialize the MPU6050 sensor, the PWM for the servo motor, starts the software timer, and reads/prints the Y-axis acceleration every 100ms
int main(){
    stdio_init_all();

    initializeMPU6050(); // Initialize the MPU6050 sensor

    initializePWMServo(); // Initialize the PWM for the servo motor

    startSwTimer(); // Start the software timer


    while (true) {
        float ay_in_g = readAccelY(); // Read the Y-axis acceleration in g

        uint16_t pulse_Servo = servoMovement(ay_in_g); // Move the servo based on the Y-axis acceleration

        if (isTimeElapsed()) {

            printf("Y-axis Acceleration: %.2f g, Servo Pulse Width: %d us\n", ay_in_g, (float)pulse_Servo); // Print the Y-axis acceleration and servo pulse width

            startSwTimer(); // Restart the timer
        }
       
    }
}
