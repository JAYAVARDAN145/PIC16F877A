#include <xc.h>
#include "ADC_DRIVER.h"
#define _XTAL_FREQ 6000000

void adc_init(void) {
    ADCON0 = 0x01;  // ADC ON, Channel 0 selected
    ADCON1 = 0xC0;  // Right justified, Fosc/2
}

unsigned int read_adc(unsigned char channel) {
    ADCON0 &= 0xC5;
    ADCON0 |= (channel << 3);    // Select ADC channel
    __delay_ms(2);
    GO_nDONE = 1;                // Start conversion
    while (GO_nDONE);           // Wait for conversion
    return ((ADRESH << 8) + ADRESL); // Combine result
}

unsigned int adc_calibrate(unsigned int value) {
    // Scale from 0-1023 to 0-337
    // Formula: (value * 337) / 1023
    return (unsigned int)((unsigned long)value * 337 / 1023);
}
unsigned int display_to_pwm(unsigned int display_value) {
    // Scale from 0-337 to 0-1023
    return (unsigned int)((unsigned long)display_value * 1023 / 337);
}