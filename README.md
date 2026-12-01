# ESMiniProject
Project Repo for Mini project

## LCD driver

`Main/lcd.h` and `Main/lcd.c` provide an HD44780-compatible 16x2 LCD driver in
4-bit mode for the ATmega328P. Connect LCD data pins D4-D7 to PD4-PD7, RS to
PB0, Enable to PB1, and R/W to ground. The application can call
`message("Your text")` to initialize the LCD and display up to 32 characters
across its two rows.

Compile `Main/main.c`, `Main/lcdHandler.c`, and `Main/lcd.c` together. Set
`F_CPU` to the board clock frequency (the driver defaults to 16 MHz).
