#include<xc.h>
#include "pwm_driver.h"

void pwm_init(void){
    TRISC = 0XFB;
    CCP1CON |=0X0C;
    CCPR1L = 0X2E;
    T2CON = 0X06;
    PR2 = 0X5E;
}

void pwm_set_duty(unsigned int adc_calibrated_data){
    CCPR1L = (adc_calibrated_data>>2);
    CCP1CON = (CCP1CON & 0xCF)|((adc_calibrated_data & 0x03)<<4);
}