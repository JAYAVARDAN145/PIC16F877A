#include <xc.h>
#include "I2C_EEPROM.h"
#define _XTAL_FREQ 16000000
#define EEPROM_Address_R  0xA1
#define EEPROM_Address_W  0xA0

void I2C_Master_Init(const unsigned long baud)
{
    SSPCON = 0b00101000;
    SSPCON2 = 0;
    SSPADD = (_XTAL_FREQ/(4*baud)) - 1;
    SSPSTAT = 0;
    TRISC3 = 1;
    TRISC4 = 1;
}
void I2C_Master_Wait() { while ((SSPSTAT & 0x04) || (SSPCON2 & 0x1F)); }
void I2C_Master_Start() { I2C_Master_Wait(); SEN = 1; }
void I2C_Master_RepeatedStart() { I2C_Master_Wait(); RSEN = 1; }
void I2C_Master_Stop() { I2C_Master_Wait(); PEN = 1; }

unsigned char I2C_Master_Write(unsigned char data)
{
    I2C_Master_Wait();
    SSPBUF = data;
    while (!SSPIF);
    SSPIF = 0;
    return ACKSTAT;
}
unsigned char I2C_Read_Byte()
{
    I2C_Master_Wait();
    RCEN = 1;
    while (!SSPIF);
    SSPIF = 0;
    I2C_Master_Wait();
    return SSPBUF;
}
void I2C_ACK()  { ACKDT = 0; I2C_Master_Wait(); ACKEN = 1; }
void I2C_NACK() { ACKDT = 1; I2C_Master_Wait(); ACKEN = 1; }

// EEPROM Write Single Byte
void EEPROM_Write(unsigned int add, unsigned char data)
{
    I2C_Master_Start();
    while (I2C_Master_Write(EEPROM_Address_W));
    I2C_Master_Write(add >> 8);
    I2C_Master_Write((unsigned char)add);
    I2C_Master_Write(data);
    I2C_Master_Stop();
}

// EEPROM Read Single Byte
unsigned char EEPROM_Read(unsigned int add)
{
    unsigned char Data;
    I2C_Master_Start();
    while (I2C_Master_Write(EEPROM_Address_W));
    I2C_Master_Write(add >> 8);
    I2C_Master_Write((unsigned char)add);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(EEPROM_Address_R);
    Data = I2C_Read_Byte();
    I2C_NACK();
    I2C_Master_Stop();
    return Data;
}

// Optional: EEPROM Page Write and Read
void EEPROM_Write_Page(unsigned int add, unsigned char* data, unsigned char len)
{
    I2C_Master_Start();
    while (I2C_Master_Write(EEPROM_Address_W));
    I2C_Master_Write(add >> 8);
    I2C_Master_Write((unsigned char)add);
    for (unsigned int i = 0; i < len; i++)
        I2C_Master_Write(data[i]);
    I2C_Master_Stop();
}

void EEPROM_Read_Page(unsigned int add, unsigned char* data, unsigned int len)
{
    I2C_Master_Start();
    while (I2C_Master_Write(EEPROM_Address_W));
    I2C_Master_Write(add >> 8);
    I2C_Master_Write((unsigned char)add);
    I2C_Master_RepeatedStart();
    I2C_Master_Write(EEPROM_Address_R);
    for (unsigned int i = 0; i < len; i++) {
        data[i] = I2C_Read_Byte();
        I2C_ACK();
    }
    I2C_Master_Stop();
}
