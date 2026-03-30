#include <xc.h>
#include "config.h"
#include "I2C_EEPROM.h"
#define _XTAL_FREQ 16000000

void main(void) {
    // Initialize I2C Master
    I2C_Master_Init(100000);
    
   
    unsigned int Address1 = 0x0023; 
    unsigned char Data1 = 0x41;     
    
    unsigned int Address2 = 0x0028; 
    unsigned char Data2 = 0x42;     
    
    unsigned int Address3 = 0x0036; 
    unsigned char Data3 = 0x43;     
    
    // Write operations
    EEPROM_Write(Address1, Data1); // Write A @ 0x0023
    __delay_ms(10);                
    EEPROM_Write(Address2, Data2); // Write B @ 0x0028
    __delay_ms(10);                
    EEPROM_Write(Address3, Data3); // Write C @ 0x0036
    __delay_ms(10);                
    
    //PORTD for LED output
    TRISD = 0x00;  // PORTD as output
    PORTD = 0x00;  // Initially PORTD as low
    
    // Read and display operations
    __delay_ms(2500);
    PORTD = EEPROM_Read(Address1);  //  Read A 0x41 (RD6,RD0 ON)
    __delay_ms(2500);
    PORTD = EEPROM_Read(Address2);  //  Read B 0x42 (RD6,RD1 ON)
    __delay_ms(2500);
    PORTD = EEPROM_Read(Address3);  // Read C 0x43 (RD6,RD1,RD0 ON)
    __delay_ms(2500);
    PORTD = 0x00;  // Turn off all LEDs
    
    
    while(1) {
        
    }
    return;
}