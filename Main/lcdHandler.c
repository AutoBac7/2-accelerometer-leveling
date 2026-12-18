#define F_CPU 16000000UL //Unsigned long defining the 16MHz clock speed of the ATmega328p


// Private to this File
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

#define DISPLAY_EVERY   10           // frames between LCD and serial updates (10 x 20 ms = 5 times a second)
#define LCD_COLS    16              //16 characters per column
#define MAX_CHARS   32             //32 characters max

#include "lcd.h"
#include <avr/io.h>
#include <util/delay.h>
#include "lcdHandler.h"
#include <stdio.h>
#include <string.h>
#include "axisHandler.h"
#include <stdlib.h>
#include "serialHandler.h"

uint8_t sensorStatus = ACC_OK;            // result of the last angleCalculation()
static char lcdWant[2][LCD_COLS + 1];    // what the running screen should show
static char lcdHave[2][LCD_COLS + 1];   // what is on the LCD now
static uint8_t lcdScan = 0;            // next cell lcdTask() checks (0-15 row 1, 16-31 row 2)
static uint8_t lcdCursor = 0xFF;      // cell the LCD cursor is on, 0xFF = unknown
char line[40], tx[8], ty[8];

// Electrical noise (the servos, for example) can make the LCD miss half a character in 4-bit mode, and everything
// after that is garbage. Repeating the set-up commands puts it back in step, and does not blank a healthy screen.
#define RESYNC_EVERY 250              // lcdTask() calls between resyncs (250 x 20 ms = 5 s)
static const uint8_t resyncSeq[] = {0x03, 0x03, 0x03, 0x02,   // back to 4-bit mode, whatever state it was in
                                    0x02, 0x08,               // 2 lines, 5x8 characters
                                    0x00, 0x0C,               // display on, cursor off
                                    0x00, 0x06,               // move right after each character
                                    0x00, 0x02};              // home, undoes any accidental screen shift
static uint8_t resyncStep = sizeof(resyncSeq);                // next command to send, sizeof = not resyncing
static uint16_t resyncCount = 0;

// Remember a blocking message on the left of the screen, so lcdTask() knows what to change
static void lcdRemember(const char *text)
{
    uint8_t i;
    for (i = 0; i < LCD_COLS; i++) {
        lcdHave[0][i] = (text && *text) ? *text++ : ' ';
        lcdHave[1][i] = ' ';
    }
    lcdCursor = 0xFF;
}

void message_init(void)     // initialise the LCD and show a waiting message
{

    DDRD |= 0xF0;                       // PD4-PD7 outputs (LCD data)
    DDRB |= (1 << DDB3) | (1 << DDB4); // PB3 = RS, PB4 = EN outputs
   
	//setup device and display a waiting message
    Lcd4_Init();
    Lcd4_Clear();
    _delay_ms(2);
    Lcd4_Set_Cursor(1, 0);
    Lcd4_Write_String("Waiting...");
    lcdRemember("Waiting...");
    memset(lcdWant, ' ', sizeof(lcdWant));
    lcdWant[0][LCD_COLS] = lcdWant[1][LCD_COLS] = '\0';
}

void messageTXT(char *text)     // Used for a status message, clears the screen
{
    Lcd4_Clear();
    _delay_ms(2);
    Lcd4_Set_Cursor(1, 0);
    Lcd4_Write_String(text);
    lcdRemember(text);
}

// Writes tenths of a degree as 5 characters with a sign, for example -12 becomes " -1.2"
static void formatTenths(char *out, int tenths)
{
    char sign = '+';
    if (tenths < 0) {
        sign = '-';
        tenths = -tenths;
    }
    if (tenths > 999) {
        tenths = 999; // the screen only has room for +-99.9
    }
    char tmp[8];
    snprintf(tmp, sizeof(tmp), "%c%d.%d", sign, tenths / 10, tenths % 10);
    snprintf(out, 6, "%5s", tmp); // right-align in 5 characters
}

// Shows all the angles as well as a status.
void messageAngles(int tiltX10, int tiltY10, int servoX, int servoY, const char *status)
{
    char x[6], y[6];
    char line[LCD_COLS + 8];
    formatTenths(x, tiltX10);
    formatTenths(y, tiltY10);
    snprintf(line, sizeof(line), "X%s  Y%s      ", x, y);       // e.g. "X -1.2  Y +0.4"
    memcpy(lcdWant[0], line, LCD_COLS);
    snprintf(line, sizeof(line), "S%3d %3d %-5s   ", servoX, servoY, status); // e.g. "S135 140 OK"
    memcpy(lcdWant[1], line, LCD_COLS);
}

void update(int angleError1, int angleError2, int servoA, int servoB){

        if (++frame >= DISPLAY_EVERY) {
            frame = 0;
            messageAngles(angleError1, angleError2, (servoA + 5) / 10, (servoB + 5) / 10, statusText()); // Display the tilt on the LCD
            dtostrf(angleError1 / 10.0, 1, 1, tx);
            dtostrf(angleError2 / 10.0, 1, 1, ty);
            snprintf(line, sizeof(line), "%s,%s,%d.%d,%d.%d,%s\r\n", tx, ty, servoA / 10, servoA % 10, servoB / 10, servoB % 10, statusText());
        }
        lcdTask(); // write one changed character to the LCD
}

void lcdTask(void)      // changes only the specified character.
{
    if (resyncStep < sizeof(resyncSeq)) {       // one command per call keeps the control loop on time
        Lcd4_Cmd(resyncSeq[resyncStep++]);
        if (resyncStep == sizeof(resyncSeq)) {
            memset(lcdHave, 0, sizeof(lcdHave));  // assume nothing on the screen is right, so it is all redrawn
            lcdCursor = 0xFF;
        }
        return;
    }
    if (++resyncCount >= RESYNC_EVERY) {
        resyncCount = 0;
        resyncStep = 0;                         // start on the next call
    }

    uint8_t n;
    for (n = 0; n < 2 * LCD_COLS; n++) {
        uint8_t cell = lcdScan;
        uint8_t row = cell / LCD_COLS;
        uint8_t col = cell % LCD_COLS;
        lcdScan = (lcdScan + 1) % (2 * LCD_COLS);

        if (lcdWant[row][col] != lcdHave[row][col]) {
            if (lcdCursor != cell) {
                Lcd4_Set_Cursor(row + 1, col); // only move the cursor when it is not already there
            }
            Lcd4_Write_Char(lcdWant[row][col]);
            lcdHave[row][col] = lcdWant[row][col];
            lcdCursor = (col == LCD_COLS - 1) ? 0xFF : cell + 1; // the LCD moves its cursor on by itself
            return; // one character per call keeps the control loop on time
        }
    }
}

// Errors
// Short status for the LCD and serial output
const char *statusText(void){
    if ((sensorStatus & (ACC_A_FAILED | ACC_B_FAILED)) ==
        (ACC_A_FAILED | ACC_B_FAILED)) return "AB ERR";
    if (sensorStatus & ACC_A_FAILED) return "A ERR";
    if (sensorStatus & ACC_B_FAILED) return "B ERR";
    if (!sensorsAgree) return "CHECK";
    return "OK";
}

void showSensorFault(uint8_t status){
    if (status == (ACC_A_FAILED | ACC_B_FAILED)) {
        messageTXT("No sensors found");
        uart_print("No sensors found");
    } else if (status & ACC_A_FAILED) {
        messageTXT("Sensor A missing");
        uart_print("Sensor A missing");
    } else {
        messageTXT("Sensor B missing");
        uart_print("Sensor B missing");
    }
    uart_flush();
}