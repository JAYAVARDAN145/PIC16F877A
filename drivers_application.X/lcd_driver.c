#include<xc.h>
#include "lcd_driver.h"
#define _XTAL_FREQ 6000000

void lcd_init(void){
    TRISB = 0X00;
    TRISD = 0X00;
    PORTD = 0X00;
    PORTB = 0X00;
    
    //LCD CONFIGURATION 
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
