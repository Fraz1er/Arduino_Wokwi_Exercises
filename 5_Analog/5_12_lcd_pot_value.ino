#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;
#define POT_PIN 36

void setup() {
  lcd.begin(16, 2);
  lcd.setRGB(0, 255, 255);
  lcd.print("Pot Value:");
}

void loop() {
  int potValue = analogRead(POT_PIN);
  
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(potValue);
  
  delay(100);
}