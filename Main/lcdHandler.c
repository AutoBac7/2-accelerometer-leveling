#define F_CPU 16000000UL //Unsigned long defining the 16MHz clock speed of the ATmega328p

#include "lcd.h"
#include <avr/io.h>
#include <util/delay.h>
#include "lcdHandler.h"
#include <stdio.h>

char buf[MAX_CHARS]; //max characters
uint8_t len = 0; //how many are on it rn

void message_init(void)
{

    DDRD |= 0xF0; // PD4-PD7 outputs (LCD data)
    DDRB |= (1 << DDB0) | (1 << DDB1); // PB0 = RS, PB1 = EN outputs 
	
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