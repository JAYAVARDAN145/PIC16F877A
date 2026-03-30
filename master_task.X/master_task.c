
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
#define _XTAL_FREQ 6000000  // Set clock to 6MHz

void uart_init();
unsigned char value;
void main(){
    uart_init();
        while(1){
            value = PORTB;
            switch(value){
                case 0xE0 : TXREG ='A';
                break;
                __delay_ms(100);
                case 0xD0 : TXREG ='B';
                break;
                __delay_ms(100);
                case 0xB0 : TXREG ='C';
                break;
                __delay_ms(100);
                case 0x70 : TXREG = 'D';
                break;
                __delay_ms(100);
               
            }
        
       }
}
void uart_init(){
    TRISB = 0xF0;
    PORTB = 0x00;
    OPTION_REG &=0x7F;
    
    TXSTA = 0x20;
    SPBRG = 0x09;
    RCSTA = 0x90;
    

}