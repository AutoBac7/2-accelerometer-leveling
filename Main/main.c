#define F_CPU 16000000UL //Unsigned long defining the 16MHz clock speed of the ATmega328p

#include "lcdHandler.h"
#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    message();
    return 0;
}
