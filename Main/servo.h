#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

typedef enum {
    SERVO_A = 0,    /* OC1A, PB1, Uno pin 9  */
    SERVO_B = 1     /* OC1B, PB2, Uno pin 10 */
} servo_channel_t;


/*
 * Servo pulse configuration constants
 */
#define SERVO_MIN_US      500u
#define SERVO_MAX_US      2500u
#define SERVO_CENTRE_US   1500u

// The maximum angle of the servo in degrees. This is used to calculate the pulse width for a given angle.
#define SERVO_ANGLE_MAX_DEG  270

// Configure timer 1 for fast PWM, Pins PB1 and PB2, 50Hz frequency, 16MHz clock, prescaler 8
#define SERVO_TIMER_PRESCALER 8
void servo_init(void);

// Set the pulse width for a given servo channel in microseconds. The pulse width must be between SERVO_MIN_US and SERVO_MAX_US.
void servoSetAngle(servo_channel_t ch, uint16_t angle);

// return the current pulse width for a given servo channel in microseconds.
uint16_t servoGetAngle(servo_channel_t ch);

#endif /* SERVO_H */