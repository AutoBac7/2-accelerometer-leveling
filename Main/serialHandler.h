#define F_CPU 16000000UL //Unsigned long defining the 16MHz clock speed of the ATmega328p

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

void uart_init(void);

char uart_rx(void);

void uart_tx(char c);