#include <xc.h>
#include <stdio.h>
#define _XTAL_FREQ 20000000

// CONFIGURATION
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = OFF
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

// LCD Pin Definition
#define LCD_DATA PORTD
#define RS RC1
#define EN RC2

// --------- LCD Functions ----------
void LCD_Command(unsigned char cmd) {
    RS = 0; EN = 1;
    LCD_DATA = cmd;
    __delay_ms(1);
    EN = 0;
}

void LCD_Char(unsigned char data) {
    RS = 1; EN = 1;
    LCD_DATA = data;
    __delay_ms(1);
    EN = 0;
}

void LCD_Init() {
    TRISD = 0x00;
    TRISC1 = 0; TRISC2 = 0;

    __delay_ms(20);
    LCD_Command(0x38); // 8-bit, 2 lines
    LCD_Command(0x0C); // Display ON
    LCD_Command(0x06); // Entry mode
    LCD_Command(0x01); // Clear
    __delay_ms(2);
}

void LCD_Set_Cursor(unsigned char row, unsigned char col) {
    LCD_Command((row == 1 ? 0x80 : 0xC0) + col - 1);
}

void LCD_Print_String(const char *str) {
    while(*str) LCD_Char(*str++);
}

// --------- I2C Functions ----------
void I2C_Init(void) {
    SSPCON = 0x28;
    SSPSTAT = 0x00;
    SSPADD = ((_XTAL_FREQ / 4) / 100000) - 1;
    TRISC3 = 1; TRISC4 = 1;
}

void I2C_Start(void) { SEN = 1; while(SEN); }
void I2C_RepeatedStart(void) { RSEN = 1; while(RSEN); }
void I2C_Stop(void) { PEN = 1; while(PEN); }

void I2C_Write(unsigned char data) {
    SSPBUF = data;
    while(BF);
    while(SSPSTATbits.R_nW);
    while(!SSPIF); SSPIF = 0;
}

unsigned char I2C_Read(unsigned char ack) {
    RCEN = 1; while(!BF);
    unsigned char val = SSPBUF;
    ACKDT = !ack;
    ACKEN = 1; while(ACKEN);
    return val;
}

// --------- BCD Conversion ----------
unsigned char BCD2DEC(unsigned char bcd) {
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

unsigned char DEC2BCD(unsigned char dec) {
    return ((dec / 10) << 4) | (dec % 10);
}

// --------- DS3232 Variables ----------
typedef struct {
    unsigned char hour, min, sec, pm;
} Time;



typedef struct {
    unsigned char day, date, month, year;
} Date;

#define DS3232_ADDR 0xD0

// --------- DS3232 Functions ----------
void DS3232_SetTime(Time *t) {
    I2C_Start();
    I2C_Write(DS3232_ADDR);
    I2C_Write(0x00);
    I2C_Write(DEC2BCD(t->sec));
    I2C_Write(DEC2BCD(t->min));

    unsigned char hr = DEC2BCD(t->hour) | 0x40; // set 12-hour mode (bit 6 = 1)
    if(t->pm) hr |= 0x20;                       // set PM bit (bit 5)
    I2C_Write(hr);

    I2C_Stop();
}

void DS3232_SetDate(Date *d) {
    I2C_Start();
    I2C_Write(DS3232_ADDR);
    I2C_Write(0x03);
    I2C_Write(DEC2BCD(d->day));
    I2C_Write(DEC2BCD(d->date));
    I2C_Write(DEC2BCD(d->month));
    I2C_Write(DEC2BCD(d->year));
    I2C_Stop();
}

void DS3232_GetTime(Time *t) {
    unsigned char hr;

    I2C_Start();
    I2C_Write(DS3232_ADDR);
    I2C_Write(0x00);
    I2C_RepeatedStart();
    I2C_Write(DS3232_ADDR | 1);

    t->sec = BCD2DEC(I2C_Read(1));
    t->min = BCD2DEC(I2C_Read(1));
    hr = I2C_Read(0);

    // Check 12/24 hour mode (bit 6)
    if (hr & 0x40) {
        // 12-hour mode
        t->pm = (hr & 0x20) ? 1 : 0;  // bit 5 = PM
        t->hour = BCD2DEC(hr & 0x1F); // lower 5 bits for hour
    } else {
        // 24-hour mode (convert to 12-hour)
        unsigned char hour24 = BCD2DEC(hr & 0x3F);
        if (hour24 == 0) {
            t->hour = 12; t->pm = 0;
        } else if (hour24 < 12) {
            
            t->hour = hour24; t->pm = 0;
        } else if (hour24 == 12) {
            t->hour = 12; t->pm = 1;
        } else {
            t->hour = hour24 - 12; t->pm = 1;
        }
    }

    I2C_Stop();
}

void DS3232_GetDate(Date *d) {
    I2C_Start();
    I2C_Write(DS3232_ADDR);
    I2C_Write(0x03);
    I2C_RepeatedStart();
    I2C_Write(DS3232_ADDR | 1);

    d->day = BCD2DEC(I2C_Read(1));
    d->date = BCD2DEC(I2C_Read(1));
    d->month = BCD2DEC(I2C_Read(1));
    d->year = BCD2DEC(I2C_Read(0));

    I2C_Stop();
}

// --------- MAIN ----------
void main() {
    LCD_Init();
    I2C_Init();

    // Set initial time and date (run once)
    Time t = {11, 59, 30, 1};   // 11:59:30 PM
    Date d = {2, 21, 7, 25};    // Tue, 21-07-2025

    DS3232_SetTime(&t);
    DS3232_SetDate(&d);

    // After first run, comment these lines:
    // DS3232_SetTime(&t);
    // DS3232_SetDate(&d);

    Time now;
    Date today;
    char line[20];

    while(1) {
        DS3232_GetTime(&now);
        DS3232_GetDate(&today);

        // Display time
        LCD_Set_Cursor(1, 1);
        sprintf(line, "TIME:%02d:%02d:%02d %s",
                now.hour, now.min, now.sec, now.pm ? "PM" : "AM");
        LCD_Print_String(line);

        // Display date
        LCD_Set_Cursor(2, 1);
        sprintf(line, "DATE:%02d-%02d-20%02d",
                today.date, today.month, today.year);
        LCD_Print_String(line);

        __delay_ms(500);
    }
}
