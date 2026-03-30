
// PIC16F877A Configuration Bit Settings

// 'C' source line config statements

// CONFIG
#pragma config FOSC = EXTRC     // Oscillator Selection bits (RC oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.
#include <xc.h>
#define _XTAL_FREQ 6000000 // 6 MHz crystal

// Control pins on PORTB
#define RS RB2
#define EN RB3

void lcd_command(unsigned char command){
    RS = 0;
    PORTC = command; // Data on PORTC
    EN = 1;
    __delay_ms(2);
    EN = 0;
}

void lcd_data(unsigned char data){
    RS = 1;
    PORTC = data; // Data on PORTC
    EN = 1;
    __delay_ms(2);
    EN = 0;
}

void lcd_string(const unsigned char *string, unsigned char length){
    for(unsigned char i = 0; i < length; i++){
        lcd_data(string[i]);
    }
}

void lcd_initialization(){
    lcd_command(0x38); // 8-bit mode, 2 lines
    lcd_command(0x06); // auto-increment cursor
    lcd_command(0x0C); // display ON, cursor OFF
    lcd_command(0x01); // clear display
    __delay_ms(5);
}

void main(){
    TRISC = 0x00;  // Data lines output (RC0-RC7)
    TRISB2 = 0;    // RS output
    TRISB3 = 0;    // EN output

    lcd_initialization();

    while(1){
        lcd_command(0x83); // Line 1, pos 3
        lcd_string("jayavardhan", 11);
        lcd_command(0xC3); // Line 2, pos 3
        lcd_string("how are you", 11);
    }
}
