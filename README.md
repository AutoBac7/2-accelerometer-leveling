# ESMiniProject
Project Repo for Mini project

## LCD driver

`Main/lcd.h` and `Main/lcd.c` provide an HD44780-compatible 16x2 LCD driver in
4-bit mode for the ATmega328P. Connect LCD data pins D4-D7 to PD4-PD7, RS to
PB0, Enable to PB1, and R/W to ground. Call `lcd_init()` once, then use
`lcd_write_string()` or `lcd_show_message()` to display text. The message
function clears the display and writes at most 32 characters across its two
rows.

Compile `Main/lcd.c` with the application and set `F_CPU` to the board clock
frequency (the default in the driver is 16 MHz).
