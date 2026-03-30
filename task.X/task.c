// CONFIGURATION BITS
#pragma config FOSC = XT        // Using external crystal oscillator
#pragma config WDTE = OFF       // Disable watchdog timer
#pragma config PWRTE = OFF      // No power-up delay
#pragma config BOREN = OFF      // Disable brown-out reset
#pragma config LVP = OFF        // Disable low-voltage programming
#pragma config CPD = OFF        // No EEPROM code protection
#pragma config WRT = OFF        // Flash memory is writable
#pragma config CP = OFF         // No flash memory code protection

#include <xc.h>
#define _XTAL_FREQ 6000000      // 6 MHz crystal frequency

// LCD control pin setup
#define RS RB3//Rc3
#define EN RB1//c0
#define LCD PORTD

// Function declarations
void lcd_init(void);
void lcd_command(unsigned char);
void lcd_data(unsigned char);
void lcd_set_cursor(unsigned char, unsigned char);
void display_value(unsigned int, unsigned char);
void adc_init(void);
unsigned int adc_read(unsigned char);

void main(void) {
    unsigned int ch1_raw, ch4_raw, ch4_cal;

    TRISD = 0x00;        // PORTD as output for LCD data
    TRISC &= 0xF4;       // RC0 and RC3 as output for LCD control

    lcd_init();          // Initialize LCD
    adc_init();          // Initialize ADC
    TRISA |= 0x22;       // RA1 and RA5 as analog inputs

    while (1) {
        ch1_raw = adc_read(1);   // Read raw ADC value from channel 1 (AN1)
        ch4_raw = adc_read(4);   // Read raw ADC value from channel 4 (AN4)

        // Calibrate CH4 to a scale of 0?135
        ch4_cal = (ch4_raw * 135) / 1023;

        // Just to ensure bounds are exact
        if (ch4_raw >= 1023) ch4_cal = 135;
        if (ch4_raw == 0) ch4_cal = 0;

        // Show CH1 reading (0?1023)
        lcd_set_cursor(0, 0);
        lcd_data('C'); lcd_data('H'); lcd_data('1'); lcd_data(':'); lcd_data(' ');
        display_value(ch1_raw, 4);
        lcd_data('V');

        // Show CH4 calibrated reading (0?135)
        lcd_set_cursor(1, 0);
        lcd_data('C'); lcd_data('H'); lcd_data('4'); lcd_data(':'); lcd_data(' ');
        display_value(ch4_cal, 3);
        lcd_data('V');

        __delay_ms(200);  
    }
}

void lcd_init(void) {
    __delay_ms(15);        // Wait after power-up
    lcd_command(0x38);     // 8-bit mode, 2 lines
    __delay_ms(5);
    lcd_command(0x38);
    __delay_ms(1);
    lcd_command(0x38);
    lcd_command(0x0C);     // Display ON, cursor OFF
    lcd_command(0x06);     // Cursor moves right
    lcd_command(0x01);     // Clear display
    __delay_ms(2);
}

void lcd_command(unsigned char cmd) {
    RS = 0;     // Instruction mode
    LCD = cmd;
    EN = 1;
    __delay_us(100);
    EN = 0;
    __delay_ms(1);
}

void lcd_data(unsigned char data) {
    RS = 1;     // Data mode
    LCD = data;
    EN = 1;
    __delay_us(100);
    EN = 0;
    __delay_us(100);
}

void lcd_set_cursor(unsigned char row, unsigned char col) {
    unsigned char address = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_command(address);
}

void display_value(unsigned int num, unsigned char digits) {
    if (digits == 4) {
        lcd_data((num / 1000) + '0');
        lcd_data(((num / 100) % 10) + '0');
        lcd_data(((num / 10) % 10) + '0');
        lcd_data((num % 10) + '0');
    } else {
        lcd_data(((num / 100) % 10) + '0');
        lcd_data(((num / 10) % 10) + '0');
        lcd_data((num % 10) + '0');
    }
}

void adc_init(void) {
    ADCON1 = 0x80;    
    ADCON0 = 0x41;    
    __delay_ms(10);
}

unsigned int adc_read(unsigned char channel) {
    ADCON0 &= 0xC5;               // Clear channel bits
    ADCON0 |= (channel << 3);     // Select desired channel
    __delay_us(20);               // Acquisition time
    GO_nDONE = 1;                 // Start conversion
    while (GO_nDONE);            // Wait for conversion to finish
    return ((ADRESH << 8) + ADRESL);
}
