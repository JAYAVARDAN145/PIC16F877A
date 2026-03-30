#include "header1.h"

int key_scan(void)
{
    const char keys[4][4] = {
        {'1','2','3','A'},
        {'4','5','6','B'},
        {'7','8','9','C'},
        {'*','0','#','D'}
    };

    TRISB = 0b00001111;  // RB0-RB3 inputs (columns), RB4-RB7 outputs (rows)
    LATB |= 0xF0;        // Set rows high

    for (int row = 0; row < 4; row++) {
        LATB = (LATB & 0x0F) | ~(1 << (row + 4));  // Pull one row low
        __delay_ms(3);

        for (int col = 0; col < 4; col++) {
            if ((PORTB & (1 << col)) == 0) {  // Check columns
                while ((PORTB & (1 << col)) == 0);
                return keys[row][col];
            }
        }
    }
    return 0;
}
