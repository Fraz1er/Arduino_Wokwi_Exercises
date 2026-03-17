#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;
#define POT_PIN 36
#define BUTTON_PIN 14

int cursorPos = 0;
char character = '*';

void setup() {
  lcd.begin(16, 2);
  lcd.setRGB(255, 255, 255);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  lcd.print("Press button");
}

void loop() {
  int potValue = analogRead(POT_PIN);
  cursorPos = map(potValue, 0, 4095, 0, 15);
  
  lcd.setCursor(cursorPos, 0);
  lcd.blink();
  
  if (digitalRead(BUTTON_PIN) == LOW) {
    lcd.setCursor(cursorPos, 0);
    lcd.print(character);
    delay(200);
    character++;
    if (character > 'z') character = '*';
  }
  
  delay(50);
}