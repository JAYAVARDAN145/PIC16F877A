#include <xc.h>
#include "LCD_DRIVER.h"
#define _XTAL_FREQ 6000000


#define RS RB3
#define EN RB0
#define LCD_PORT PORTD

void lcd_command(unsigned char cmd) {
    RS = 0;
    LCD_PORT = cmd;
    EN = 1;
    __delay_ms(1);
    EN = 0;
    __delay_ms(3);
}

void lcd_data(unsigned char data) {
    RS = 1;
    LCD_PORT = data;
    EN = 1;
    __delay_ms(1);
    EN = 0;
    __delay_ms(3);
}

void lcd_init(void) {
    TRISD = 0x00;
    TRISB3 = 0;
    TRISB0 = 0;
    
    __delay_ms(20);
    lcd_command(0x38); // 8-bit mode
    lcd_command(0x0C); // Display ON, Cursor OFF
    lcd_command(0x06); // Entry mode
    lcd_command(0x01); // Clear display
}

void lcd_number_convertion(unsigned int value) {
    unsigned int temp;
    lcd_data((value / 100) + '0');
    temp = value % 100;
    lcd_data((temp / 10) + '0');
    lcd_data((temp % 10) + '0');
}
