// PIC16F877A Configuration Bit Settings
// 'C' source line config statements
// CONFIG
#pragma config FOSC = XT        // Oscillator Selection bits (XT oscillator)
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
#define _XTAL_FREQ 6000000

void main(void){
    TRISB = 0x01;        // RB0 as input, others as output
    PORTB = 0x00;
    TRISC = 0x00;        // All PORTC as outputs
    PORTC = 0x00;
    
    OPTION_REG |=0x40;  //&= 0xBF;//|=0x40  // Falling edge trigger
    INTCON &= ~(1<<1);   // Clear INTF flag
    INTCON = 0x90;       // Enable GIE and INTE
    
    while(1){
        PORTC |= 0x02;   // Turn on RC1 (White LED)
        __delay_ms(300);
        PORTC &= 0xFD;   // Turn off RC1
        __delay_ms(300);
    }
}

void __interrupt() _isr()
{
    if(INTCON & 0x02){   // Check INTF flag
        PORTC |= 0x01;   // Turn on RC0 (Blue LED)
        __delay_ms(1000);
        PORTC &= 0xFE;   // Turn off RC0
        INTCON &= ~(0x02); // Clear INTF flag
    }
}