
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
#include "ADC_DRIVER.h"
#include "PWM_DRIVER.h"
#include "LCD_DRIVER.h"

#define _XTAL_FREQ 6000000

void main(void) {
    unsigned int adc_val, pwm_val, display_val;
    lcd_init();
    adc_init();
    pwm_init();
    while (1) {
        adc_val = read_adc(0);                    // Read from channel AN0
        display_val = adc_calibrate(adc_val);     // Convert to 0-337 for display
        pwm_val = display_to_pwm(display_val);    // Convert back to 0-1023 for PWM
        pwm_update(pwm_val);                      // Update PWM signal with full range
        lcd_command(0x80);                        // Set cursor to first row
        lcd_number_convertion(display_val);       // Display 0-337 on LCD
        __delay_ms(500);
    }
}