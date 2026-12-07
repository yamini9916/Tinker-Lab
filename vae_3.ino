#include <LiquidCrystal.h>

#define TMP36_PIN A0        // TMP36 output pin -> A0
int BUZ = 13;
int threshold = 27;         // temperature limit in °C
int led = 10;

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void setup() {
  lcd.begin(16, 2);
  pinMode(BUZ, OUTPUT);
  pinMode(led, OUTPUT);
}

void loop() {
  // Read TMP36 and convert to °C
  int raw = analogRead(TMP36_PIN);
  float voltage = raw * 5.0 / 1024.0;
  float tempC = (voltage - 0.5) * 100.0;

  // Row 0: temperature
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(tempC, 1);
  lcd.print((char)223);     // degree symbol
  lcd.print("C  ");

  // Row 1: warning or normal status
  lcd.setCursor(0, 1);
  if (tempC > threshold) {
    digitalWrite(BUZ, HIGH);
    lcd.print("WARNING !       ");
    digitalWrite(led, HIGH);
  } else if (tempC < 0) {
    digitalWrite(BUZ, LOW);
    lcd.print("Temp Below 0!");
    digitalWrite(led, HIGH);
    delay(1000);
    digitalWrite(led, LOW);
    delay(1000);
  } else {
    digitalWrite(BUZ, LOW);
    lcd.print("Normal          ");
    digitalWrite(led, LOW);
  }

  delay(500);
}
