/*         //                                                           \\
          //                                                             \\
         //        This is the UART Serial interface set up               \\
        //                                                                 \\
        \\                                                                 //
         \\                                                               //
          \\                                                             //           */
#define F_CPU 16000000UL                              //Unsigned long defining the 16MHz clock speed of the ATmega328p
#define BAUD 9600                                    //Define baud rate, bits per second, serial monitor has too match
#define UBRR_VALUE  ((F_CPU / (16UL * BAUD)) - 1)   //USART Baud Rate Register = 103 at 16 MHz
#define TX_QUEUE_SIZE 64                           // must be a power of 2

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "serialHandler.h"

static char txQueue[TX_QUEUE_SIZE];      // characters waiting to be sent
static uint8_t txHead = 0, txTail = 0;  // add at the head, send from the tail
                                       // sets up the UART interface, used for serial comunication with the PC, in this case
void uart_init(void)
{
	//Baud register is 12 bit wide so need to split a high byte and low byte, shifting low byte to the right
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0); //Reciever and transmitter bits set high
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);//Data format of 8 bits leaving no space for stop or parity
}
                  // UART recieve
char uart_rx(void)
{
    while (!(UCSR0A & (1 << RXC0))); //Wait until recieve is complete,
    return UDR0;
}
                    // UART Transmit, one character at a time
void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0)));//Wait until buffer is empty
    UDR0 = c;
}
                                // UART Transmit, longer strings
void uart_print(const char *text)
{
    while (*text) {
        uint8_t next = (txHead + 1) & (TX_QUEUE_SIZE - 1);
        if (next == txTail) {
            break;             // queue full, drop the rest rather than hold up the control loop
        }
        txQueue[txHead] = *text++;
        txHead = next;
        uart_service();
    }
}

void uart_service(void)
{
    // At 9600 baud a character takes about 1 ms, so only send when the UART is free
    while (txTail != txHead && (UCSR0A & (1 << UDRE0))) {
        UDR0 = txQueue[txTail];
        txTail = (txTail + 1) & (TX_QUEUE_SIZE - 1);
    }
}

void uart_flush(void)
{
    while (txTail != txHead) {
        uart_service();
    }
}
