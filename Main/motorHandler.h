#ifndef MOTORHANDLER_H 
#define MOTORHANDLER_H 

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>


typedef enum {
    SERVO_x = 0,    // OC1A, PB1, Uno pin 9
    SERVO_y = 1     // OC1B, PB2, Uno pin 10
} servo_channel_t;


// Servo pulse configuration constants
#define SERVO_TIMER_TOP 39999u   // 50Hz frequency, 16MHz clock, prescaler 8
#define SERVO_TICKS_PER_US 2u        // Each tick of the timer corresponds to 2 microseconds (16MHz / 8 prescaler)
#define SERVO_CENTRE_US 1500u      // Centre position pulse width in microseconds
#define SERVO_ANGLE_MAX_DEG  270u
#define SERVO_MIN_US 500u          // Minimum pulse width in microseconds
#define SERVO_MAX_US 2500u         // Maximum pulse width in microseconds

// Configure timer 1 for fast PWM, Pins PB1 and PB2, 50Hz frequency, 16MHz clock, prescaler 8
void motor_init(void);

// Set the angle for a given servo channel in degrees. The angle must be between 0 and SERVO_ANGLE_MAX_DEG.
void servoSetAngle(servo_channel_t ch, int angle);

// return the current angle for a given servo channel.
uint16_t servoGetAngle(servo_channel_t ch);

#endif // MOTORHANDLER_H 