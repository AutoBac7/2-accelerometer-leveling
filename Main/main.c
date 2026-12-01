#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>



int angleActual = 0; // Initialize the actual angle variable
int angleDesired = 0; // Initialize the desired angle variable



int main(void)
{
    SREG |= (1 << SREG_I); // Enable global interrupts
    messageInit();
    message("Waiting...");
    motor_init(); // Initialize the motor

    while (1) {

        message(&angleActual); // Display the actual angle on the LCD
        Servo(angleActual); // Update the servo position based on the actual angle


    }

    return 0;
}


