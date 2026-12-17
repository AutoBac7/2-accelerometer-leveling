#ifndef AXISHANDLER_H
#define AXISHANDLER_H

#include "qNodes.h"

/*         //                                                                                             \\
          //                                                                                               \\
         //   This is the header file for the axis handler, this allows other files to call the functions   \\
        //                                      contained within                                             \\
        \\                                                                                                   //
         \\                                                                                                 //
          \\                                                                                               //           */


            // Public Macros
#define I2C_FREQUENCY 100000        // Define the I2C frequency (100 kHz), set in twimaster.c as SCL_CLOCK
#define RAD_TO_DEG 57.29578f       // look up for quick conversion
#define FULL_TURN 360.0f          // 360' turns
#define HALF_TURN 180.0f         // 180' turn
#define I2C_FREQUENCY 1000    // Define the I2C frequency (100 kHz), set in twimaster.c as SCL_CLOCK 1kHz
#define I2C_READ 1             //
#define I2C_WRITE 0           // save us from magic numbers
                                    // Acceleromiter registers
#define LIS_WHO_AM_I       0x0F             // identity register
#define LIS_WHO_AM_I_ID    0x44            //  always returns
#define LIS_CTRL1          0x20           //   data rate and mode
#define LIS_CTRL2          0x21          //    block data update and address auto-increment
#define LIS_CTRL6          0x25         //     full scale
#define LIS_OUT_X_L        0x28        //      first of the six output bytes (X, Y, Z, low byte first)
#define LIS_CTRL1_100HZ_HP 0x54       // 100 Hz, high-performance mode (14-bit)
#define LIS_CTRL2_BDU_INC  0x0C      // BDU = 1 (low/high bytes from the same sample), IF_ADD_INC = 1
#define LIS_CTRL6_2G       0x00     // +-2 g full scale
#define ACC_COUNTS_PER_G   4098.0f // 14-bit at +-2 g is 0.244 mg per count



typedef enum {
    ax1 = 0x30,         // accelerometer A: 7-bit address 0x18 (SA0 tied low) shifted left one bit
    ax2 = 0x32         //  accelerometer B: 7-bit address 0x19 (SA0 tied high) shifted left one bit
} axel_channel_t;

                //Public Declerations and variables

                                      // 
#define AVG_SAMPLES        2         //  moving-average length, held in the qNodes queues (must be < 10)
#define PIVOT_FRACTION     0.5f     //   where the pivot is along the rod: 0 = at A, 1 = at B, 0.5 = centre
#define AGREE_LIMIT_DEG    10.0f   //    A and B must agree on roll to within this, or a sensor is experiencing issues
#define TRUST_MIN_G        0.85f  //     total acceleration must stay near 1 g for the tilt to be trusted
#define TRUST_MAX_G        1.15f //      helps avoid large movements the system cant handle

                                     // angleCalculation() return values, indicates health
#define ACC_OK             0        // All good
#define ACC_A_FAILED       1       //  sensor A did not answer
#define ACC_B_FAILED       2      //   sensor B did not answer

                                                       // Results of the last angleCalculation(), defined in axisHandler.c
extern float angleError;                              //  roll seen by B minus roll seen by A, degrees (should be close to 0)
extern float tiltX;                                  //   tilt of the rod about x (roll), degrees, corrected by Servo X
extern float tiltY;                                 //    tilt of the rod about y (pitch), degrees, corrected by Servo Y
extern uint8_t accelTrusted;                       //     1 when the total acceleration is close to 1 g (rod not being shaken)
extern uint8_t sensorsAgree;                      //      1 when A and B agree on roll to within AGREE_LIMIT_DEG
extern Queue xax1, xax2, yax1, yax2, zax1, zax2; //       last AVG_SAMPLES readings of each axis


                        // Prototyping the functions, not including static types
void init_Comms(void);
                        // First set up of the I2C communication with the accelerometers
uint8_t init_AxisHandler(uint8_t ad1, uint8_t ad2);
                        // Calculates the angles from the accelerometers
uint8_t angleCalculation(void);

#endif // AXISHANDLER_H
