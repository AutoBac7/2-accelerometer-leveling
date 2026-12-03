#ifndef SERIALHANDLER_H
#define SERIALHANDLER_H

#define F_CPU 16000000UL //Unsigned long defining the 16MHz clock speed of the ATmega328p

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

void uart_init(void);

char uart_rx(void);

void uart_tx(char c);

// Queue a string to send. Returns straight away; uart_service() sends it in the background.
// Characters that do not fit in the 64-byte queue are dropped.
void uart_print(const char *text);

// Moves queued characters into the UART whenever it is free. Call it as often as you can.
void uart_service(void);

// Waits until everything queued has been sent.
void uart_flush(void);

//errors

const char *statusText(void);

void showSensorFault(uint8_t status);

#endif /* SERIALHANDLER_H */
