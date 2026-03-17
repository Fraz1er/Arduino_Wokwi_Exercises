#include <Servo.h>

Servo myservo;
#define TEMP_PIN 39
#define RELAY_PIN 12

float readTemperature() {
  int sensorValue = analogRead(TEMP_PIN);
  float voltage = sensorValue * (3.3 / 4095.0);
  float temperatureC = voltage * 100.0;
  return temperatureC;
}

void setup() {
  myservo.attach(5);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  Serial.begin(9600);
}

void loop() {
  float temp = readTemperature();
  int angle = map(temp, 0, 50, 0, 180);
  angle = constrain(angle, 0, 180);
  
  myservo.write(angle);
  
  if (temp > 28.0) {
    digitalWrite(RELAY_PIN, HIGH);
    Serial.print("RELAY ON - Temperature above 28C: ");
  } else {
    digitalWrite(RELAY_PIN, LOW);
    Serial.print("RELAY OFF - Temperature: ");
  }
  
  Serial.print(temp);
  Serial.print(" C, Servo: ");
  Serial.println(angle);
  
  delay(500);
}