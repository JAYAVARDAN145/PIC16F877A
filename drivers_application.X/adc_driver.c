#include<xc.h>
#include "adc_driver.h"
#define _XTAL_FREQ 6000000

unsigned int adc_calibrated_data;
unsigned int adc_high,adc_low;
unsigned int long adc_volt;


void adc_init_only(void){
    //adc initialization
    ADCON1 = 0X8E;
    ADCON0 = 0X81;
    __delay_ms(10);
}

unsigned int adc_read(void){
    unsigned int adc_high, adc_low;
    unsigned int long adc_volt;
    
    ADCON0 |= 0x04;//adcon0 = 0x85;
    while(ADCON0 & 0x04); //clearing go done bit
    adc_high = ADRESH;
    adc_low = ADRESL;
    adc_volt = (adc_high<<8)+adc_low;
    return adc_volt;
}

unsigned int adc_calibrate(unsigned int adc_volt){
    return (adc_volt*338)/1023;
}