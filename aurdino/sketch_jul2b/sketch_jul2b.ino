#define LED1 3
#define LED2 4
#define S1 13
#define S2 12

void setup() {
  pinMode(S1, INPUT_PULLUP);
  pinMode(S2, INPUT_PULLUP);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
}

void loop() {
  if (digitalRead(S1) == LOW) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, LOW);
  }
  else if (digitalRead(S2) == LOW) {
    digitalWrite(LED2, HIGH);
    digitalWrite(LED1, LOW);
  }
  else {
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
  }
}
