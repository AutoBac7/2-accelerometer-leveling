#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include <i2cmaster.h> 
#include "axisHandler.h"
#include "lcd.h"
// here the maths for calculating the angle change of the board from the two Axeleromiters
// inlcuded will be the I2C comunication between the two Axeleromiters and the main board
#define 	I2C_READ 1
#define 	I2C_WRITE 0


void initComms(int i2cFrequency) {
    // Initialize I2C communication
    PRR &= ~(1 << PRTWI); // Enable TWI (I2C) module
    TWBR = i2cFrequency; // Set the I2C clock frequency
    TWCR = (1 << TWEN) | (1 << TWIE) | (1 << TWEA); // Enable TWI (I2C) interface and interrupt
    if ( TWSR != 0xF8 ) { // Check if TWI is ready
        messageTXT("I2C not ready"); // Display error message on LCD
        _delay_ms(1000); // Wait for a second
        initComms(i2cFrequency); // Retry initialization if not ready
    }
    i2c_init(); 
    messageTXT("I2C ready");
    _delay_ms(500); // Wait for a second
}

void initAxisHandler(int accel1Address, int accel2Address) {
    
    // Initialize I2C communication with the accelerometers
    // Set up necessary registers and configurations for the accelerometers
}

int readAccelerometerData() {
    // Read data from the accelerometers via I2C
    // Process the raw data to obtain meaningful values (e.g., acceleration in X, Y, Z axes)
    // Return the processed data
    return 0; // Placeholder return value
}

int calculateAngleChange(int accelData1, int accelData2) {
    // Read data from the two accelerometers via I2C
    // Perform calculations to determine the angle change based on the accelerometer readings
    // Return the calculated angle change
    return 0; // Placeholder return value
}


