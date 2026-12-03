#ifndef F_CPU
#define F_CPU 16000000UL // 16 MHz clock, so _delay_ms() is the right length in this file
#endif

/*         //                                                           \\
          //                                                             \\
         //     this file holds and handles control of the servos         \\
        //                     as well as handling                         \\
        \\                           the PWM                               //
         \\                                                               //
          \\                                                             //           */



#include <avr/io.h>         
#include <stdint.h>
#include <util/delay.h>
#include <stdio.h>
#include "motorHandler.h"
#include "lcdHandler.h"


                    //private variables for this class only
static uint16_t pulse;


                     // used to convert from micro seconds to timer1 compair regesters
                    //  made writting the code simpler, adds unnecessary overhead
static uint16_t usToOCR(uint16_t pulse_us)
{
    return (uint16_t)(pulse_us * SERVO_TICKS_PER_US - 1u);
}

                    // one time set up of the motors, called once at the start
void motor_init()
{
    PRR &= ~(1 << PRTIM1);         // Enable Timer1 (main() switched it off), leave the other PRR bits alone

    DDRB |= (1<<DDB1);           // Set PB1 as output for PWM
    DDRB |= (1<<DDB2);          //  Set PB2 as output for PWM

                              // Sets the timers to default state & start the first frame cleanly
    TCCR1B = TCCR1A = TCNT1 = 0;

    ICR1  = SERVO_TIMER_TOP;                              // TOP -> 20 ms period
    OCR1B = OCR1A = usToOCR(SERVO_CENTRE_US);            // both servos start centred

    // Set Timer1 to Fast PWM mode 14 (TOP = ICR1), non-inverting, prescaler 8
    TCCR1A = (1 << COM1A1) | (1 << COM1B1) | (1 << WGM11);
    TCCR1B |= (1<<WGM12) | (1<<WGM13) | (1<<CS11);


    
}
                     // do i need this??
                    //  probably not
                   //   keeping in comments incase needed later

/* void servoSetAngle(servo_channel_t ch, int angle)
{
    if (angle > (int)SERVO_ANGLE_MAX_DEG) {
        angle = SERVO_ANGLE_MAX_DEG;              // Clamp the angle to the maximum allowed value
    } else if (angle < 0) {
        angle = 0;                              // Clamp the angle to the minimum allowed value
    }

    servoSetAngleTenths(ch, angle * 10);      // calls to convert to 10ths

} */

                        // 32-bit maths: 4000 x 2700 does not fit in 16 bits.
                       //  so values / 10 this limits the need for 32 bit storage
void servoSetAngleTenths(servo_channel_t ch, int tenths)
{
    if (tenths > (int)(SERVO_ANGLE_MAX_DEG * 10u)) {
        tenths = SERVO_ANGLE_MAX_DEG * 10u; // Clamp to the maximum allowed value
    } else if (tenths < 0) {
        tenths = 0; // Clamp to the minimum allowed value
    }

        // Work in timer ticks (0.5 us) so a 0.1 degree change still moves the pulse.
       
    const uint16_t spanTicks = (SERVO_MAX_US - SERVO_MIN_US) * SERVO_TICKS_PER_US;     // 4000 ticks
    const uint16_t ocr = usToOCR(SERVO_MIN_US) +
        (uint16_t)(((uint32_t)spanTicks * (uint16_t)tenths) / (SERVO_ANGLE_MAX_DEG * 10u));
    pulse = (ocr + 1u) / SERVO_TICKS_PER_US;

                        // sets the compare register for servo_x and y, allowing timer 1 to do both
    if (ch == SERVO_x) {
        OCR1A = ocr;
    } else if (ch == SERVO_y) {
        OCR1B = ocr;
    }
}

uint8_t motor_frameReady(void)
{
    // Timer1 sets TOV1 each time it reaches TOP, which is once every 20 ms
    if (TIFR1 & (1 << TOV1)) {
        TIFR1 = (1 << TOV1); // writing a 1 clears the flag
        return 1;
    }
    return 0;
}
