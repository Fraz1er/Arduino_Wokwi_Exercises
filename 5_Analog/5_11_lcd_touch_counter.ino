#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;
#define TOUCH_PIN 4
int counter = 0;
bool lastTouchState = false;

void setup() {
  lcd.begin(16, 2);
  lcd.setRGB(255, 255, 0);
  lcd.print("Touch Counter:");
}

void loop() {
  int touchValue = touchRead(TOUCH_PIN);
  bool touched = (touchValue < 40);
  
  if (touched && !lastTouchState) {
    counter++;
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(counter);
  }
  
  lastTouchState = touched;
  delay(100);
}