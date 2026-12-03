#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <util/delay.h>
#include <i2cmaster.h> 
#include "axisHandler.h"
#include "lcdHandler.h"
#include "qNodes.h"
// here the maths for calculating the angle change of the board from the two Axeleromiters
// inlcuded will be the I2C comunication between the two Axeleromiters and the main board

static int16_t *x,*y,*z = 0;
static int16_t x1,y1,z1,x2,y2,z2 = 0;
float angleError = 0.0f;
Queue xax1, xax2, yax1, yax2, zax1, zax2 = {0};

void init_Comms() {
    i2c_init(); // Initialize I2C communication
    messageTXT("I2C Ready"); // Display a message on the LCD indicating that I2C is ready
}

uint8_t init_AxisHandler(int ad1, int ad2) {
    _delay_ms(100); // Delay to allow the accelerometers to power up


    // Initialize I2C communication with the accelerometers
    // Set up necessary registers and configurations for the accelerometers
}

static void readAccelerometerData(axel_channel_t ch, int16_t *x, int16_t *y, int16_t *z) {

    uint8_t b[6];
    if (i2c_start(ch + I2C_WRITE)) { i2c_stop(); return 1; } /* no ACK */
    i2c_write(0x28);                       /* OUT_X_L, auto-increment */
    i2c_rep_start(ch + I2C_READ);
    for (uint8_t i = 0; i < 5; i++) b[i] = i2c_readAck();
    b[5] = i2c_readNak();
    i2c_stop();
    *x = (int16_t)((b[1] << 8) | b[0]) >> 2;   /* 14-bit */
    *y = (int16_t)((b[3] << 8) | b[2]) >> 2;
    *z = (int16_t)((b[5] << 8) | b[4]) >> 2;


}

void angleCalculation() {
    //calculate the change in angle based on compairing the two axelerometers data
    //this will be done by using the x,y,z values from each axelerometer and
    readAccelerometerData(ax1,0,0,0);
    queue_enqueue(&xax1, *x);
    queue_enqueue(&yax1, *y);
    queue_enqueue(&zax1, *z);
    readAccelerometerData(ax2,0,0,0);
    queue_enqueue(&xax2, *x);
    queue_enqueue(&yax2, *y);
    queue_enqueue(&zax2, *z);

    // Signed roll-angle difference between the two accelerometers, in degrees.
    y2 = queue_dequeue(&yax2, &y2) ? y2 : 0;
    z2 = queue_dequeue(&zax2, &z2) ? z2 : 0;
    y1 = queue_dequeue(&yax1, &y1) ? y1 : 0;
    z1 = queue_dequeue(&zax1, &z1) ? z1 : 0;

    angleError = (atan2f((float)y2, (float)z2) -
                  atan2f((float)y1, (float)z1)) * 57.2957795f;
    if (angleError > 180.0f) angleError -= 360.0f;
    else if (angleError < -180.0f) angleError += 360.0f;
}

ISR(TWI_vect) {
    // Handle I2C interrupt
    // This function will be called when an I2C event occurs
    // You can implement your I2C communication logic here
    //Might remove
}

