#include <avr/io.h>
#include <util/delay.h>
#include <i2cmaster.h> 

#define I2C_FREQUENCY 100000 // Define the I2C frequency (100 kHz)
#define 	I2C_READ 1
#define 	I2C_WRITE 0

void init_Comms();

void initAxisHandler(int accel1Address, int accel2Address);

int readAccelerometerData();

int calculateAngleChange(int accelData1, int accelData2);