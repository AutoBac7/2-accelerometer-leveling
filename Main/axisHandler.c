#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include <i2cmaster.h> 
#include "axisHandler.h"
#include "lcdHandler.h"
#include "qNodes.h"
// here the maths for calculating the angle change of the board from the two Axeleromiters
// inlcuded will be the I2C comunication between the two Axeleromiters and the main board

static int x,y,z = 0;
Queue xax1, xax2, yax1, yax2, zax1, zax2 = {0};

void init_Comms() {
    i2c_init(); // Initialize I2C communication
    messageTXT("I2C Ready"); // Display a message on the LCD indicating that I2C is ready
}

void init_AxisHandler(int ad1, int ad2) {
    delay_ms(100); // Delay to allow the accelerometers to power up


    // Initialize I2C communication with the accelerometers
    // Set up necessary registers and configurations for the accelerometers
}

static void readAccelerometerData(axel_channel_t ch) {
    x = i2c_start(ch | I2C_READ); // Start I2C communication with the specified accelerometer
    y = i2c_readAck(); 
    z = i2c_readNak();
    i2c_stop();
}

void angleCalculation() {
    //calculate the change in angle based on compairing the two axelerometers data
    //this will be done by using the x,y,z values from each axelerometer and
    readAccelerometerData(ax1);
    queue_enqueue(&xax1, x);
    queue_enqueue(&yax1, y);
    queue_enqueue(&zax1, z);
    readAccelerometerData(ax2);
    queue_enqueue(&xax2, x);
    queue_enqueue(&yax2, y);
    queue_enqueue(&zax2, z);
}



