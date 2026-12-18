/*         //                                                                        \\
          //                                                                          \\
         //     This is the main.c File, it handles comunication between files         \\
        //                     it is where the program starts                           \\
        \\      the main loop is contained within, this is where things happen          //
         \\                                                                            //
          \\                                                                          //           */



#define F_CPU 16000000UL          // Define the CPU frequency for delay calculations
#define accel1Address 0x30       // I2C address of accelerometer A (LIS2DW12, SA0 tied low, 7-bit 0x18)
#define accel2Address 0x32      // I2C address of accelerometer B (LIS2DW12, SA0 tied high, 7-bit 0x19)
#define RAD_TO_DEG      57.29578f

#define CONTROL_KP      0.5f             // proportional gain: servo degrees per degree of tilt, applied straight away
#define CONTROL_KI      0.1f           // integral gain: share of the remaining tilt added to the servo every 20 ms frame
#define TILT_DEADBAND   0.5f          // tilt smaller than this is ignored, degrees
#define MAX_STEP_DEG    1.50f         // most a servo may move in one 20 ms frame, degrees (1.0 = 50 degrees/s)
#define MAX_ACCEL_DEG   0.2f        // most that step may change from one frame to the next, degrees
#define SERVO_X_DIR     (-1)           // set to -1 if Servo X makes the roll worse instead of better on the rig
#define SERVO_Y_DIR     (-1)          // set to -1 if Servo Y makes the pitch worse instead of better on the rig
#define RETRY_EVERY     50           // frames between attempts to restart a sensor that stopped answering (1 s)
#define TEN_FLOAT       10.0f       // the servos are controlled in tenths of a degree, so 1350 = 135.0 degrees
#define ZERO_FLOAT      0.0f

#include <avr/io.h>                  // Avr/io.h covers all the names of pins functions etc, of the AVRMEGA             
#include <util/delay.h>             // as well as including all the relevent libraries and header files to allow cross     
#include <avr/interrupt.h>         //  file calling of functions.
#include <math.h>
#include <avr/wdt.h>
#include "axisHandler.h"
#include "i2cmaster.h"
#include "lcdHandler.h"
#include "motorHandler.h"    
#include "qNodes.h"               // Not used, but keeps it cleaner
#include "serialHandler.h" 

int angleError1 = 0;      // Tilt error about x (roll) in tenths of a degree, corrected by Servo X
int angleError2 = 0;     // Tilt error about y (pitch) in tenths of a degree, corrected by Servo Y
int angleDesired = 0;   // Desired tilt of the platform in degrees (0 = level)
int servoX = 0;       // Angle sent to Servo X in tenths of a degree (1350 = 135.0 = centre)
int servoY = 0;      // Angle sent to Servo Y in tenths of a degree (1350 = 135.0 = centre)

extern uint8_t sensorStatus;                                               // result of the last angleCalculation()
int maths(int servo);                                                    // Function prototype for the maths function
void reIntSens(void);
void send(char *msg);
void sensFail(void);
static float servoTrim[2] = {0.0f, 0.0f};                               // integral part: how far each servo has had to move to cancel the base's tilt
static float servoPosition[2] = {SERVO_CENTRE_DEG, SERVO_CENTRE_DEG};  // where each servo is being sent
static float lastStep[2] = {0.0f, 0.0f};                              // how far each servo moved in the previous frame, for the acceleration limit
uint8_t retry = 0;

// Reset button (PD2): restarts the whole system, as if it had just been powered up
ISR(INT0_vect)
{
    _delay_ms(10);                       // wait out contact bounce, and ignore short electrical noise
    if (PIND & (1 << PIND2)) {          // still pressed, so it is a real press
        wdt_enable(WDTO_15MS);         // let the watchdog time out, which resets the whole chip
        while (1);                    // wait here for the reset, main() turns the watchdog off again
    }
}

int main(void)
{
    MCUSR &= ~(1 << WDRF);
    wdt_disable();

    PRR = (1 << PRTIM2) | (1 << PRTIM0) | (1 << PRTIM1) | (1 << PRTWI);   // Disable Timer2, Timer0, Timer1 and TWI to save power (motor_init and init_Comms turn theirs back on)
    SREG |= (1 << SREG_I);                                               // Enable global interrupts
    uart_init();                               // Initialize UART for serial communication
    message_init();                           // Initialize the LCD message system
    send("INITIALISING ...");
    send("Press or send y");
    send("Servos Starting");
    motor_init();                              // Initialize the motor
    send("Servos Ready");
    _delay_ms(500);                        // Wait for half second so the previous message can be read
    send("I2C starting");
    init_Comms();                             // Initialize I2C communication
    send("I2C Ready");
    _delay_ms(500);                       // Wait for another half second
    sensorStatus = init_AxisHandler(accel1Address, accel2Address);  // Initialize the axis handler with the addresses of the two accelerometers
    if (sensorStatus != ACC_OK){
        sensFail();
    }
    send("Sensors OK");

    _delay_ms(500);

    send("Press to start");

    DDRD &= ~((1 << DDD3) | (1 << DDD2));   // PD3 is the start button, PD2/INT0 is the reset button (both inputs)
    EICRA = (EICRA & ~((1 << ISC01) | (1 << ISC00))) | (1 << ISC01) | (1 << ISC00); // Rising edge
    EIFR = (1 << INTF0);     // Clear any pending interrupt
    EIMSK |= (1 << INT0);   // Enable reset button interrupt

    while (1) {
        if (UCSR0A & (1 << RXC0)) {           // Check for a character received over UART
            uint8_t command = UDR0;
            if (command == 'y' || command == 'Y') {
                break;                      // A y command starts the system
            }
        }
        if (PIND & (1 << PIND3)) {           // Check if the button is pressed (PD3 needs an external pull-down)
            _delay_ms(20);                  // wait out the contact bounce
            if (PIND & (1 << PIND3)) {     //compairs the button state again to ensure it is still pressed, debounce
                break;                    // Exit the loop if the button is still pressed
            }
        }
    }

    wdt_enable(WDTO_2S);
    send("SYSTEM READY ...");
    send("STARTING ...");

    while (1) {

        wdt_reset();  // Pet the dog

        while (!motorFrameReady()) {  // Run Motor Check
             _delay_ms(1);                              //  small delay
        }

        sensorStatus = angleCalculation();     // Read both accelerometers once and work out the tilt

        servoX = maths(SERVO_x);             // Calculate the desired angle based on accelerometer data
        servoY = maths(SERVO_y);            //  Calculate the desired angle based on accelerometer data

        servoSetAngleTenths(SERVO_x, servoX);    // Update the servo position based on the actual angle
        servoSetAngleTenths(SERVO_y, servoY);   // Update the servo position based on the actual angle

        reIntSens();        //calls the function to re-init if needed
        
        update(angleError1,angleError2, servoX, servoY);  // calls the screen update in the LCD class

    }
    return 0;
}

int maths(int servo){
    // the tilt of the platform about this servo's axis, from both accelerometers blended at the pivot
    float tilt = (servo == SERVO_x) ? tiltX : tiltY;
    float error = tilt - (float)angleDesired;
    int direction = (servo == SERVO_x) ? SERVO_X_DIR : SERVO_Y_DIR;

    if (servo == SERVO_x) {
        angleError1 = (int)lroundf(error * TEN_FLOAT);
    } else {
        angleError2 = (int)lroundf(error * TEN_FLOAT);
    }
    // Move when both sensors answered and agree with each other.
    if (sensorStatus == ACC_OK && sensorsAgree) {
          // PI control. The integral part (servoTrim) adds a share of the tilt every frame, so it keeps
         // growing until the tilt is gone and ends up exactly cancelling the base's tilt.
        // The proportional part reacts to a new tilt straight away, without waiting for the trim to build up.
        const float trimLimit = (float)SERVO_CENTRE_DEG;      // 135: all the travel there is either side of centre
        if (fabsf(error) < TILT_DEADBAND) error = 0.0f;       // ignore sensor noise around level

        float newTrim = servoTrim[servo] + CONTROL_KI * error;
        if (newTrim > trimLimit){
            newTrim = trimLimit;
        } else if (newTrim < -trimLimit){
            newTrim = -trimLimit;
        }

        // Where the servo should end up, and how far that is from where it is now
        float target = SERVO_CENTRE_DEG - direction * (CONTROL_KP * error + newTrim);
        float step = target - servoPosition[servo];
        uint8_t limited = 0;

        // Limit the speed
        if (step > MAX_STEP_DEG){
            step = MAX_STEP_DEG;
            limited = 1;
        } else if (step < -MAX_STEP_DEG){
            step = -MAX_STEP_DEG;
            limited = 1;
        }
        // Limit the acceleration, so the servo ramps up and down instead of jerking
        if (step > lastStep[servo] + MAX_ACCEL_DEG){
            step = lastStep[servo] + MAX_ACCEL_DEG;
            limited = 1;
        } else if (step < lastStep[servo] - MAX_ACCEL_DEG){
            step = lastStep[servo] - MAX_ACCEL_DEG;
            limited = 1;
        }
        lastStep[servo] = step;

        if (!limited) servoTrim[servo] = newTrim;   // don't build up trim the servo can't follow yet, it would overshoot
        servoPosition[servo] += step;              // stored float, never read back from OCR

    } else {
        lastStep[servo] = 0.0f;                    // holding still, so ramp up from zero when the sensors recover
    }

    if (servoPosition[servo] < ZERO_FLOAT) servoPosition[servo] = ZERO_FLOAT;
    if (servoPosition[servo] > (float)SERVO_ANGLE_MAX_DEG) servoPosition[servo] = (float)SERVO_ANGLE_MAX_DEG;

    return (int)lroundf(servoPosition[servo] * TEN_FLOAT); // Return the new angle for this servo, in tenths of a degree

}

void sensFail(){

    while (sensorStatus != ACC_OK) {                              // keep trying until both accelerometers answer
        showSensorFault(sensorStatus);                           // shows the specific problem
        _delay_ms(1000);                                        // waits before re-initialising the sensors
        sensorStatus = init_AxisHandler(accel1Address, accel2Address);
    }

}

void reIntSens(){

    if (sensorStatus != ACC_OK && ++retry >= RETRY_EVERY) {         // Resets faulty sensors
            retry = 0;
            init_AxisHandler(accel1Address, accel2Address);         // a sensor that lost power needs setting up again
        }


}

void send(char *msg){

    uart_print(msg);                     // send message to serial
    uart_print("\r\n");                 // terminate the line
    uart_flush();                      //
    messageTXT(msg);                  // Display a message on the LCD indicating that I2C is ready

}
