#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include <i2cmaster.h> 
#include "axisHandler.h"
#include "lcdHandler.h"
// here the maths for calculating the angle change of the board from the two Axeleromiters
// inlcuded will be the I2C comunication between the two Axeleromiters and the main board
int x,y,z = 0;
int x1, x2, y1, y2, z1, z2 = 0;

void init_Comms() {
    // Initialize I2C communication
    PRR &= ~(1 << PRTWI); // Enable TWI (I2C) module
    TWBR = I2C_FREQUENCY; // Set the I2C clock frequency
    TWCR = (1 << TWEN) | (1 << TWIE) | (1 << TWEA); // Enable TWI (I2C) interface and interrupt
    if ( TWSR != 0xF8 ) { // Check if TWI is ready
        messageTXT("I2C not ready"); // Display error message on LCD
        _delay_ms(1000); // Wait for a second
        init_Comms(); // Retry initialization if not ready
    }
    i2c_init(); 
    messageTXT("I2C ready");
    _delay_ms(500); // Wait for a second
}

void initAxisHandler(int accel1Address, int accel2Address) {
    
    // Initialize I2C communication with the accelerometers
    // Set up necessary registers and configurations for the accelerometers
}

void readAccelerometerData(axel_channel_t ch) {
    x = i2c_start(ch | I2C_READ); // Start I2C communication with the specified accelerometer
    y = i2c_readAck(); 
    z = i2c_readNak();
    i2c_stop();
}

int angleCalculation() {
    //calculate the change in angle based on compairing the two axelerometers data
    //this will be done by using the x,y,z values from each axelerometer and
    readAccelerometerData(ax1);
    x1 = x;
    y1 = y;
    z1 = z;
    readAccelerometerData(ax2);
    x2 = x;
    y2 = y;
    z2 = z;


    
    return 0; // Placeholder return value
}



