#include <xc.h>
#include "lcd_driver.h"
#define _XTAL_FREQ 6000000
#define RS RC0
#define EN RC1
#define DATA PORTD
void init()
{
   TRISD=0x00;
   TRISC=0x00;
   PORTC=0x00;
   PORTD=0X00;
    
}
void lcd_init()
{
    lcd_cmd(0x38);
    __delay_ms(10);
    lcd_cmd(0x0C);
    __delay_ms(10);
    lcd_cmd(0x01);
    __delay_ms(10);
}
void lcd_cmd(unsigned char cmd)
{
    RS=0;
    DATA=cmd;
    EN=1;
    __delay_ms(2);
    EN=0;
}
void lcd_data(unsigned char data)
{
    RS=1;
    DATA=data;
    EN=1;
    __delay_ms(2);
    EN=0;
}
void lcd_string(char *p)
{
    while(*p)
    {
        lcd_data(*p);
        p++;
    }
}