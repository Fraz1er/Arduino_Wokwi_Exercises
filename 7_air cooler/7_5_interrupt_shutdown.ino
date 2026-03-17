#include <Servo.h>

Servo myservo;
#define TEMP_PIN 39
#define RELAY_PIN 12
#define TOUCH_PIN 4
#define LED_PIN 13

volatile bool emergencyShutdown = false;
float readTemperature() {
  int sensorValue = analogRead(TEMP_PIN);
  float voltage = sensorValue * (3.3 / 4095.0);
  float temperatureC = voltage * 100.0;
  return temperatureC;
}

void IRAM_ATTR myISR() {
  emergencyShutdown = true;
}

void setup() {
  myservo.attach(5);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(TOUCH_PIN, INPUT);
  
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  
  attachInterrupt(digitalPinToInterrupt(TOUCH_PIN), myISR, RISING);
  
  Serial.begin(9600);
  Serial.println("System started - Touch sensor for emergency shutdown");
}

void loop() {
  if (emergencyShutdown) {
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    myservo.write(0);
    Serial.println("EMERGENCY SHUTDOWN ACTIVE - System halted");
    while(1) {
      delay(1000);
    }
  }
  
  float temp = readTemperature();
  int angle = map(temp, 0, 50, 0, 180);
  angle = constrain(angle, 0, 180);
  
  myservo.write(angle);
  digitalWrite(LED_PIN, HIGH);
  
  if (temp > 28.0) {
    digitalWrite(RELAY_PIN, HIGH);
  } else {
    digitalWrite(RELAY_PIN, LOW);
  }
  
  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" C, Servo: ");
  Serial.print(angle);
  Serial.print(", Relay: ");
  
  if (temp > 28.0) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }
  
  delay(500);
}