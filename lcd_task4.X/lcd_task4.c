// CONFIGURATION BITS
#pragma config FOSC = XT        // External crystal oscillator
#pragma config WDTE = OFF       // Watchdog timer disabled
#pragma config PWRTE = OFF      // Power-up timer disabled
#pragma config BOREN = OFF      // Brown-out reset disabled
#pragma config LVP = OFF        // Low voltage programming disabled
#pragma config CPD = OFF        // Data EEPROM memory code protection disabled
#pragma config WRT = OFF        // Flash program memory write disabled
#pragma config CP = OFF         // Flash program memory code protection disabled

#include <xc.h>
#define _XTAL_FREQ 6000000      // 6MHz crystal

// LCD pin definitions
#define RS RC3
#define EN RC0
#define LCD PORTD

// Function Prototypes
void lcd_init(void);
void lcd_command(unsigned char);
void lcd_data(unsigned char);
void lcd_set_cursor(unsigned char, unsigned char);
void display_4digit(unsigned int);
void display_3digit(unsigned int);
void adc_init(void);
unsigned int adc_read(unsigned char);

void main(void) {
    unsigned int ch1, ch2, ch2_cal;
    
    // Initialize ports
    TRISD = 0x00;    // Set PORTD as output for LCD data
    TRISC &= 0xF4;   // Set RC0 and RC3 as outputs for LCD control
    
    // Initialize ADC and LCD
    lcd_init();
    adc_init();
    
    // Set TRISA for analog inputs
    TRISA |= 0x22;   // RA1 (AN1) and RA5 (AN4) as inputs
    
    // Main loop
    while (1) {
        // Read channel 1 (AN1) - Raw 10-bit ADC value (0-1023)
        ch1 = adc_read(1);
        
        // Read channel 2 (AN4) - Calibrated to 0-135
        ch2 = adc_read(4);
        ch2_cal = (ch2 * 135) / 1023;
        
        // Display CH1 raw value (0-1023)
        lcd_set_cursor(0, 0);
        lcd_data('C'); lcd_data('H'); lcd_data('1'); lcd_data(':');
        display_4digit(ch1);
        
        // Display CH2 calibrated value (0-135)
        lcd_set_cursor(1, 0);
        lcd_data('C'); lcd_data('H'); lcd_data('2'); lcd_data(':');
        display_3digit(ch2_cal);
        
        __delay_ms(200);  // Refresh rate
    }
}

// LCD Initialization
void lcd_init(void) {
    __delay_ms(15);      // Wait for LCD to power up
    
    lcd_command(0x38);   // 8-bit, 2 lines, 5x7 dots
    __delay_ms(5);
    lcd_command(0x38);   // Repeat for reliability
    __delay_ms(1);
    lcd_command(0x38);   // Repeat again
    
    lcd_command(0x0C);   // Display ON, cursor OFF, blink OFF
    lcd_command(0x06);   // Increment cursor, no display shift
    lcd_command(0x01);   // Clear display
    __delay_ms(2);       // Clear display needs longer delay
}

// Send Command to LCD
void lcd_command(unsigned char cmd) {
    RS = 0;              // Command mode
    LCD = cmd;           // Put command on data bus
    EN = 1;              // Enable pulse
    __delay_us(100);     // Wait
    EN = 0;              // End pulse
    __delay_ms(1);       // Wait for command to execute
}

// Send Data to LCD
void lcd_data(unsigned char data) {
    RS = 1;              // Data mode
    LCD = data;          // Put data on data bus
    EN = 1;              // Enable pulse
    __delay_us(100);     // Wait
    EN = 0;              // End pulse
    __delay_us(100);     // Wait for data to be processed
}

// Move LCD cursor
void lcd_set_cursor(unsigned char row, unsigned char col) {
    unsigned char address;
    
    // Calculate DDRAM address based on row and column
    if (row == 0)
        address = 0x80 + col;   // First row starts at 0x80
    else
        address = 0xC0 + col;   // Second row starts at 0xC0
    
    lcd_command(address);       // Set DDRAM address
}

// Display 4-digit number (0-1023) with leading spaces
void display_4digit(unsigned int num) {
    if (num < 10) {
        // Single digit (0-9): "   0" to "   9"
        lcd_data(' ');
        lcd_data(' ');
        lcd_data(' ');
        lcd_data(num + '0');
    } else if (num < 100) {
        // Double digit (10-99): "  10" to "  99"
        lcd_data(' ');
        lcd_data(' ');
        lcd_data((num / 10) % 10 + '0');
        lcd_data(num % 10 + '0');
    } else if (num < 1000) {
        // Triple digit (100-999): " 100" to " 999"
        lcd_data(' ');
        lcd_data((num / 100) % 10 + '0');
        lcd_data((num / 10) % 10 + '0');
        lcd_data(num % 10 + '0');
    } else {
        // Four digit (1000-1023): "1000" to "1023"
        lcd_data('1');
        lcd_data((num / 100) % 10 + '0');
        lcd_data((num / 10) % 10 + '0');
        lcd_data(num % 10 + '0');
    }
}

// Display 3-digit number (0-135) with leading zero
void display_3digit(unsigned int num) {
    lcd_data(' ');                      // Leading space
    lcd_data((num / 100) % 10 + '0');   // Hundreds place (0 or 1)
    lcd_data((num / 10) % 10 + '0');    // Tens place
    lcd_data(num % 10 + '0');           // Ones place
}

// ADC Initialization
void adc_init(void) {
    ADCON1 = 0x80;   // Right justify result, AN0-AN7 as analog
    ADCON0 = 0x41;   // FOSC/16, Channel 0, ADC ON
    __delay_ms(10);  // Delay for ADC stabilization
}

// ADC Read function
unsigned int adc_read(unsigned char channel) {
    // Select ADC channel
    ADCON0 &= 0xC5;            // Clear channel selection bits
    ADCON0 |= (channel << 3);  // Set channel selection bits
    
    __delay_us(20);            // Acquisition time delay
    
    GO_nDONE = 1;              // Start conversion
    while (GO_nDONE);          // Wait for conversion to complete
    
    // Return 10-bit result (ADRESH:ADRESL)
    return ((ADRESH << 8) + ADRESL);
}