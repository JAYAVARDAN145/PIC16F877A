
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

#define _XTAL_FREQ 6000000
#include <xc.h>

unsigned char io_data;

void setup_uart();
void send_data();
void receive_data();

void main() {
    setup_uart();
    while (1) {
        send_data();
        if (PIR1 & 0x20) {
            receive_data();
        }
    }
}

void send_data() {
    io_data = PORTB;
    switch (io_data) {
        case 0xE0: TXREG = 'A'; __delay_ms(100); break;
        case 0xD0: TXREG = 'B'; __delay_ms(100); break;
        case 0xB0: TXREG = 'C'; __delay_ms(100); break;
        case 0x70: TXREG = 'D'; __delay_ms(100); break;
    }
}

void receive_data() {
    io_data = RCREG;
    switch (io_data) {
        case 'a': PORTD = 0x40; __delay_ms(50); break;
        case 'b': PORTD = 0x01; __delay_ms(50); break;
        case 'c': PORTD = 0x41; __delay_ms(50); break;
        case 'd': PORTD = 0x00; __delay_ms(50); break;
    }
}

void setup_uart() {
    TRISB = 0xF0;
    TRISD = 0x00;
    TRISC = 0xC0;
    OPTION_REG &= 0x7F;
    PORTB = 0xF0;
    PORTD = 0x00;
    TXSTA = 0x20;
    RCSTA = 0x90;
    SPBRG = 0x09;
}
