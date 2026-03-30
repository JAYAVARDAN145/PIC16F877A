#include <xc.h>
#include <stdint.h>

#define _XTAL_FREQ 6000000  // 6 MHz clock frequency

// CONFIG
#pragma config FOSC = XT        // Oscillator Selection bits
#pragma config WDTE = OFF       // Watchdog Timer Enable bit
#pragma config PWRTE = OFF      // Power-up Timer Enable bit
#pragma config BOREN = OFF      // Brown-out Reset Enable bit
#pragma config LVP = OFF        // Low-Voltage (single-supply) In-Circuit Serial Programming Enable bit
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits
#pragma config CP = OFF         // Flash Program Memory Code Protection bit


#include <xc.h>

#define _XTAL_FREQ 6000000  // 6 MHz clock frequency

unsigned char C = 0;  // Overflow counter

void main(void) {
    TRISB = 0x00;    // Set PORTB as output
    PORTB = 0x00;    // Initialize PORTB to 0 (all LEDs off)

    T1CON = 0x00;    // Timer1: prescaler 1:1, internal clock, timer off
    TMR1 = 35536;    // preload value
    T1CON |= 0x01;   // Turn ON Timer1 (TMR1ON = 1)

    PIR1 = 0x00;     // Clear all interrupt flags
    PIE1 = 0x01;     // Enable Timer1 interrupt (TMR1IE = 1)
    INTCON = 0xC0;   // Enable global (GIE) and peripheral (PEIE) interrupts

    while (1) {
     
    }
}

// Interrupt Service Routine
void __interrupt() ISR(void) {
    if (PIR1 & 0x01) {  // Check if TMR1IF is set
        C++;
        if (C == 50) {   // 50 × 20ms = 1s
            PORTB = ~PORTB; // Toggle RB0
            C = 0;
        }
        // Reload Timer1 with preload value for 20ms delay
         TMR1 = 35536; //preload
        PIR1 &= ~(0x01);         // Clear TMR1IF flag
    }
}
