#ifndef LCDHANDLER_H
#define LCDHANDLER_H

// angleCalculation() return values (bit flags)
#define ACC_OK             0
#define ACC_A_FAILED       1      // sensor A did not answer
#define ACC_B_FAILED       2      // sensor B did not answer

static int8_t frame = 0;

void message_init(void);

void messageTXT(char *text);

// Running screen. Only fills a buffer, so it is quick to call from the control loop.
// tiltX10 and tiltY10 are in tenths of a degree, servoX and servoY in degrees, status is up to 5 characters.
void messageAngles(int tiltX10, int tiltY10, int servoX, int servoY, const char *status);

void update(int angleError1, int angleError2, int servoA, int servoB);

// Writes at most one changed character to the LCD (about 4 to 8 ms). Call once per control loop.
void lcdTask(void);

const char *statusText(void);

void showSensorFault(uint8_t status);


#endif // LCDHANDLER_H
