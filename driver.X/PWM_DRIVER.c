#include <xc.h>
#include "PWM_DRIVER.h"
#define _XTAL_FREQ 6000000


void pwm_init(void) {
    TRISC2 = 0;          // CCP1 as output
    PR2 = 255;           // PWM period
    CCP1CON = 0x0C;      // PWM mode
    T2CON = 0x04;        // Timer2 on, prescaler 1:1
}

void pwm_update(unsigned int adc_value) {
    if (adc_value > 1023) adc_value = 1023;
    CCPR1L = (adc_value >> 2); // 8 MSBs
    CCP1CON = (CCP1CON & 0xCF) | ((adc_value & 0x03) << 4); // 2 LSBs
}
