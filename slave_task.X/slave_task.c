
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
unsigned char rx_data;
void main(){
    uart_init();
    while(1){
        if(RCIF){
                rx_data = RCREG;
                switch(rx_data){
                        case 'A' : PORTD = 0x40;
                        break;
                        case 'B' : PORTD = 0x02;
                        break;
                        case 'C' : PORTD = 0x00;
                        break;
                        case 'D' : PORTD =  0x42;
                        break;
              }
        }
    }
}
void uart_init(){
    TRISD = 0x00;
    PORTD = 0x00;
    
     
    TXSTA = 0x20;
    SPBRG = 0x09;
    RCSTA = 0x90;
    


}