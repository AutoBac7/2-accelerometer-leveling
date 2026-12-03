#include <avr/io.h>
#include <util/delay.h>
#include <i2cmaster.h> 

#define I2C_FREQUENCY 100000 // Define the I2C frequency (100 kHz)
#define 	I2C_READ 1
#define 	I2C_WRITE 0

typedef enum {
    ax1 = 0011000,    // these should be the two axelerometers address on the I2C bus
    ax2 = 0011001     // 
} axel_channel_t;

void init_Comms();

void initAxisHandler(int accel1Address, int accel2Address);

void readAccelerometerData(axel_channel_t ch);
