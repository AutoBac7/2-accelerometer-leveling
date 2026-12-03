#ifndef LCDHANDLER_H
#define LCDHANDLER_H

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

#define LCD_COLS    16 //16 characters per column
#define MAX_CHARS   32 //32 characters max

void message_init(void);

void messageTXT(char *text);

void messageAng(int angle);

// Running screen. Only fills a buffer, so it is quick to call from the control loop.
// tiltX10 and tiltY10 are in tenths of a degree, servoX and servoY in degrees, status is up to 5 characters.
void messageAngles(int tiltX10, int tiltY10, int servoX, int servoY, const char *status);

// Writes at most one changed character to the LCD (about 4 to 8 ms). Call once per control loop.
void lcdTask(void);

const char *statusText(void);

void showSensorFault(uint8_t status);

#endif /* LCDHANDLER_H */
