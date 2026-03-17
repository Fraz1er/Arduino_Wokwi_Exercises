#include <Servo.h>

Servo myservo;
#define POT_PIN 36

void setup() {
  myservo.attach(5);
  Serial.begin(9600);
}

void loop() {
  int potValue = analogRead(POT_PIN);
  int angle = map(potValue, 0, 4095, 0, 180);
  myservo.write(angle);
  Serial.println(angle);
  delay(15);
}