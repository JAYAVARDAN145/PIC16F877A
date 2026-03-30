// PIC16F877A Configuration Bit Settings
// CONFIG
#pragma config FOSC = EXTRC     // Oscillator Selection bits (RC oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage Programming disabled
#pragma config CPD = OFF        // Data EEPROM Code Protection off
#pragma config WRT = OFF        // Flash Program Memory Write Enable off
#pragma config CP = OFF         // Flash Program Code Protection off

#include <xc.h>
#define _XTAL_FREQ 6000000

// LCD pin connections
#define RS RC3
#define EN RC0
#define LCD PORTD

// Global Variables
float battery_voltage = 17.6; // Default battery voltage
unsigned char is_displayed = 0;

// Function Declarations
void init(void);
void lcd_command(unsigned char);
void lcd_data(unsigned char);
void lcd_init(void);
void keyscane(void);
void show_battery_info(void);
void led_output(float);
void update_status(float);

void main() {
    init();
    while (1) {
        keyscane(); // Scan keypress
    }
}

// Initialize I/O and LCD
void init(void) {
    TRISC = 0x00; // LCD control lines
    TRISD = 0x00; // LCD data lines
    TRISB = 0xF0; // RB4 to RB7 inputs (buttons)
    PORTB = 0x00;
    OPTION_REG &= 0x7F; // Enable PORTB pull-ups

    lcd_init(); // Initialize LCD
}

// LCD Initialization
void lcd_init() {
    lcd_command(0x38); // 8-bit mode, 2 lines, 5x7
    __delay_ms(10);
    lcd_command(0x0C); // Display ON, Cursor OFF
    __delay_ms(10);
    lcd_command(0x01); // Clear Display
    __delay_ms(10);
}

// Send command to LCD
void lcd_command(unsigned char cmd) {
    RS = 0;
    LCD = cmd;
    EN = 1;
    __delay_ms(2);
    EN = 0;
}

// Send data to LCD
void lcd_data(unsigned char data) {
    RS = 1;
    LCD = data;
    EN = 1;
    __delay_ms(2);
    EN = 0;
}

// Scan buttons and take action
void keyscane(void) {
    static unsigned char last_value = 0x00;
    unsigned char value = PORTB & 0xF0;

    if (value != last_value) {
        __delay_ms(50); // debounce
        if ((PORTB & 0xF0) == value) {
            last_value = value;

            switch (value) {
                case 0xE0: // Button 1: Show info
                    if (!is_displayed) {
                        show_battery_info();
                        is_displayed = 1;
                    }
                    break;

                case 0xD0: // Button 2: Increase voltage
                    if (is_displayed) {
                        battery_voltage += 0.1;
                        if (battery_voltage > 27.5) battery_voltage = 27.5;
                        lcd_command(0x87);
                        led_output(battery_voltage);
                        update_status(battery_voltage);
                    }
                    break;

                case 0xB0: // Button 3: Decrease voltage
                    if (is_displayed) {
                        battery_voltage -= 0.1;
                        if (battery_voltage < 15.5) battery_voltage = 15.5;
                        lcd_command(0x87);
                        led_output(battery_voltage);
                        update_status(battery_voltage);
                    }
                    break;

                case 0x70: // Button 4: Reset
                    if (is_displayed) {
                        battery_voltage = 17.6;
                        lcd_command(0x87);
                        led_output(battery_voltage);
                        update_status(battery_voltage);
                    }
                    break;

                default:
                    break;
            }
        }
    }
}

// Display Battery and Status Labels
void show_battery_info() {
    lcd_command(0x01);
    __delay_ms(2);
    lcd_command(0x80); // Row 1
    lcd_data('B'); lcd_data('A'); lcd_data('T'); lcd_data('T'); lcd_data(' ');
    lcd_data(':'); lcd_data(' ');

    lcd_command(0xC0); // Row 2
    lcd_data('S'); lcd_data('T'); lcd_data('A'); lcd_data('T'); lcd_data('U'); lcd_data('S'); lcd_data(':');

    lcd_command(0x87);
    led_output(battery_voltage);
    update_status(battery_voltage);
}

// Display formatted voltage on LCD
void led_output(float voltage) {
    int int_part = (int)voltage;
    int dec_part = (int)((voltage - int_part) * 10);

    lcd_data(0x30 + int_part / 10);      // Tens digit
    lcd_data(0x30 + int_part % 10);      // Units digit
    lcd_data('.');
    lcd_data(0x30 + dec_part);           // Decimal digit
    lcd_data('V');
}

// Display battery status based on voltage range
void update_status(float voltage) {
    lcd_command(0xC8); // Move to status field

    // Clear previous status
    for (int i = 0; i < 6; i++) lcd_data(' ');
    lcd_command(0xC8);

    if (voltage >= 15.5 && voltage <= 17.5) {
        lcd_data('L'); lcd_data('O'); lcd_data('W');
    } else if (voltage >= 17.6 && voltage <= 20.5) {
        lcd_data('M'); lcd_data('E'); lcd_data('D');
        lcd_data('I'); lcd_data('U'); lcd_data('M');
    } else if (voltage >= 20.6 && voltage <= 27.5) {
        lcd_data('H'); lcd_data('I'); lcd_data('G'); lcd_data('H');
    }
}
