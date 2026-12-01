#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define LCD_COLUMNS 16
#define LCD_ROWS 2

void lcd_init(void);
void lcd_clear(void);
uint8_t lcd_set_cursor(uint8_t row, uint8_t column);
void lcd_write_char(char character);
void lcd_write_string(const char *text);
void lcd_show_message(const char *text, uint8_t length);

#endif
