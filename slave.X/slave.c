// PIC16F877A Configuration Bit Settings

// CONFIG
#pragma config FOSC = EXTRC     // Oscillator Selection bits (RC oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage Programming disabled (RB3 is digital I/O)
#pragma config CPD = OFF        // Data EEPROM Code Protection off
#pragma config WRT = OFF        // Flash Program Memory Write disabled
#pragma config CP = OFF         // Flash Program Memory Code Protection off

#include <xc.h>
#define _XTAL_FREQ 6000000

#define RS RB3
#define EN RB1
#define LCD PORTD

// Function declarations
void uart_init();
void uart_tx(char);
char to_lower(char);
void lcd_init();
void lcd_cmd(unsigned char);
void lcd_data(unsigned char);
void lcd_print_string(const char*);

char rx_data;

void main() {
    // Pin directions
    TRISD = 0x00;          // LCD data port
    TRISBbits.TRISB1 = 0;  // EN
    TRISBbits.TRISB3 = 0;  // RS
    TRISC7 = 1;            // RX
    TRISC6 = 0;            // TX

    PORTD = 0x00;
    PORTB = 0x00;

    lcd_init();
    uart_init();

    while (1) {
        if (RCIF) {
            rx_data = RCREG;

            lcd_cmd(0x80);  // First row start
            lcd_print_string("Rx data : ");
            lcd_data(rx_data);

            lcd_cmd(0xC0);  // Second row start
            lcd_print_string("Tx data : ");
            lcd_data(to_lower(rx_data));

            uart_tx(to_lower(rx_data));  // Send back to master
        }
    }
}

// UART initialization
void uart_init() {
    TXSTA = 0x24;   // TX enable, BRGH = 1
    RCSTA = 0x90;   // SPEN = 1, CREN = 1
    SPBRG = 38;     // Baud rate 9600 @ 6MHz
}

// UART transmit
void uart_tx(char data) {
    while (!TXIF);
    TXREG = data;
}

// Convert A-D to a-d
char to_lower(char ch) {
    if (ch >= 'A' && ch <= 'D') return ch + 32;
    return ch;
}

// LCD initialization
void lcd_init() {
    __delay_ms(20);
    lcd_cmd(0x38); // 8-bit, 2-line
    lcd_cmd(0x0C); // Display ON, cursor OFF
    lcd_cmd(0x06); // Entry mode
    lcd_cmd(0x01); // Clear display
    __delay_ms(2);
}

// Send command to LCD
void lcd_cmd(unsigned char cmd) {
    RS = 0;
    LCD = cmd;
    EN = 1;
    __delay_us(1);
    EN = 0;
    __delay_ms(2);
}

// Send data to LCD
void lcd_data(unsigned char data) {
    RS = 1;
    LCD = data;
    EN = 1;
    __delay_us(1);
    EN = 0;
    __delay_ms(2);
}

// Print a string to LCD
void lcd_print_string(const char *str) {
    while (*str) {
        lcd_data(*str++);
    }
}
