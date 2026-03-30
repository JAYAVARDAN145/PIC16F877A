#include "header1.h"

void nibble(int nib)
{
    LATC &= 0b11000011;     // Clear RC2-RC5
    LATC |= (nib << 2);     // Set RC2-RC5
}

void lcd_init(void)
{
    TRISC &= 0b11000000;    // RC0-RC5 output
    LATC &= 0b11000000;

    lcd_cmd(0x02);  // 4-bit mode
    lcd_cmd(0x28);  // 2-line, 5x8 font
    lcd_cmd(0x0C);  // Display on, cursor off
    lcd_cmd(0x06);  // Entry mode
    lcd_cmd(0x01);  // Clear display
    __delay_ms(2);
}

void lcd_data(int data)
{
    RS = 1;
    nibble(data >> 4);
    lcd_enable();
    nibble(data & 0x0F);
    lcd_enable();
}

void lcd_cmd(int cmd)
{
    RS = 0;
    nibble(cmd >> 4);
    lcd_enable();
    nibble(cmd & 0x0F);
    lcd_enable();
}

void lcd_enable(void)
{
    EN = 1;
    __delay_ms(2);
    EN = 0;
}


void lcd_string(char *str)
{
    while(*str)
    {
        lcd_data(*str++);
    }
}
