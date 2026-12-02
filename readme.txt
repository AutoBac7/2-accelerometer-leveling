Sanity test and advised changes
================================

Test date
---------
2026-12-02

Scope
-----
The AVR source files and the tagged Main/servo.h header were sanity-tested.
No existing files were edited for this report.

Tests performed
---------------
1. AVR-GCC syntax and warning check for Main/motorHandler.c.
2. AVR-GCC syntax and warning check for the complete source set:
   Main/main.c
   Main/motorHandler.c
   Main/axisHandler.c
   Main/lcdHandler.c
   Main/serialHandler.c
3. Inspection of timer, pulse-width, angle, and function declarations.

Current result
--------------
FAIL: The tagged motor handler and complete project do not currently pass AVR-GCC
syntax checking.

The motor-handler check reports:
- Implicit declaration of message() in motor_init().
- The unsigned angle < 0 check is always false and should be removed or replaced
  with signed input validation.

The complete-project check reports these implicit declarations:
- messageInit(), message(), motor_init(), initComms(), initAxisHandler(), and
  servoSetAngle() in main.c.
- message() in motorHandler.c.
- message() in axisHandler.c.
- uart_init() in lcdHandler.c.
- snprintf() in lcdHandler.c.

Advised changes
---------------
1. Create or add a single shared header for LCD and serial functions, including:
   - void messageInit(void);
   - void message(const char *text);
   - void uart_init(void);
   For an angle display, add a separate typed LCD function such as
   void messageAngle(uint16_t angle), rather than passing strings or values to
   a pointer-based function.

2. Include that shared header and servo.h in main.c, motorHandler.c, and any
   source file that calls these functions. A C file must declare every called
   function before use.

3. Include <stdio.h> in lcdHandler.c if snprintf() is retained.

4. Change the angle API consistently in servo.h and motorHandler.c. The current
   implementation has an unsigned angle, so remove the angle < 0 check.
   If negative angles must be accepted, use an int or uint16_t with explicit
   bounds and handle the conversion to angle type safely.

5. Initialize both Timer1 output compare registers using OCR timer ticks:
   OCR1A = usToOCR(SERVO_CENTRE_US);
   OCR1B = usToOCR(SERVO_CENTRE_US);
   Raw microsecond values are not valid OCR values at the configured prescaler.

6. Add prototypes for motor_init() and servo_init() in an appropriate header,
   and decide whether the public initializer is motor_init() or servo_init().
   Avoid defining duplicate or conflicting APIs.

7. Make servoSetAngle() and servoGetAngle() use one consistent angle type and
   add channel validation. Only SERVO_A and SERVO_B should be accepted.

8. Protect pulse calculations from integer overflow and ensure pulse width stays
   within SERVO_MIN_US to SERVO_MAX_US. Validate the declared 270-degree range
   against the intended servo hardware.

9. Use a 20 ms Timer1 period consistently. SERVO_TIMER_TOP and 19999 already
   describe 20 ms with the stated clock/prescaler, so remove duplicate TOP
   assignments and define the mode, TOP, prescaler, and initial pulses in a
   clear setup order.

10. Add the I2C, LCD, UART, and motor function declarations to the repository
    headers. This is preferable to adding prototypes inside individual .c files.

11. Add a build manifest or Makefile for the ATmega328P, with at least:
    - avr-gcc
    - mmcu=atmega328p
    - F_CPU=16000000UL
    - optimization
    - include directory
    - AVR warnings enabled
    - assembly/HEX/ELF output

12. Add compile and syntax-only checks to CI or local scripts. Run with warnings
    enabled and treat implicit declarations as errors.

13. Add small tests for the 0-, center-, and maximum-angle cases. Verify the
    pulse mapping, OCR mapping, channel selection, and clamping behavior before
    testing the hardware.

Hardware review
---------------
- Confirm servo supply voltage and ground arrangement.
- Confirm PB1/OC1A and PB2/OC1B are the intended Uno pins.
- Confirm the physical servo supports a 270-degree range before using
  SERVO_ANGLE_MAX_DEG 270.
- Servo pulses outside 500 us to 2500 us may damage or stress some servos.
  Verify these limits against each servo datasheet.

