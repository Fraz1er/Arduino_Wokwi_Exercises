#define LIGHT_PIN 36
#define LED_PIN 13

int sensorMin = 4095;
int sensorMax = 0;
int sensorValue;

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Calibrating...");
  
  while (millis() < 5000) {
    sensorValue = analogRead(LIGHT_PIN);
    
    if (sensorValue > sensorMax) {
      sensorMax = sensorValue;
    }
    
    if (sensorValue < sensorMin) {
      sensorMin = sensorValue;
    }
  }
  
  Serial.print("Calibration complete. Min: ");
  Serial.print(sensorMin);
  Serial.print(" Max: ");
  Serial.println(sensorMax);
}

void loop() {
  sensorValue = analogRead(LIGHT_PIN);
  
  if (sensorValue < (sensorMin + 200)) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
  
  Serial.print("Current: ");
  Serial.println(sensorValue);
  delay(200);
}