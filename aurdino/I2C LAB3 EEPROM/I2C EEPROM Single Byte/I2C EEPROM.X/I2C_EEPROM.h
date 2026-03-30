#ifndef I2C_EEPROM_H
#define I2C_EEPROM_H

void I2C_Master_Init(const unsigned long);
void I2C_Master_Wait(void);
void I2C_Master_Start(void);
void I2C_Master_RepeatedStart(void);
void I2C_Master_Stop(void);
unsigned char I2C_Master_Write(unsigned char);
unsigned char I2C_Read_Byte(void);
void I2C_ACK(void);
void I2C_NACK(void);

void EEPROM_Write(unsigned int, unsigned char);
unsigned char EEPROM_Read(unsigned int);
void EEPROM_Write_Page(unsigned int, unsigned char*, unsigned char);
void EEPROM_Read_Page(unsigned int, unsigned char*, unsigned int);

#endif
