#pragma config FOSC = EXTRC, WDTE = OFF, PWRTE = OFF, BOREN = OFF, LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF
#include <xc.h>
#include <stdint.h>

volatile uint8_t Data;

void SPI_Slave_Init(void)
{
    // SPI Slave mode with SS enabled (SS pin must be low for communication)
    SSPSTAT = 0x00;   // SMP=0, CKE=0 (Mode 1)
    SSPCON = 0x24;    // SSPEN=1, CKP=0, SSPM3..0=0100 (Slave mode, SS enabled)

    // Configure pins
    TRISC5 = 0;       // SDO -> output
    TRISC4 = 1;       // SDI -> input
    TRISC3 = 1;       // SCK -> input
    TRISA5 = 1;       // SS  -> input

    // Make SS (RA5) digital
    ADCON1 = 0x06;

    // Enable interrupts
    SSPIF = 0;
    SSPIE = 1;
    PEIE = 1;
    GIE = 1;
}

void __interrupt() ISR(void)
{
    if (SSPIF)
    {
        Data = SSPBUF;   // Read received data
        SSPIF = 0;       // Clear interrupt flag
    }
}

void main(void)
{
    SPI_Slave_Init();
    TRISB = 0x00;       // PORTB as output

    while (1)
    {
        PORTB = Data;   // Display received data
    }
}
