#pragma config FOSC = EXTRC, WDTE = OFF, PWRTE = OFF, BOREN = OFF
#pragma config LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#include <xc.h>
#define _XTAL_FREQ 6000000

#define RS RB3
#define EN RB1
#define LCD PORTD

void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_init(void);
void lcd_print_string(const char *str);

void main() {
    TRISD = 0x00;
    TRISBbits.TRISB1 = 0;
    TRISBbits.TRISB3 = 0;
    PORTD = 0x00;
    PORTB = 0x00;

    lcd_init();

    lcd_cmd(0x80);              // Line 1
    lcd_print_string("Hello");

    lcd_cmd(0xC0);              // Line 2
    lcd_print_string("LCD Working!");

    while(1);
}

void lcd_init() {
    __delay_ms(20);
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
    __delay_ms(2);
}

void lcd_cmd(unsigned char cmd) {
    RS = 0;
    LCD = cmd;
    EN = 1;
    __delay_us(1);
    EN = 0;
    __delay_ms(2);
}

void lcd_data(unsigned char data) {
    RS = 1;
    LCD = data;
    EN = 1;
    __delay_us(1);
    EN = 0;
    __delay_ms(2);
}

void lcd_print_string(const char *str) {
    while (*str != '\0') {
        lcd_data(*str++);
    }
}
