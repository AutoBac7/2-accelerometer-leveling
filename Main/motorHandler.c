#include <avr/io.h>
#include <stdint.h>

void motor_init();
void Servo(uint32_t angle);

void motor_init()
{
    DDRB |= (1<<DDB1); // Set PB1 as output for PWM
    DDRB |= (1<<DDB2); // Set PB2 as output for PWM
    DDRB |= (1<<DDB3); // Set PB3 as output for PWM

    // Set Timer1 to Fast PWM mode, non-inverting, prescaler 8
    TCCR1A |= (1<<WGM11) | (1<<COM1A1) | (1<<COM1B1);
    TCCR1B |= (1<<WGM12) | (1<<WGM13) | (1<<CS11);

    ICR1 = 19999; // Set TOP value for 50Hz PWM frequency

    message("Motors ready");
    _delay_ms(500); // Wait for a second
}

void Servo(uint32_t angle)
{
	OCR1A = 1000 + (angle * 4000) / 1023;			//to convert from desired angle to corasponding duty cycle	
}