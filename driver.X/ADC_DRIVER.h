#ifndef ADC_DRIVER_H
#define ADC_DRIVER_H
void adc_init(void);
unsigned int read_adc(unsigned char channel);
unsigned int adc_calibrate(unsigned int value);
unsigned int display_to_pwm(unsigned int display_value);  
#endif