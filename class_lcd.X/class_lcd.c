// PIC16F877A Configuration Bit Settings

// CONFIG
#pragma config FOSC = EXTRC     // Using an external RC oscillator
#pragma config WDTE = OFF       // Disabling the watchdog timer to prevent unwanted resets
#pragma config PWRTE = OFF      // Disabling the power-up timer (optional for stability)
#pragma config BOREN = OFF      // Disabling brown-out reset (prevents resets due to low voltage)
#pragma config LVP = OFF        // Disabling low-voltage programming (RB3 can be used as I/O)
#pragma config CPD = OFF        // Disabling EEPROM data protection
#pragma config WRT = OFF        // No write protection for program memory
#pragma config CP = OFF         // No code protection for flash memory

#include <xc.h>                 // Include header file for PIC microcontroller
#define _XTAL_FREQ 6000000      // Defining oscillator frequency as 6MHz

// Function declarations
void init(void);                 // Initializes LCD and GPIOs
void Lcd_command(unsigned char); // Sends commands to the LCD
void Lcd_data(unsigned char);    // Sends data (characters) to the LCD

// Global variables
unsigned char i, j, l;           // Variables for iteration and storage
unsigned char array[] = {"JAYAVARDHAN"}; // String to display on LCD

void main() {
    init();                      // Initialize LCD and ports
    Lcd_command(0x80);           // Set cursor position (0x80 is the starting address)

    // Display the string on LCD, one character at a time
    for (i = 0; i < 11; i++) {
        Lcd_data(array[i]);       // Send each character to the LCD
    }
    
    while (1);                   // Infinite loop to keep the program running
}

// Function to initialize LCD and GPIO pins
void init() {
    TRISC = 0x00;                // Set PORTC as output (Control pins for LCD)
    TRISD = 0x00;                // Set PORTD as output (Data pins for LCD)

    // LCD Initialization sequence (as per 8-bit mode requirements)
    Lcd_command(0x30);           // Function set: 8-bit mode (Repeated for stability)
    __delay_ms(100);             
    Lcd_command(0x30);           // Repeat function set command
    __delay_ms(100);
    Lcd_command(0x30);           // Repeat function set command again
    __delay_ms(100);
    Lcd_command(0x38);           // Set 8-bit mode, 2-line display, 5x8 font
    __delay_ms(100);
    Lcd_command(0x0C);           // Turn display ON, hide cursor
    __delay_ms(100);
    Lcd_command(0x01);           // Clear display screen
    __delay_ms(100);
}

// Function to send data (characters) to LCD
void Lcd_data(unsigned char j) {
    RC3 = 1;                     // RS = 1 (Select data register)
    PORTD = j;                   // Put data on PORTD
    RC0 = 1;                     // Generate a HIGH pulse on Enable (E) pin
    __delay_ms(100);             // Short delay for LCD to process
    RC0 = 0;                     // Pull Enable (E) LOW to complete data write
}

// Function to send commands to LCD
void Lcd_command(unsigned char l) {
    RC3 = 0;                     // RS = 0 (Select command register)
    PORTD = l;                   // Put command on PORTD
    RC0 = 1;                     // Generate a HIGH pulse on Enable (E) pin
    __delay_ms(100);             // Short delay for LCD to process
    RC0 = 0;                     // Pull Enable (E) LOW to complete command write
}
