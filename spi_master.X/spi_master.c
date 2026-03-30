#pragma config FOSC = EXTRC, WDTE = OFF, PWRTE = OFF, BOREN = OFF, LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF
#include <xc.h>
#include <stdint.h>
#define _XTAL_FREQ 4000000

#define UP   RB0
#define DOWN RB1
#define SEND RB2

void SPI_Master_Init(void);
void SPI_Write(uint8_t data);

void main(void)
{
    uint8_t data = 0;
    SPI_Master_Init();

    TRISB = 0x07;   // RB0, RB1, RB2 inputs
    TRISD = 0x00;   // PORTD output
    PORTD = 0x00;

    while (1)
    {
        if (UP) { while (UP); data++; __delay_ms(250); }
        if (DOWN) { while (DOWN); data--; __delay_ms(250); }
        if (SEND) { SPI_Write(data); __delay_ms(250); }
        PORTD = data;
    }
}

void SPI_Master_Init(void)
{
    SSPSTAT = 0x00;     // SMP=0, CKE=0 (Mode 1)
    SSPCON  = 0x20;     // SSPEN=1, CKP=0, Master mode Fosc/4
    TRISC5 = 0;         // SDO output
    TRISC4 = 1;         // SDI input
    TRISC3 = 0;         // SCK output
    ADCON1 = 0x06;      // Digital I/O
}

void SPI_Write(uint8_t data)
{
    SSPBUF = data;
    while(!BF);         // Wait until transmission complete
}
