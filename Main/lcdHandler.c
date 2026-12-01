#define F_CPU 16000000UL //Unsigned long defining the 16MHz clock speed of the ATmega328p

#include <avr/io.h>
#include <util/delay.h>

//Pin definitions for the LCD screen, must be defined before lcd is imported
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

#include "lcd.h"

#define LCD_COLS    16 //16 characters per column
#define MAX_CHARS   32 //32 characters max

char buf[MAX_CHARS]; //max characters
uint8_t len = 0; //how many are on it rn
void show_message(const char *buf, uint8_t len); //Pointer to message and const means no changing
void messageInit(void);
void message(unsigned int *angle);


void show_message(const char *buf, uint8_t len) //Pointer to message and const means no changing
{
    Lcd4_Clear(); //clearing the screen
    _delay_ms(2); //clear command takes 1.6ms
    Lcd4_Set_Cursor(1, 0);//Set cursor to the first character space

    for (uint8_t i = 0; i < len; i++) { //when characters reaches 16 go to next line
        if (i == LCD_COLS)
            Lcd4_Set_Cursor(2, 0);
        Lcd4_Write_Char(buf[i]);
    }
}

void messageInit(void)
{

    DDRD |= 0xF0; // PD4-PD7 outputs (LCD data)
    DDRB |= (1 << DDB0) | (1 << DDB1); // PB0 = RS, PB1 = EN outputs 
	
	//setup device and display a waiting message
    uart_init();
    Lcd4_Init();
    Lcd4_Clear();
    _delay_ms(2);
    Lcd4_Set_Cursor(1, 0);
    Lcd4_Write_String("Waiting...");
}

void message(unsigned int *angle)
{
    char text[17]; // Buffer for the string representation of the angle
    snprintf(text, sizeof(text), "Angle: %d", *angle);
    Lcd4_Write_String(text);

}