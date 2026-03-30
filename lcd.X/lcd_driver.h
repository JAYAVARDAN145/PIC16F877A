#ifndef LCD_DRIVER_H
#define LCD_DRIVER_H

void init(void);
void lcd_init(void);
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_string(char *p);
#endif