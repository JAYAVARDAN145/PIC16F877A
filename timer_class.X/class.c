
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
#define _XTAL_FREQ 6000000   //6MHZ CLK FREQ

unsigned char c;  // Overflow counter
void Timer_init(); 
void main() 
{
    Timer_init();
    while(1){
        PORTC = 0XFF; //portc pins all are high
        __delay_ms(500);
        PORTC = 0X00; //portc pins all are low
        __delay_ms(500);
        PORTD = 0XFF; //portd pins all are high
        __delay_ms(500);
        PORTD = 0X00; //portd pins all are low
        __delay_ms(500);
        
    }
}
void Timer_init(){
    TRISC = 0X00;//portc pins all are output
    TRISD = 0X00;//portd pins all are output
    PORTD = 0X00;//portd pins all are low
    PORTC = 0X00;//portc pins all are low
    //timer configuration
    T1CON = 0X01;//1:1 PRESECALAR
    PIR1 &= ~(1 << 0); // Clear Timer1 interrupt flag (TMR1IF = 0)

    INTCON |= (3 << 6); // Enable global and peripheral interrupts
                        // GIE = 1 (bit 7), PEIE = 1 (bit 6)

    PIE1 |= (1 << 0);   // Enable Timer1 interrupt (TMR1IE = 1)
    
    
}
// Interrupt Service Routine
void __interrupt() ISR(void){
    if (PIR1 & 0x01) {     // Check if Timer1 interrupt flag is set (TMR1IF == 1)
        c++;               // Increment counter on every Timer1 overflow
        if (c == 23) {     // After 23 overflows, roughly 1 second at 6 MHz & 1:1 prescaler
            PORTD = ~PORTD; // Toggle PORTD bits
            c = 0;          // Reset counter
        }
        PIR1 &= ~(1 << 0); // Clear Timer1 interrupt flag (TMR1IF = 0)
    }
}