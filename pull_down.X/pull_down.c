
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

#define _XTAL_FREQ 6000000 // Clock frequency is 6MHz

unsigned char val;
void main() {
    TRISC = 0x0F; // PORTC as input from RC0 to RC3
    TRISD = 0x00; // PORTD as output
    PORTD = 0x00; // All LEDs off 
    PORTC = 0X00;
    while (1) {
        val = PORTC;
        switch (val) {
            case 0x01: PORTD = 0x10; // 0001 0000, RD2 OF, RD4 ON // RC0 PRESSED
                break;
            case 0x02: PORTD = 0x04; // 0000 0100, RD2 ON, RD4 OF  // RC1 PRESSED
                break;
            case 0x04: PORTD = 0x14; // 0001 0100, RD2 ONN, RD4 ON // RC2 PRESSED
                break;
            case 0x08: PORTD = 0x00; // 0000 0000, RD2 OFF, RD4 OF // RC3 PRESSED
                break;
            case 0x00: PORTD = 0x00; // 0000 0000, RD2 OFF, RD4 OFF // NO SWITCH PRESSED
                break;
            
           
        }
        
    }
}
