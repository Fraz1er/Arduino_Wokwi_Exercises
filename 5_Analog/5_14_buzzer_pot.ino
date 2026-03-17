#define POT_PIN 36
#define BUZZER_PIN 12

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  int potValue = analogRead(POT_PIN);
  int frequency = map(potValue, 0, 4095, 100, 2000);
  
  tone(BUZZER_PIN, frequency);
  delay(10);
}