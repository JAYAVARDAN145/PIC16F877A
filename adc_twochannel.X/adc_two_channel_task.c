// CONFIGURATION BITS
#pragma config FOSC = XT      // Oscillator
#pragma config WDTE = OFF     // Watchdog Timer Disable
#pragma config PWRTE = OFF    // Power-up Timer Disable
#pragma config BOREN = OFF    // Brown-out Reset Disable
#pragma config LVP = OFF      // Low-Voltage Programming Disable
#pragma config CPD = OFF      // EEPROM Data Memory Code Protection off
#pragma config WRT = OFF      // Flash Program Memory Write Enable off
#pragma config CP = OFF       // Flash Program Memory Code Protection off

#include <xc.h>
#define _XTAL_FREQ 6000000

// LCD Pins
#define RS RC3
#define E  RC0
#define LCD_PORT PORTD

// Function Declarations
void lcd_init(void);
void lcd_command(unsigned char);
void lcd_data(unsigned char);
void lcd_set_cursor(unsigned char, unsigned char);
void display_value(unsigned int, unsigned char);
void adc_init(void);
unsigned int adc_read(unsigned char);

// ============ LCD FUNCTIONS ============

void lcd_command(unsigned char cmd) {
    RS = 0;
    LCD_PORT = cmd;
    E = 1;
    __delay_ms(2);
    E = 0;
}

void lcd_data(unsigned char data) {
    RS = 1;
    LCD_PORT = data;
    E = 1;
    __delay_ms(2);
    E = 0;
}

void lcd_init(void) {
    TRISC = 0x00;
    TRISD = 0x00;
    __delay_ms(20);
    lcd_command(0x38); // 8-bit, 2-line
    lcd_command(0x0C); // Display on, cursor off
    lcd_command(0x06); // Increment cursor
    lcd_command(0x01); // Clear display
    __delay_ms(2);
}

void lcd_set_cursor(unsigned char row, unsigned char col) {
    unsigned char pos = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_command(pos);
}

void display_value(unsigned int value, unsigned char digits) {
    if (digits == 4) {
        lcd_data((value / 1000) + '0');
        lcd_data(((value / 100) % 10) + '0');
        lcd_data(((value / 10) % 10) + '0');
        lcd_data((value % 10) + '0');
    } else if (digits == 3) {
        lcd_data(((value / 100) % 10) + '0');
        lcd_data(((value / 10) % 10) + '0');
        lcd_data((value % 10) + '0');
    }
}

// ============ ADC FUNCTIONS ============

void adc_init(void) {
    TRISA |= 0x22;     // RA1 and RA5 as input
    ADCON1 = 0x80;     // Right justified, Fosc/32
    ADCON0 = 0x41;     // ADC on, default channel 0
    __delay_ms(10);
}

unsigned int adc_read(unsigned char channel) {
    ADCON0 &= 0xC5;              // Clear channel bits
    ADCON0 |= (channel << 3);    // Set channel
    __delay_us(20);
    GO_nDONE = 1;
    while (GO_nDONE);            // Wait for conversion
    return ((ADRESH << 8) + ADRESL);
}

// ============ MAIN PROGRAM ============

void main(void) {
    unsigned int ch1_raw, ch4_raw;
    unsigned int ch4_scaled;

    lcd_init();
    adc_init();

    while (1) {
        // Read ADC Values
        ch1_raw = adc_read(1); // AN1 = RA1
        ch4_raw = adc_read(4); // AN4 = RA5

        // Scale CH4 (0?1023 to 0?135)
        ch4_scaled = (unsigned int)((ch4_raw * 135) / 1023);
        if (ch4_raw >= 1023)  
            ch4_scaled = 135;
        if (ch4_raw == 0)  
            ch4_scaled = 0;

        // Display CH1 Raw ADC
        lcd_set_cursor(0, 0);
        lcd_data('C'); lcd_data('H'); lcd_data('1'); lcd_data(':'); lcd_data(' ');
        display_value(ch1_raw, 4);
        lcd_data('V');

        // Display CH4 Scaled (0?135)
        lcd_set_cursor(1, 0);
        lcd_data('C'); lcd_data('H'); lcd_data('4'); lcd_data(':'); lcd_data(' ');
        display_value(ch4_scaled, 3);
        lcd_data('V');

        __delay_ms(500);
    }
}