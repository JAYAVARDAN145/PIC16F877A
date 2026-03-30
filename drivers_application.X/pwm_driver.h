#ifndef PWM_H
#define PWM_H

#include <xc.h>

// Function prototypes
void pwm_init(void);
void pwm_set_duty(unsigned int adc_calibrated_data);

#endif