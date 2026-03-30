#include <LiquidCrystal.h>

char data_rx;
const int pin_rs = 12, pin_en = 11, pin_d4 = 5, pin_d5 = 4, pin_d6 = 3, pin_d7 = 2;
LiquidCrystal screen(pin_rs, pin_en, pin_d4, pin_d5, pin_d6, pin_d7);

void setup() {
  Serial.begin(9600);
  screen.begin(16, 2);
  screen.print("Receiveing : ");
}

void loop() {
  if (Serial.available() > 0) {
    data_rx = Serial.read();
    screen.setCursor(12, 0);
    screen.print(data_rx);
  }
}
