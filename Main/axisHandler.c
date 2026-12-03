/*         //                                                                                             \\
          //                                                                                               \\
         //     here be the maths for calculating the angle change of the board from the two Axeleromiters  \\
        //         inlcuding the I2C comunication between the two Axeleromiters and the main board           \\
        \\                                                                                                   //
         \\                                                                                                 //
          \\                                                                                               //           */

#ifndef F_CPU
#define F_CPU 16000000UL    // 16 MHz clock, so _delay_ms() is the right length in this file
#endif

#define RAD_TO_DEG      57.29578f
#define FULL_TURN 360.0f
#define HALF_TURN 180.0f
                     
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <util/delay.h>
#include "i2cmaster.h"
#include "axisHandler.h"
#include "lcdHandler.h"
#include "qNodes.h"

static uint8_t addrA = ax1, addrB = ax2;                    // I2C addresses, set by init_AxisHandler()
static int16_t x1,y1,z1,x2,y2,z2 = 0;                      //  smoothed readings: 1 = sensor A, 2 = sensor B
static int32_t sumX1, sumY1, sumZ1, sumX2, sumY2, sumZ2;  //   running totals of what is in each queue
float angleError = 0.0f;                                 //    angle error, starts at 0
float tiltX = 0.0f;                                     //     further Init
float tiltY = 0.0f;
uint8_t accelTrusted = 0;
uint8_t sensorsAgree = 0;
Queue xax1, xax2, yax1, yax2, zax1, zax2 = {0};         // using the custom Queue to store the history of the data

// Write one Axeleromiters register. Returns 0 on success, 1 if the sensor did not answer. 
static uint8_t axWrite(uint8_t addr, uint8_t reg, uint8_t value) {
    if (i2c_start(addr + I2C_WRITE)) {        // asks the I2C bus
        i2c_stop();                          //  stops the I2C message
        return 1;                           //   no answer 
    }                            
    i2c_write(reg);                        // Writes the registers
    i2c_write(value);
    i2c_stop();
    return 0;                            // lets the system know that there was an answer
}

// Read one Axeleromiters register. Returns 0 on success, 1 if the sensor did not answer.
static uint8_t axRead(uint8_t addr, uint8_t reg, uint8_t *value) {
    if (i2c_start(addr + I2C_WRITE)) {  // asks to read the Slave
        i2c_stop();                    //  stops the read request
        return 1;                     //   no answer
    }
    i2c_write(reg);
    i2c_rep_start(addr + I2C_READ);
    *value = i2c_readNak();
    i2c_stop();
    return 0;                       //returns to the system answer recorded
}

        // Check the sensor is an Axeleromiter, then switch it on: 100 Hz, 14-bit, +-2 g.
       //  the check is redundant as there are no other I2C devices.
static uint8_t setupAccelerometer(uint8_t addr) {
    uint8_t id = 0;
    if (axRead(addr, LIS_WHO_AM_I, &id) || id != LIS_WHO_AM_I_ID) {
        return 1;
    }
    axWrite(addr, LIS_CTRL2, LIS_CTRL2_BDU_INC);
    axWrite(addr, LIS_CTRL6, LIS_CTRL6_2G);
    axWrite(addr, LIS_CTRL1, LIS_CTRL1_100HZ_HP);    // the sensor powers up switched off until this
    return 0;
}

void init_Comms() {
    PRR &= ~(1 << PRTWI);    // main() switches the TWI off in PRR, so switch it back on first
    i2c_init();             //  Initialize I2C communication

}

uint8_t init_AxisHandler(uint8_t ad1, uint8_t ad2) {
    uint8_t status = ACC_OK;
    _delay_ms(100);      // Delay to allow the accelerometers to power up

    addrA = ad1;
    addrB = ad2;

    // Empty the smoothing queues, in case this is a retry
    queue_clear(&xax1); queue_clear(&yax1); queue_clear(&zax1);
    queue_clear(&xax2); queue_clear(&yax2); queue_clear(&zax2);
    queue_init(&xax1); queue_init(&yax1); queue_init(&zax1);
    queue_init(&xax2); queue_init(&yax2); queue_init(&zax2);
    sumX1 = sumY1 = sumZ1 = sumX2 = sumY2 = sumZ2 = 0;

     // Initialize I2C communication with the accelerometers
    //  Set up necessary registers and configurations for the accelerometers
    if (setupAccelerometer(addrA)) status |= ACC_A_FAILED;
    if (setupAccelerometer(addrB)) status |= ACC_B_FAILED;
    return status;
}

// Read X, Y and Z in one 6-byte burst. Returns 0 on success, 1 if the sensor did not answer or is switched off.
static uint8_t readAccelerometerData(uint8_t addr, int16_t *x, int16_t *y, int16_t *z) {

    uint8_t b[6];
    if (i2c_start(addr + I2C_WRITE)) { i2c_stop(); return 1; } // no ACK 
    i2c_write(LIS_OUT_X_L);                // OUT_X_L, auto-increment 
    i2c_rep_start(addr + I2C_READ);
    for (uint8_t i = 0; i < 5; i++) b[i] = i2c_readAck();
    b[5] = i2c_readNak();
    i2c_stop();
    *x = (int16_t)((b[1] << 8) | b[0]) >> 2;     // taking the data from the Acelerometers 
    *y = (int16_t)((b[3] << 8) | b[2]) >> 2;    //  and puts them in the Queue
    *z = (int16_t)((b[5] << 8) | b[4]) >> 2;   //   this allows them to be easily handled
    if (*x == 0 && *y == 0 && *z == 0) {
        return 1; // all zero: the sensor lost power and woke up switched off, so it needs setting up again
    }
    return 0;

}

//Add a reading to an axis queue and return the average of the last AVG_SAMPLES readings.
static int16_t smooth(Queue *q, int32_t *sum, int16_t sample) {
    int oldest;
    if (queue_enqueue(q, sample)) {     // takes the oldestsample
        *sum += sample;
    }
    if (q->length > AVG_SAMPLES && queue_dequeue(q, &oldest)) {
        *sum -= oldest;         // drop the oldest reading so the queue holds the newest AVG_SAMPLES
    }
    if (q->length == 0) {       // in the case that the queue is empty return the current sample
        return sample;
    }
    return (int16_t)(*sum / (int32_t)q->length);
}

uint8_t angleCalculation() {
      // calculate the change in angle based on compairing the two axelerometers data
     //  this will be done by using the x,y,z values from each axelerometer and
    //   blending them at the pivot, which cancels the platform's own swinging
    int16_t x, y, z;
    uint8_t status = ACC_OK;

    if (readAccelerometerData(addrA, &x, &y, &z) == 0) {
        x1 = smooth(&xax1, &sumX1, x);    // smooths out the data,
        y1 = smooth(&yax1, &sumY1, y);   //  this helps reduce jitters
        z1 = smooth(&zax1, &sumZ1, z);  //   as well as twichyness
    } else {
        status |= ACC_A_FAILED;         // in the case that there is a problem with the acceleromiter
    }
    if (readAccelerometerData(addrB, &x, &y, &z) == 0) {
        x2 = smooth(&xax2, &sumX2, x);        //
        y2 = smooth(&yax2, &sumY2, y);       //  this is the same as above but for the second
        z2 = smooth(&zax2, &sumZ2, z);      //                  accelerometer
    } else {
        status |= ACC_B_FAILED;            // second fail state
    }
    if (status != ACC_OK) {
        accelTrusted = 0;        // keep the last angles, but do not act on them
        return status;          //  breaks the function to return a failed state, no action taken
    }

     // What a sensor at the pivot would read: A + p(B - A), in g.
    //  The platforms's own rotation adds equal and opposite readings either side of the pivot, so they cancel.
    float fx = ((float)x1 + PIVOT_FRACTION * (float)(x2 - x1)) / ACC_COUNTS_PER_G;
    float fy = ((float)y1 + PIVOT_FRACTION * (float)(y2 - y1)) / ACC_COUNTS_PER_G;
    float fz = ((float)z1 + PIVOT_FRACTION * (float)(z2 - z1)) / ACC_COUNTS_PER_G;

    // Tilt from the direction of gravity, in degrees
    tiltX = atan2f(fy, fz) * RAD_TO_DEG;                           // roll, about x
    tiltY = atan2f(-fx, sqrtf(fy * fy + fz * fz)) * RAD_TO_DEG;   //  pitch, about y
                                                                 //   Yaw is not considered due
                                                                //    to PWM problems, max two for T1
    // Only trust the tilt when the platforms is not being shaken (total close to 1 g)
    float total = sqrtf(fx * fx + fy * fy + fz * fz);
    accelTrusted = (total > TRUST_MIN_G && total < TRUST_MAX_G);

     // Signed roll-angle difference between the two accelerometers, in degrees.
    //  Both are on the same rigid platforms, so this stays near 0, until the sensor drifts, around 70' per hour.
    angleError = (atan2f((float)y2, (float)z2) -
                  atan2f((float)y1, (float)z1)) * RAD_TO_DEG;
    if (angleError > HALF_TURN) angleError -= FULL_TURN;        // handles large changes
    else if (angleError < -HALF_TURN) angleError += FULL_TURN;
    sensorsAgree = (fabsf(angleError) < AGREE_LIMIT_DEG);

    return status;          // returns the status, if it has reached here it is positive
}


