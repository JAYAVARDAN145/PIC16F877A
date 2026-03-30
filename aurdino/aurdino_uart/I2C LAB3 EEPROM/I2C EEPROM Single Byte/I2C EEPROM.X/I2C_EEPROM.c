// I2C_EEPROM.c
#include <xc.h>
#include "I2C_EEPROM.h"
#define _XTAL_FREQ 16000000
#define EEPROM_Address_R  0xA1  // DATA SHEET READ
#define EEPROM_Address_W  0xA0  // DATA SHEET WRITE

//---------------[ I2C Master Functions ]---------------
void I2C_Master_Init(const unsigned long baud)
{
    SSPCON = 0b00101000;    // I2C Master mode, SSP Enable
    SSPCON2 = 0;            // Clear control register
    SSPADD = (_XTAL_FREQ/(4*baud))-1;  // Set baud rate
    SSPSTAT = 0;            // Clear status register
    TRISC3 = 1;             // SCL pin as input
    TRISC4 = 1;             // SDA pin as input
}

void I2C_Master_Wait()
{
    while ((SSPSTAT & 0x04) || (SSPCON2 & 0x1F));
}

void I2C_Master_Start()
{
    I2C_Master_Wait();
    SEN = 1;                // Initiate Start condition
}

void I2C_Master_RepeatedStart()
{
    I2C_Master_Wait();
    RSEN = 1;               // Initiate Repeated Start condition
}

void I2C_Master_Stop()
{
    I2C_Master_Wait();
    PEN = 1;                // Initiate Stop condition
}

unsigned char I2C_Master_Write(unsigned char data)
{
    I2C_Master_Wait();
    SSPBUF = data;          // Load data to transmit buffer
    while(!SSPIF);          // Wait Until Completion
    SSPIF = 0;              // Clear interrupt flag
    return ACKSTAT;         // Return ACK status (0=ACK, 1=NACK)
}

unsigned char I2C_Read_Byte(void)
{
    //---[ Receive & Return A Byte ]---
    I2C_Master_Wait();
    RCEN = 1;               // Enable & Start Reception
    while(!SSPIF);          // Wait Until Completion
    SSPIF = 0;              // Clear The Interrupt Flag Bit
    I2C_Master_Wait();
    return SSPBUF;          // Return The Received Byte
}

void I2C_ACK(void)
{
    ACKDT = 0;              // 0 -> ACK
    I2C_Master_Wait();
    ACKEN = 1;              // Send ACK
}

void I2C_NACK(void)
{
    ACKDT = 1;              // 1 -> NACK
    I2C_Master_Wait();
    ACKEN = 1;              // Send NACK
}

//======================================================
//---------------[ I2C EEPROM Routines ]----------------
//------------------------------------------------------

//-----[ Write Operations ]-----
// EEPROM Write Byte
void EEPROM_Write(unsigned int add, unsigned char data)
{
    I2C_Master_Start();
    
    // Wait Until EEPROM Is IDLE
    while(I2C_Master_Write(EEPROM_Address_W)) {
        I2C_Master_Stop();
        __delay_ms(5);      // Wait if EEPROM is busy
        I2C_Master_Start();
    }
    
    I2C_Master_Write(add>>8);           // Send high byte address
    I2C_Master_Write((unsigned char)add); // Send low byte address
    I2C_Master_Write(data);             // Send data
    I2C_Master_Stop();
}

// EEPROM Write Page
void EEPROM_Write_Page(unsigned int add, unsigned char* data, unsigned char len)
{
    I2C_Master_Start();
    
    // Wait Until EEPROM Is IDLE
    while(I2C_Master_Write(EEPROM_Address_W))
        I2C_Master_RepeatedStart();
    
    I2C_Master_Write(add>>8);           // Send high byte address
    I2C_Master_Write((unsigned char)add); // Send low byte address
    for(unsigned int i=0; i<len; i++)
        I2C_Master_Write(data[i]);      // Send data bytes
    I2C_Master_Stop();
}

//-----------------------------
//-----[ Read Operations ]-----
//---[ Byte Read ]---
unsigned char EEPROM_Read(unsigned int add)
{
    unsigned char Data;
    I2C_Master_Start();
    
    // Wait Until EEPROM Is IDLE
    while(I2C_Master_Write(EEPROM_Address_W)) {
        I2C_Master_Stop();
        __delay_ms(5);      // Wait if EEPROM is busy
        I2C_Master_Start();
    }
    
    I2C_Master_Write(add>>8);           // Send high byte address
    I2C_Master_Write((unsigned char)add); // Send low byte address
    I2C_Master_RepeatedStart();         // Restart for read
    
    I2C_Master_Write(EEPROM_Address_R); // Send read address
    Data = I2C_Read_Byte();             // Read data
    I2C_NACK();                         // Send NACK
    I2C_Master_Stop();
    
    return Data;
}

//---[ Sequential Read ]---
void EEPROM_Read_Page(unsigned int add, unsigned char* data, unsigned int len)
{
    I2C_Master_Start();
    
    // Wait Until EEPROM Is IDLE
    while(I2C_Master_Write(EEPROM_Address_W))
        I2C_Master_RepeatedStart();
    
    I2C_Master_Write(add>>8);           // Send high byte address
    I2C_Master_Write((unsigned char)add); // Send low byte address  
    I2C_Master_RepeatedStart();         // Restart for read
    I2C_Master_Write(EEPROM_Address_R); // Send read address
    
    for(unsigned int i=0; i<len; i++)
    {
        data[i] = I2C_Read_Byte();      // Read data byte
        if(i < len-1)
            I2C_ACK();                  // ACK all except last byte
    }
    I2C_NACK();                         // NACK the last byte
    I2C_Master_Stop();
}