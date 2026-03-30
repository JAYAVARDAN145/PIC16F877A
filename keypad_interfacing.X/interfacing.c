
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

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#define _XTAL_FREQ 6000000


// LCD Pin Definitions 
#define RS RC0
#define EN RC3
#define LCD PORTB


// Rows: RD0, RD1, RD2, RD3 ? Output
// Cols: RD4, RD5, RD6, RD7 ? Input

// === Function Prototypes ===
void LCD_Command(unsigned char);
void LCD_Char(unsigned char);
void LCD_Init();
void LCD_DisplayText(char[]);
void Keypad_Init();
char Keypad_Scan();

//LCD Functions 
void LCD_Command(unsigned char cmd) {
    RS = 0;
    LCD = cmd;
    EN = 1;
    __delay_ms(1);
    EN = 0;
    __delay_ms(1);
}

void LCD_Char(unsigned char data) {
    RS = 1;
    LCD = data;
    EN = 1;
    __delay_ms(1);
    EN = 0;
    __delay_ms(1);
}

void LCD_Init() {
    TRISB = 0x00;   // LCD Data lines output
    TRISC0 = 0;     // RS
    TRISC3 = 0;     // EN
    
    LCD_Command(0x38); // 8-bit, 2-line
    LCD_Command(0x0C); // Display ON, Cursor OFF
    LCD_Command(0x01); // Clear display
    __delay_ms(2);
    LCD_Command(0x80); // Cursor to 1st line
}

void LCD_DisplayText(char text[]) {
    int i = 0;
    while (text[i] != '\0') {
        LCD_Char(text[i]);
        i++;
    }
}

// === Keypad Functions ===
void Keypad_Init() {
    TRISD = 0xF0; // RD0?RD3 output, RD4?RD7 input
    PORTD = 0xFF; 
}

char Keypad_Scan() {
    PORTD = 0x0E; // RD0 LOW
    __delay_ms(10);
    if (RD4 == 0) return '1';
    if (RD5 == 0) return '2';
    if (RD6 == 0) return '3';
    if (RD7 == 0) return 'A';

    PORTD = 0x0D; // RD1 LOW
    __delay_ms(10);
    if (RD4 == 0) return '4';
    if (RD5 == 0) return '5';
    if (RD6 == 0) return '6';
    if (RD7 == 0) return 'B';

    PORTD = 0x0B; // RD2 LOW
    __delay_ms(10);
    if (RD4 == 0) return '7';
    if (RD5 == 0) return '8';
    if (RD6 == 0) return '9';
    if (RD7 == 0) return 'C';

    PORTD = 0x07; // RD3 LOW
    __delay_ms(10);
    if (RD4 == 0) return '*';
    if (RD5 == 0) return '0';
    if (RD6 == 0) return '#';
    if (RD7 == 0) return 'D';

    return 0;
}

// === Main Function ===
void main() {
    LCD_Init();
    Keypad_Init();

    LCD_DisplayText("Press Key:");
    LCD_Command(0xC0); // Move to 2nd line

    char key;

    while (1) {
        key = Keypad_Scan();
        if (key != 0) {
            LCD_Char(key);
            __delay_ms(300);
            while (Keypad_Scan() != 0); // Wait for release
        }
    }
}
