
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
#define _XTAL_FREQ 6000000 // OSCILLATOR FREQ

unsigned char *direc_c = (unsigned char *)0x87;       //tris c adress map
unsigned char *direc_b = (unsigned char *)0x86;       //tris b adress map
unsigned char *data_b = (unsigned char *)0x06;       //port b adress map
unsigned char *data_c = (unsigned char *)0x07;      //port c adress map
unsigned char *pull_up = (unsigned char *)0x81;     //OPTION_REG adress map
unsigned char val;
void main() {
    *direc_c = 0x00;  //MAKING TRISC AS OUTPUT
    *direc_b = 0xF0;  // MAKING TRISC B RB4 TO RB7 AS INPUT(HIGHER NIBBLE) AND RB0 TO RB3 AS OUTPUT (LOWER NIBBLE)
    *data_b = 0x00;    // PORT B PINS ARE MAKING LOW
    *pull_up &=0x7F;  // ENABLING THE PULL UP
    while(1){
        val = *data_b;
        switch(val)
        {
            
                    case 0xE0 : *data_c = 0x02; // RC4 OF AND RC1 ON 0000 0010
                        break;
                    case 0xD0 : *data_c = 0x10; // RC4 ON AND RC1 OFF 0001 0000
                        break; 
                    case 0xB0 : *data_c = 0x12; // RC4 ON AND RC1 ON 0001 0010
                        break;
                    case 0x70 : *data_c = 0x00; // RC4 OF AND RC1 OFF 0000 0000 ALL OFF
                        break;
            default:  *data_c = 0x00; //DEFAULT ALL ARE LOW AT PORT C 
        }
    }
}
