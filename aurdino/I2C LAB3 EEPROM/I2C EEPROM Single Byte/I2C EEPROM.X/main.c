#include <xc.h>
#include "config.h"
#include "I2C_EEPROM.h"
#define _XTAL_FREQ 16000000

void main(void) {

    I2C_Master_Init(100000);

    // Data Write Section
    unsigned int Address1 = 0x0023; // Address for A
    unsigned int Address2 = 0x0028; // Address for B
    unsigned int Address3 = 0x0036; // Address for C

    unsigned char Data1 = 0x41; // 'A'
    unsigned char Data2 = 0x42; // 'B'
    unsigned char Data3 = 0x43; // 'C'

    EEPROM_Write(Address1, Data1); // Write 'A'
    EEPROM_Write(Address2, Data2); // Write 'B'
    EEPROM_Write(Address3, Data3); // Write 'C'
    __delay_ms(10);                // Write cycle delay

    // Read and Display on PORTD
    TRISD = 0x00; 
    PORTD = 0x00;

    __delay_ms(2000);
    PORTD = EEPROM_Read(Address1);  // Should output 0x41
    __delay_ms(2000);
    PORTD = EEPROM_Read(Address2);  // Should output 0x42
    __delay_ms(2000);
    PORTD = EEPROM_Read(Address3);  // Should output 0x43
    __delay_ms(2000);
    PORTD = 0x00;

    while(1);
}
