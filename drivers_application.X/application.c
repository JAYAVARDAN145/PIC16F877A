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

#include <xc.h>
#include "lcd_driver.h"
#include "pwm_driver.h"
#include "adc_driver.h"

#define _XTAL_FREQ 6000000 

// Global variables (same as original)
unsigned int adc_calibrated_data;
unsigned int adc_high,adc_low;
unsigned int long adc_volt;

void main(){
    // Initialize all modules
    lcd_init();
    pwm_init();
    adc_init_only();
    
    while(1){
        adc_volt = adc_read();
        adc_calibrated_data = adc_calibrate(adc_volt);
        pwm_set_duty(adc_calibrated_data);
        lcd_command(0x80);
        lcd_number_convert(adc_calibrated_data);
    }
}