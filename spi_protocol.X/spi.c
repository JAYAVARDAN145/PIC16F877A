
// PIC16F877A Configuration Bit Settings

// 'C' source line config statements

// CONFIG
#pragma config FOSC = EXTRC     // Oscillator Selection bits (RC oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)
#include <xc.h>
#define _XTAL_FREQ 6000000  // 6 MHz external oscillator

// EEPROM SPI Control Pin
#define CS RB0    // Chip Select connected to RE2

// Function Prototypes
void SPI_Init(void);
void SPI_Write(unsigned char data);
unsigned char SPI_Read(void);
void EEPROM_Write(unsigned char address, unsigned char data);
unsigned char EEPROM_Read(unsigned char address);

void main(void) {
    // TRIS Configuration
    TRISC3 = 0;  // SCK as output
    TRISC4 = 1;  // SDI as input
    TRISC5 = 0;  // SDO as output
    TRISB0 = 0;  // CS as output

    CS = 1;      // Deselect EEPROM
    SPI_Init();  // Initialize SPI

    // Write to EEPROM at address 0x05
    EEPROM_Write(0x05, 'A');
    __delay_ms(10);  // Allow write cycle to complete

    // Read from EEPROM at address 0x05
    unsigned char val = EEPROM_Read(0x05);

    while(1);
}

void SPI_Init(void) {
    SSPSTAT = 0x40; // Data sampled in middle, transmit on transition
    SSPCON = 0x21;  // SPI enabled, Master mode, Fosc/16 (6MHz / 16 = 375kHz)
}

void SPI_Write(unsigned char data) {
    SSPBUF = data;
    while(!SSPIF);
    SSPIF = 0;
}

unsigned char SPI_Read(void) {
    SPI_Write(0xFF);        // Send dummy byte to generate clock
    return SSPBUF;          // Read received data
}

void EEPROM_Write(unsigned char address, unsigned char data) {
    // Step 1: Send Write Enable (WREN)
    CS = 0;
    SPI_Write(0x06); // WREN command
    CS = 1;
    __delay_us(5);

    // Step 2: Send Write Command
    CS = 0;
    SPI_Write(0x02);     // WRITE command
    SPI_Write(address);  // Address
    SPI_Write(data);     // Data to write
    CS = 1;
}

unsigned char EEPROM_Read(unsigned char address) {
    unsigned char read_data;

    CS = 0;
    SPI_Write(0x03);        // READ command
    SPI_Write(address);     // Address to read
    read_data = SPI_Read(); // Read the data
    CS = 1;

    return read_data;
}
