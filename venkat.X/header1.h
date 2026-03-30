#ifndef HEADER1_H
#define HEADER1_H

#include <xc.h>

// ==================== CONFIGURATION BITS ====================

#pragma config FOSC = ECHPIO6
#pragma config PLLCFG = OFF
#pragma config PRICLKEN = OFF
#pragma config FCMEN = OFF
#pragma config IESO = OFF
#pragma config PWRTEN = OFF
#pragma config BOREN = SBORDIS
#pragma config BORV = 190
#pragma config WDTEN = OFF
#pragma config WDTPS = 32768
#pragma config CCP2MX = PORTC1
#pragma config PBADEN = OFF
#pragma config CCP3MX = PORTB5
#pragma config HFOFST = OFF
#pragma config T3CMX = PORTC0
#pragma config P2BMX = PORTB5
#pragma config MCLRE = EXTMCLR
#pragma config STVREN = OFF
#pragma config LVP = OFF
#pragma config XINST = OFF
#pragma config CP0 = OFF
#pragma config CP1 = OFF
#pragma config CPB = OFF
#pragma config CPD = OFF
#pragma config WRT0 = OFF
#pragma config WRT1 = OFF
#pragma config WRTC = OFF
#pragma config WRTB = OFF
#pragma config WRTD = OFF
#pragma config EBTR0 = OFF
#pragma config EBTR1 = OFF
#pragma config EBTRB = OFF

// ==================== USER DEFINES ====================

#define _XTAL_FREQ 4000000

// LED pins
#define GREEN_LED LATAbits.LATA0
#define YELLOW_LED LATAbits.LATA1
#define RED_LED LATAbits.LATA2

// DIP switches
#define DIP1 PORTBbits.RB4
#define DIP2 PORTBbits.RB5

// Clock output
#define CLOCK_OUT LATBbits.LATB6

// LCD pins
#define RS LATCbits.LATC0
#define EN LATCbits.LATC1

// ==================== FUNCTION PROTOTYPES ====================

// LCD
void lcd_init(void);
void lcd_cmd(int cmd);
void lcd_data(int data);
void lcd_enable(void);
void lcd_string(char *str);

// Keypad
int key_scan(void);

// Password & square wave
void generate_square_wave(unsigned int seconds);
void lcd_display_dip_status(void);

  

#endif
