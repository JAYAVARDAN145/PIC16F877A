// CONFIG
#pragma config FOSC = EXTRC
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include <xc.h>
#define _XTAL_FREQ 6000000

void uart_init();
void uart_tx(char);
char uart_rx();

char rx_data;

void main() {
    

    uart_init();

    while (1) {
        // If no switch pressed (RB7....RB4 are high), turn off LEDs
        if ((PORTB & 0xF0) == 0xF0) {
            PORTD = 0x00;
        }

        // Check for switch presses and transmit corresponding letter
        if ((PORTB & 0x10) == 0) {       // RB4 pressed
            uart_tx('A'); 
            __delay_ms(100);
        }
        else if ((PORTB & 0x20) == 0) {  // RB5 pressed
            uart_tx('B'); 
            __delay_ms(100);
        }
        else if ((PORTB & 0x40) == 0) {  // RB6 pressed
            uart_tx('C');
            __delay_ms(100);
        }
        else if ((PORTB & 0x80) == 0) {  // RB7 pressed
            uart_tx('D'); 
            __delay_ms(100);
        }

        // On receiving from slave, light LEDs based on character
        if (RCIF) {
            rx_data = uart_rx();
            PORTD = 0x00;  // Clear before setting
            switch (rx_data) {
                case 'a': PORTD = 0x40; break;  // RD6 ON
                case 'b': PORTD = 0x02; break;  // RD1 ON
                case 'c': PORTD = 0x42; break;  // RD6 + RD1
                case 'd': PORTD = 0x00; break;  // All OFF
            }
        }
    }
}

void uart_init() {
    TRISB = 0xF0;     // RB7...RB4 as input for switches
    TRISD = 0x00;     // PORTD as output for LEDs
    TRISC7 = 1;       // RX
    TRISC6 = 0;       // TX
    OPTION_REG &= 0x7F; // Enable PORTB pull-ups
    PORTD = 0x00;

    TXSTA = 0x24;    // TXEN=1, BRGH=1
    RCSTA = 0x90;    // SPEN=1, CREN=1
    SPBRG = 38;      // Baud rate 9600 for 6MHz
}

void uart_tx(char data) {
    while (!TXIF);
    TXREG = data;
}

char uart_rx() {
    while (!RCIF);
    return RCREG;
}
