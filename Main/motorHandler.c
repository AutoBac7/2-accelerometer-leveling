#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <util/atomic.h>
#include "servo.h"

#define SERVO_TIMER_TOP 19999   // 50Hz frequency, 16MHz clock, prescaler 8
#define SERVO_TICKS_PER_US 2u        // Each tick of the timer corresponds to 2 microseconds (16MHz / 8 prescaler)
#define SERVO_CENTRE_US 1500u      // Centre position pulse width in microseconds

void motor_init();
void Servo(uint32_t angle);

uint16_t pulse;

static inline uint16_t usToOCR(uint16_t pulse_us)
{
    return (uint16_t)(pulse_us * SERVO_TICKS_PER_US - 1u);
}


void motor_init()
{
    PRR = (0<< PRTIM0) | (0 << PRTIM2); // Enable Timer0 and Timer2 for PWM generation

    DDRB |= (1<<DDB1); // Set PB1 as output for PWM
    DDRB |= (1<<DDB2); // Set PB2 as output for PWM

    // Sets the timers to off
    TCCR1B = 0;
    TCCR1A = 0;

    TCNT1 = 0;                  /* start the first frame cleanly   */
    ICR1  = SERVO_TIMER_TOP;    /* TOP -> 20 ms period             */
    OCR1A = SERVO_CENTRE_US;             /* both servos start centred       */
    OCR1B = SERVO_CENTRE_US;

    // Set Timer1 to Fast PWM mode, non-inverting, prescaler 8
    TCCR1A = (1 << COM1A1) | (1 << COM1B1) | (1 << WGM11);
    TCCR1B |= (1<<WGM12) | (1<<WGM13) | (1<<CS11);

    ICR1 = 19999; // Set TOP value for 50Hz PWM frequency

    message("Motors ready");
    _delay_ms(500); // Wait for a second
}

void servoSetAngle(servo_channel_t ch, uint8_t angle)
{
    if (angle > SERVO_ANGLE_MAX_DEG) {
        angle = SERVO_ANGLE_MAX_DEG; // Clamp the angle to the maximum allowed value
    } else if (angle < 0) {
        angle = 0; // Clamp the angle to the minimum allowed value
    }

    pulse = SERVO_MIN_US + ((SERVO_MAX_US - SERVO_MIN_US) * angle) / SERVO_ANGLE_MAX_DEG;
    const uint16_t ocr = usToOCR(pulse);

    if (ch == SERVO_A) {
        OCR1A = ocr;
    } else {
        OCR1B = ocr;
    }
    
}

uint8_t servoGetAngle(servo_channel_t ch){

    uint16_t ocr;
    if (ch == SERVO_A) {
        ocr = OCR1A;
    } else {
        ocr = OCR1B;
    }

    pulse = (ocr + 1) / SERVO_TICKS_PER_US; // Convert OCR value back to microseconds
    uint8_t angle = (pulse - SERVO_MIN_US) * SERVO_ANGLE_MAX_DEG / (SERVO_MAX_US - SERVO_MIN_US);
    return angle;

}