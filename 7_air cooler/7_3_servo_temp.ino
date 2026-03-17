#include <Servo.h>

Servo myservo;
#define TEMP_PIN 39

float readTemperature() {
  int sensorValue = analogRead(TEMP_PIN);
  float voltage = sensorValue * (3.3 / 4095.0);
  float temperatureC = voltage * 100.0;
  return temperatureC;
}

void setup() {
  myservo.attach(5);
  Serial.begin(9600);
}

void loop() {
  float temp = readTemperature();
  int angle = map(temp, 0, 50, 0, 180);
  angle = constrain(angle, 0, 180);
  
  myservo.write(angle);
  
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print(" C, Servo: ");
  Serial.println(angle);
  
  delay(500);
}