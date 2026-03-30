#ifndef LCD_H
#define LCD_H

#include <xc.h>

// Function prototypes
void lcd_command(unsigned char);
void lcd_data(unsigned char);
void lcd_number_convert(unsigned int i);
void lcd_init(void);

#endif