#include "header1.h"

// Display DIP on LCD
void display_dip(unsigned char dip)
{
    lcd_cmd(0x80); // 1st line
    lcd_string("DIP Switch: ");
    lcd_cmd(0x8D); // Move cursor after text

    switch(dip)
    {
        case 0b00: lcd_string("00"); break;
        case 0b01: lcd_string("01"); break;
        case 0b10: lcd_string("10"); break;
        case 0b11: lcd_string("11"); break;
    }
}

// Delay function with DIP check
void delay_check(unsigned int total_sec, unsigned char *prev_dip)
{
    for(unsigned int i = 0; i < total_sec; i++)
    {
        for(unsigned int j = 0; j < 1000; j++)
            __delay_ms(1);

        unsigned char new_dip = (PORTB >> 4) & 0x03;
        if(new_dip != *prev_dip)
        {
            *prev_dip = new_dip;
            display_dip(new_dip);
            return;
        }
    }
}

void main(void)
{
    TRISB4 = 1;
    TRISB5 = 1;
    TRISB6 = 0;  // Output for square wave
    LATB6 = 0;

    TRISC = 0x00; // LCD output
    lcd_init();

    unsigned char dip = (PORTB >> 4) & 0x03;
    unsigned int delay_sec;

    while(1)
    {
        dip = (PORTB >> 4) & 0x03;
        display_dip(dip);

        switch(dip)
        {
            case 0b00: delay_sec = 1; break;
            case 0b01: delay_sec = 4; break;
            case 0b10: delay_sec = 10; break;
            case 0b11: delay_sec = 40; break;
        }

        LATB6 = 1;              // ON
        delay_check(delay_sec, &dip);

        LATB6 = 0;              // OFF
        delay_check(delay_sec, &dip);
    }
}
