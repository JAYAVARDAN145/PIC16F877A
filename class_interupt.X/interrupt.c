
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
#define _XTAL_FREQ 6000000 
unsigned char value;
void main(void){
    TRISB=0XF0;
    PORTB = 0X00;
    TRISC = 0X00;
    PORTC = 0X00;
    TRISD = 0X00;
    PORTD = 0X00;
    OPTION_REG &=0X7F;
    INTCON &=~(1<<0);
    INTCON = 0X88;
    while(1){
        PORTD = 0XFF;
        __delay_ms(300);
        PORTD = 0X00;
        __delay_ms(300);
        
    
    }
}
void __interrupt() _isr()
{
    if(INTCON&0X01){
        value = PORTB;
        if(value == 0xE0){
            PORTC = 0x01;
            __delay_ms(1000);
            PORTC = 0x00;
        }
        INTCON &=~(0x01);
        
    }
}