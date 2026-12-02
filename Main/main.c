#define F_CPU 16000000UL // Define the CPU frequency for delay calculations

#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include "motorHandler.h"
#include "lcdHandler.h"
#include "axisHandler.h"
#include "serialHandler.h"

int angleActual = 0; // Initialize the actual angle variable
int angleDesired = 0; // Initialize the desired angle variable

ISR(TWI_vect) {
    // Handle I2C interrupt
    // This function will be called when an I2C event occurs
    // You can implement your I2C communication logic here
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
    initAxisHandler(0x1D, 0x1E); // Initialize the axis handler with the addresses of the two accelerometers

    while (1) {

        messageAng(angleActual); // Display the actual angle on the LCD
        servoSetAngle(SERVO_A, angleActual); // Update the servo position based on the actual angle
        servoSetAngle(SERVO_B, angleActual);

    }

    return 0;
}




