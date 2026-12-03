#ifndef MOTORHANDLER_H
#define MOTORHANDLER_H

/*         //                                                                                             \\
          //                                                                                               \\
         //  This is the header file for the servo handler, this allows other files to call the functions   \\
        //                                      contained within                                             \\
        \\                                                                                                   //
         \\                                                                                                 //
          \\                                                                                               //           */


typedef enum {
    SERVO_x = 0,    // OC1A, PB1
    SERVO_y = 1     // OC1B, PB2
} servo_channel_t;


                        // Servo pulse configuration constants, should be max PW 2500
#define SERVO_TIMER_TOP 39999u                           // 50Hz frequency, 16MHz clock, prescaler 8: 40000 ticks x 0.5 us = 20 ms
#define SERVO_TICKS_PER_US 2u                           // 2 timer ticks per microsecond (16MHz / 8 prescaler = 2MHz, 0.5 us per tick)
#define SERVO_CENTRE_US 1500u                          // Centre position pulse width in microseconds
#define SERVO_ANGLE_MAX_DEG  270u                     //
#define SERVO_CENTRE_DEG (SERVO_ANGLE_MAX_DEG / 2u)  // 135 degrees = 1500 us = gimbal straight
#define SERVO_MIN_US 500u                           // Minimum pulse width in microseconds
#define SERVO_MAX_US 2500u                         // Maximum pulse width in microseconds

// Configure timer 1 for fast PWM, Pins PB1 and PB2, 50Hz frequency, 16MHz clock, prescaler 8
void motor_init(void);

// Set the angle for a given servo channel in degrees. The angle is clamped to 0 to SERVO_ANGLE_MAX_DEG.
void servoSetAngle(servo_channel_t ch, int angle);

 // Same as servoSetAngle, in tenths of a degree (1352 = 135.2 degrees). Timer1 can move the pulse in
// 0.5 us steps, which is about 0.07 degrees, so whole degrees would waste most of its resolution.
void servoSetAngleTenths(servo_channel_t ch, int tenths);

   // Returns 1 once at the start of each 20 ms servo frame, otherwise 0. Used to run the control loop at 50 Hz.
  // may be removed but keeping it for now, just in case
 //uint8_t motor_frameReady(void);

#endif // MOTORHANDLER_H
