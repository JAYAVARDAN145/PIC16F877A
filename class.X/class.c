// PIC16F877A Configuration Bit Settings

// 'C' source line config statements

// CONFIG
#pragma config FOSC = EXTRC     // Oscillator Selection (External RC)
#pragma config WDTE = OFF       // Watchdog Timer disabled
#pragma config PWRTE = OFF      // Power-up Timer disabled
#pragma config BOREN = OFF      // Brown-out Reset disabled
#pragma config LVP = OFF        // Low-Voltage ICSP disabled (RB3 as digital I/O)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection off
#pragma config WRT = OFF        // Flash Program Memory Write Protection off
#pragma config CP = OFF         // Flash Program Memory Code Protection off

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#define _XTAL_FREQ 6000000 // Clock frequency is 6MHz
unsigned char val;
void main()
{
    TRISB = 0xF0;  // setting the portb rb4 to rb7 as input
    TRISC = 0x00;  // setting the portc as output
    PORTB = 0x00;  // all LEDs off
    while(1)
    {
        val = PORTB;
        switch(val)
        {
            case 0xE0: PORTC = 0x02; // 0000 0010  // rc1 on rc2 off // rb4 pressed
                break;
            case 0xD0: PORTC = 0x06; // 0000 0010  // rc1 on rc2 on // rb5 pressed
                break;
            case 0xB0: PORTC = 0x04; // 0000 0100  // rc1 off rc2 on // rb6 pressed
                break;
            case 0x70: PORTC = 0x00; // 0000 0000  // rc1 off rc2 off // rb7 pressed
                break;
            case 0xF0: PORTC = 0x00; // 0000 0000  // rc1 off rc2 off // no switch pressed
                break;
        }
    }
}