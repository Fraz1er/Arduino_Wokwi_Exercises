#define SOUND_PIN 39

const int numReadings = 10;
int readings[numReadings];
int readIndex = 0;
int total = 0;
int average = 0;

void setup() {
  Serial.begin(9600);
  
  for (int i = 0; i < numReadings; i++) {
    readings[i] = 0;
  }
}

void loop() {
  total = total - readings[readIndex];
  readings[readIndex] = analogRead(SOUND_PIN);
  total = total + readings[readIndex];
  readIndex = (readIndex + 1) % numReadings;
  average = total / numReadings;
  
  int rawValue = analogRead(SOUND_PIN);
  
  Serial.print("Raw:");
  Serial.print(rawValue);
  Serial.print(",Average:");
  Serial.println(average);
  
  delay(20);
}