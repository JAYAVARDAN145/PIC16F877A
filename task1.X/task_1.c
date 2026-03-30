// PIC16F877 Configuration Bit Settings

// 'C' source line config statements

// CONFIG
#pragma config FOSC = EXTRC     // Oscillator type set to External RC
#pragma config WDTE = OFF       // Watchdog Timer disabled
#pragma config PWRTE = OFF      // Power-up Timer turned off
#pragma config CP = OFF         // Program Memory not protected from reading
#pragma config BOREN = OFF      // Brown-out Reset is deactivated
#pragma config LVP = OFF        // Low Voltage Programming disabled (RB3 is a digital I/O, high voltage required on MCLR for programming)
#pragma config CPD = OFF        // Data EEPROM Memory not protected
#pragma config WRT = OFF        // Flash Program Memory is write-protected

// #pragma config settings should come before including project files.
// Use enums for ON and OFF instead of #define.

#include <xc.h>

#define _XTAL_FREQ 6000000 // System clock frequency is 6MHz

void main(){
    // Set PORTD as output
    TRISD = 0x00; // All PORTD pins configured as output

    while(1){
        PORTD = 0x02; // 0000 0010 -> RD1 HIGH, RD7 LOW
        __delay_ms(3000); // Wait for 3 seconds
        
        PORTD = 0x80; // 1000 0000 -> RD1 LOW, RD7 HIGH
        __delay_ms(3000); // Wait for 3 seconds
        
        PORTD = 0x82; // 1000 0010 -> RD1 HIGH, RD7 HIGH
        __delay_ms(3000); // Wait for 3 seconds
        
        PORTD = 0x00; // 0000 0000 -> All PORTD pins LOW
        __delay_ms(3000); // Wait for 3 seconds
    }
}
