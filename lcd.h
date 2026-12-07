/* lcd.h - 16x2 LCD in 8 bit mode */
#ifndef LCD_H
#define LCD_H

#include <LPC21xx.h>
#include "config.h"
#include "delay.h"

void lcd_cmd(unsigned char cmd)
{
    IOCLR0 = LCD_DATA;
    IOSET0 = ((unsigned int)cmd << LCD_DATA_SHIFT);
    IOCLR0 = LCD_RS;
    IOSET0 = LCD_EN;
    delay_ms(2);
    IOCLR0 = LCD_EN;
    delay_ms(2);
}

void lcd_data(unsigned char ch)
{
    IOCLR0 = LCD_DATA;
    IOSET0 = ((unsigned int)ch << LCD_DATA_SHIFT);
    IOSET0 = LCD_RS;
    IOSET0 = LCD_EN;
    delay_ms(2);
    IOCLR0 = LCD_EN;
    delay_ms(2);
}

void lcd_string(char *s)
{
    while (*s)
        lcd_data(*s++);
}

void lcd_init(void)
{
    IODIR0 |= LCD_DATA | LCD_RS | LCD_EN;
    delay_ms(20);
    lcd_cmd(0x38);      /* 8 bit, 2 line */
    lcd_cmd(0x0C);      /* display on, cursor off */
    lcd_cmd(0x06);      /* auto increment */
    lcd_cmd(0x01);      /* clear */
}

void lcd_line1(char *s)
{
    lcd_cmd(0x01);
    lcd_cmd(0x80);
    lcd_string(s);
}

void lcd_line2(char *s)
{
    lcd_cmd(0xC0);
    lcd_string(s);
}

#endif
