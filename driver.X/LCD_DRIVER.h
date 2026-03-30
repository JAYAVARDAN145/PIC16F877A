#ifndef LCD_DRIVER_H
#define LCD_DRIVER_H

void lcd_command(unsigned char);
void lcd_data(unsigned char);
void lcd_init(void);
void lcd_number_convertion(unsigned int);

#endif
