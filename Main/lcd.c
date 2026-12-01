#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>

#include "lcd.h"

#define LCD_DATA_PORT PORTD
#define LCD_DATA_DDR DDRD
#define LCD_CONTROL_PORT PORTB
#define LCD_CONTROL_DDR DDRB
#define LCD_RS PB0
#define LCD_ENABLE PB1

static void lcd_pulse_enable(void)
{
    LCD_CONTROL_PORT |= (1 << LCD_ENABLE);
    _delay_us(1);
    LCD_CONTROL_PORT &= ~(1 << LCD_ENABLE);
    _delay_us(50);
}

static void lcd_write_nibble(uint8_t nibble)
{
    LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | ((nibble & 0x0F) << 4);
    lcd_pulse_enable();
}

static void lcd_write_byte(uint8_t value, uint8_t is_data)
{
    if (is_data)
        LCD_CONTROL_PORT |= (1 << LCD_RS);
    else
        LCD_CONTROL_PORT &= ~(1 << LCD_RS);

    lcd_write_nibble(value >> 4);
    lcd_write_nibble(value);
}

void lcd_init(void)
{
    LCD_DATA_DDR |= 0xF0;
    LCD_CONTROL_DDR |= (1 << LCD_RS) | (1 << LCD_ENABLE);
    LCD_CONTROL_PORT &= ~((1 << LCD_RS) | (1 << LCD_ENABLE));

    _delay_ms(20);
    lcd_write_nibble(0x03);
    _delay_ms(5);
    lcd_write_nibble(0x03);
    _delay_us(150);
    lcd_write_nibble(0x03);
    _delay_us(150);
    lcd_write_nibble(0x02);

    lcd_write_byte(0x28, 0);
    lcd_write_byte(0x0C, 0);
    lcd_write_byte(0x06, 0);
    lcd_clear();
}

void lcd_clear(void)
{
    lcd_write_byte(0x01, 0);
    _delay_ms(2);
}

uint8_t lcd_set_cursor(uint8_t row, uint8_t column)
{
    if (row >= LCD_ROWS || column >= LCD_COLUMNS)
        return 0;

    uint8_t address = row == 0 ? column : (uint8_t)(0x40 + column);
    lcd_write_byte((uint8_t)(0x80 | address), 0);
    return 1;
}

void lcd_write_char(char character)
{
    lcd_write_byte((uint8_t)character, 1);
}

void lcd_write_string(const char *text)
{
    while (*text != '\0')
        lcd_write_char(*text++);
}

void lcd_show_message(const char *text, uint8_t length)
{
    lcd_clear();
    lcd_set_cursor(0, 0);

    for (uint8_t i = 0; i < length && i < LCD_COLUMNS * LCD_ROWS; i++) {
        if (i == LCD_COLUMNS)
            lcd_set_cursor(1, 0);

        lcd_write_char(text[i]);
    }
}
