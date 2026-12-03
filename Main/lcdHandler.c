#define F_CPU 16000000UL //Unsigned long defining the 16MHz clock speed of the ATmega328p

#define D4 eS_PORTD4
#define D5 eS_PORTD5
#define D6 eS_PORTD6
#define D7 eS_PORTD7
#define RS eS_PORTB3
#define EN eS_PORTB4

//Dummy leftover definitions for the 8 pin version
#define D0 eS_PORTD1
#define D1 eS_PORTD2
#define D2 eS_PORTD3
#define D3 eS_PORTD4

#include "lcd.h"
#include <avr/io.h>
#include <util/delay.h>
#include "lcdHandler.h"
#include <stdio.h>

static void message_init(void)
{

    DDRD |= 0xF0; // PD4-PD7 outputs (LCD data)
    DDRB |= (1 << DDB3) | (1 << DDB4); // PB3 = RS, PB4 = EN outputs 
	
	//setup device and display a waiting message
    Lcd4_Init();
    Lcd4_Clear();
    _delay_ms(2);
    Lcd4_Set_Cursor(1, 0);
    Lcd4_Write_String("Waiting...");
}

void messageTXT(char *text)
{
    Lcd4_Clear();
    _delay_ms(2);
    Lcd4_Set_Cursor(1, 0);
    Lcd4_Write_String(text);
}

void messageAng(int angle){
    char text[17]; // Buffer for the string representation of the angle
    snprintf(text, sizeof(text), "Angle: %d", angle);
    Lcd4_Clear();
    _delay_ms(2);
    Lcd4_Set_Cursor(1, 0);
    Lcd4_Write_String(text);

}