#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>

#define F_CPU 16000000UL // Define the CPU frequency for delay calculations
#define I2C_READ 1
#define I2C_WRITE 0
#define I2C_FREQUENCY 100000 // Define the I2C frequency (100 kHz)

#define SERVO_A 0
#define SERVO_B 1

int angleActual = 0; // Initialize the actual angle variable
int angleDesired = 0; // Initialize the desired angle variable



int main(void)
{
    PRR = (1 << PRTIM2) | (1 << PRTIM0) | (1 << PRTIM1) | (1 << PRTWI); // Disable Timer2, Timer0, and Timer1 to save power
    SREG |= (1 << SREG_I); // Enable global interrupts
    
    messageInit();
    messageTXT("Press to start"); 
    while (1) {
        if (PIND & (1 << PIND2)) { // Check if the button is pressed
            break; // Exit the loop if the button is pressed
        }
        // could have LEDS flash or something here to indicate waiting for button press
    }
    motor_init(); // Initialize the motor
    initComms(I2C_FREQUENCY); // Initialize I2C communication
    initAxisHandler(0x1D, 0x1E); // Initialize the axis handler with the addresses of the two accelerometers

    while (1) {

        messageAng(&angleActual); // Display the actual angle on the LCD
        servoSetAngle(SERVO_A, angleActual); // Update the servo position based on the actual angle
        servoSetAngle(SERVO_B, angleActual);

    }

    return 0;
}




