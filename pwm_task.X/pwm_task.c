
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
#define _XTAL_FREQ 6000000  // 6 MHz internal oscillator

// PWM duty cycle values for 2 kHz frequency
unsigned char pwm20_high = 0x09, pwm20_low = 0x02; // 20% duty
unsigned char pwm60_high = 0x1C, pwm60_low = 0x01; // 60% duty
unsigned char pwm90_high = 0x2A, pwm90_low = 0x01; // 90% duty

void pwm_init(void);
void pwm_dutycycle_update(void);

void main() {
    pwm_init();
    while(1) {
        pwm_dutycycle_update();
    }
}

void pwm_init(void) {
    TRISC2 = 0;           // RC2 (CCP1) as output
    PR2 = 0x2F;           // Set PWM period for 2 kHz
    CCP1CON = 0x0C;       // PWM mode, CCP1CON<3:0> = 1100
    T2CON = 0x06;         // Timer2 ON, Prescaler = 16
    __delay_ms(10);       // Allow Timer2 to stabilize
}

void pwm_dutycycle_update(void) {
    // 20% Duty Cycle
    CCPR1L = pwm20_high;
    CCP1CON = (CCP1CON & 0xCF) | (pwm20_low << 4); // Load CCP1CON<5:4>
    __delay_ms(500); // ON for 0.5 seconds

    // 60% Duty Cycle
    CCPR1L = pwm60_high;
    CCP1CON = (CCP1CON & 0xCF) | (pwm60_low << 4);
    __delay_ms(500); // ON for 0.5 seconds

    // 90% Duty Cycle
    CCPR1L = pwm90_high;
    CCP1CON = (CCP1CON & 0xCF) | (pwm90_low << 4);
    __delay_ms(500); // ON for 0.5 seconds
}