#define F_CPU 16000000UL //Unsigned long defining the 16MHz clock speed of the ATmega328p
#include <avr/io.h>
#include <stdint.h>
#include "lcd.h"

#define BAUD 9600 //Define baud rate, bits per second, serial monitor has too match
#define UBRR_VALUE  ((F_CPU / (16UL * BAUD)) - 1)   //USART Baud Rate Register = 103 at 16 MHz

#define MAX_CHARS   32 //32 characters max


void uart_init(void)
{
	//Baud register is 12 bit wide so need to split a high byte and low byte, shifting low byte to the right
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0); //Reciever and transmitter bits set high
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);//Data format of 8 bits leaving no space for stop or parity
}

char uart_rx(void)
{
    while (!(UCSR0A & (1 << RXC0))); //Wait until recieve is complete,     
    return UDR0;
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0)));//Wait until buffer is empty 
    UDR0 = c;
}

void show_message(const char *buf, uint8_t len) //Pointer to message and const means no changing
{
    lcd_show_message(buf, len);
}

void message(void)
{
    char buf[MAX_CHARS]; //max characters
    uint8_t len = 0; //how many are on it rn

	//setup device and display a waiting message
    uart_init();
    lcd_init();
    lcd_write_string("Waiting...");

    while (1) {
        char c = uart_rx(); //wait for one char

        if (c == '\r' || c == '\n') { //If it enter then display message
            if (len > 0) {
                show_message(buf, len);
                len = 0;
            }
        } else {
            buf[len++] = c;
            uart_tx(c); // echo back to the terminal

            if (len == MAX_CHARS) {  // screen full: show it anyway 
                show_message(buf, len);
                len = 0;
            }
        }
    }
}