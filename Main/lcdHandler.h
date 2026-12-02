#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

#define LCD_COLS    16 //16 characters per column
#define MAX_CHARS   32 //32 characters max

void message_init(void);

void messageTXT(char *text);

void messageAng(int angle);