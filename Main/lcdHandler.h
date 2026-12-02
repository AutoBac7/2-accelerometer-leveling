#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

#define D4 eS_PORTD4
#define D5 eS_PORTD5
#define D6 eS_PORTD6
#define D7 eS_PORTD7
#define RS eS_PORTB0
#define EN eS_PORTB1

//Dummy leftover definitions for the 8 pin version
#define D0 eS_PORTD1
#define D1 eS_PORTD2
#define D2 eS_PORTD3
#define D3 eS_PORTD4

#define LCD_COLS    16 //16 characters per column
#define MAX_CHARS   32 //32 characters max

void message_init(void);

void messageTXT(char *text);

void messageAng(int angle);