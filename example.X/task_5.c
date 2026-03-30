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

#define _XTAL_FREQ 6000000 // CLOCK FREQ 6MHZ

void init(void);
void lcd_command(unsigned char);
void lcd_data(unsigned char);
void lcd_output(unsigned int);
void delay(unsigned int);

unsigned char i, k[5], equal, plus;
unsigned int num1, num2, sum, delay_time, count, m, n;

void main() {
    init();
    num1 = 468;
    num2 = 253;
    equal = '=';
    plus = '+';
    sum = num1 + num2;
    lcd_output(sum);
    while(1);
}

void init(void) {
    TRISC = 0x00; // port C as output
    TRISD = 0x00; // port D as output

    // LCD configuration
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x38);
    __delay_ms(100);
    lcd_command(0x0C); // display on, cursor off
    __delay_ms(100);
    lcd_command(0x01); // clear display
    __delay_ms(100);
}

void lcd_output(unsigned int value) {
    unsigned char s, j = 0; // Start from index 0
    m = value;
    
    // Extract digits and store in k[]
    while (m != 0) {
        s = m % 10; // Get last digit
        k[j] = s;   // Store in array
        j++;
        m /= 10;    // Remove last digit
    }

    // Display digits in correct order
    while (j > 0) {
        j--; // Move back to the correct index
        n = 0x30 + k[j]; // Convert to ASCII
        lcd_data(n);
    }
}


void lcd_command(unsigned char i) {
    PORTC &= ~0x08; // RS = 0 at RC3 (Command Mode)
    PORTD = i;
    PORTC &= ~0x01; // EN = 0 at RC0
    PORTC |= 0x01;  // EN = 1 at RC0
    __delay_ms(100);
}

void lcd_data(unsigned char i) {
    PORTC |= 0x08;  // RS = 1 at RC3 (Data Mode)
    PORTD = i;      // Data
    PORTC |= 0x01;  // EN = 1 at RC0
    PORTC &= ~0x01; // EN = 0 at RC0
    __delay_ms(100);
}
