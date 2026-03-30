#ifndef ADC_H
#define ADC_H

#include <xc.h>

// Function prototypes
void adc_init_only(void);
unsigned int adc_read(void);
unsigned int adc_calibrate(unsigned int adc_volt);

// External variables (to be defined in main file)
extern unsigned int adc_calibrated_data;
extern unsigned int adc_high, adc_low;
extern unsigned int long adc_volt;

#endif