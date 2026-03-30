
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

void adc_init();
void lcd_number_convert(unsigned int i);
void lcd_command(unsigned char);
void lcd_data(unsigned char);
unsigned int adc_calibrated_data;
unsigned int adc_high,adc_low;
unsigned int long adc_volt;
void main(){
    adc_init();
    while(1){
        ADCON0 |= 0x04;//adcon0 = 0x85;
        while(ADCON0 & 0x04); //clearing go done bit
        adc_high = ADRESH;
        adc_low = ADRESL;
        adc_volt = (adc_high<<8)+adc_low;
        adc_calibrated_data = (adc_volt*338)/1025;
        CCPR1L = (adc_calibrated_data>>2);
        CCP1CON = (CCP1CON & 0xCF)|((adc_calibrated_data & 0x03)<<4);
        lcd_command(0x80);
        lcd_number_convert(adc_calibrated_data);
    }
}
void adc_init(){
    TRISB = 0X00;
    TRISD = 0X00;
    PORTD = 0X00;
    PORTB = 0X00;
    TRISC = 0XFB;
    CCP1CON |=0X0C;
    CCPR1L = 0X2E;
    T2CON = 0X06;
    PR2 = 0X5E;
    //LCD COONFIGURATION 
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x38);
    __delay_ms(100);
    lcd_command(0x06);
    __delay_ms(100);
    lcd_command(0x0C);
    __delay_ms(100);
    
    //adc initialization
    ADCON1 = 0X8E;
    ADCON0 = 0X81;
    __delay_ms(10);
    
}
void lcd_number_convert(unsigned int i){
    int j = 1,s;
    unsigned int m;
    unsigned char k[5];
    m = i;
    while(m!=0){
        s = (m-(m/10)*10);
        k[j] = s;
        j++;
        m = m/10;
    }
    k[j] = '\0';
    j--;
    while(j!=0){
        lcd_data(0x30+k[j]);
        j--;
    }
}
void lcd_command(unsigned char i){
    PORTB &= ~0X08;//RS = 1 AT RC3 
    PORTD = i;
    PORTB |= 0X01;
    PORTB &=~0X01;
    __delay_ms(100);
}
void lcd_data(unsigned char i){
    PORTB |=0X08;
    PORTD =i;
    PORTB |=0X01;
    PORTB = ~0X01;
    __delay_ms(100);
}