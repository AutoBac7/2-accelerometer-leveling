#define F_CPU 16000000UL // Define the CPU frequency for delay calculations
#define accel1Address 0x1D // Define the I2C address for the first accelerometer
#define accel2Address 0x1E // Define the I2C address for the second
#define RAD_TO_DEG      57.29578f

#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include "motorHandler.h"
#include "lcdHandler.h"
#include "axisHandler.h"
#include "serialHandler.h"
#include <avr/interrupt.h>
#include <math.h>
#include "qNodes.h"


int angleError1 = 0; // Initialize the angle error variable
int angleError2 = 0; // Initialize the second angle error variable
int angleDesired = 0; // Initialize the desired angle variable
int data1 = 0; // Initialize the first accelerometer data variable
int data2 = 0; // Initialize the second accelerometer data variable
int servoA = 0; // Initialize the servo A variable
int servoB = 0; // Initialize the servo B variable
extern int xax1, xax2, yax1, yax2, zax1, zax2; // Y-axis reading from the first accelerometer
int maths(int servo); // Function prototype for the maths function

ISR(TWI_vect) {
    // Handle I2C interrupt
    // This function will be called when an I2C event occurs
    // You can implement your I2C communication logic here
    //Might remove
}

int main(void)
{

    PRR = (1 << PRTIM2) | (1 << PRTIM0) | (1 << PRTIM1) | (1 << PRTWI); // Disable Timer2, Timer0, and Timer1 to save power
    SREG |= (1 << SREG_I); // Enable global interrupts
    
    uart_init(); // Initialize UART for serial communication
    message_init();
    messageTXT("Press to start"); 
    while (1) {
        if (PIND & (1 << PIND3)) { // Check if the button is pressed
            break; // Exit the loop if the button is pressed
        }
        // could have LEDS flash or something here to indicate waiting for button press
    }
    motor_init(); // Initialize the motor
    init_Comms(); // Initialize I2C communication
    init_AxisHandler(accel1Address, accel2Address); // Initialize the axis handler with the addresses of the two accelerometers
    Queue q;
    queue_init(&q);
    while (1) {
        
        servoA = maths(SERVO_x); // Calculate the desired angle based on accelerometer data
        servoB = maths(SERVO_y); // Calculate the desired angle based on accelerometer data

        messageAng(angleDesired); // Display the actual angle on the LCD
        servoSetAngle(SERVO_x, servoA); // Update the servo position based on the actual angle
        servoSetAngle(SERVO_y, servoB); // Update the servo position based on the actual angle

    }

    return 0;
}

int maths(int servo){

    angleCalculation(); // Calculate the angle based on accelerometer data

    // calculate the rotating vector from the two accelerometers data
    

    if (servo == SERVO_x) {
        angleError1 = 0;
        return angleError1; // Return the actual angle for servo A
    } else {
        angleError2 = 0;
        return angleError2; // Return the actual angle for servo B
    }

}




