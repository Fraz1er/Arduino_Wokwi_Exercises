#define LED_PIN 13

int ledState = LOW;
unsigned long previousMillis = 0;
const long onInterval = 500;
const long offInterval = 2000;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  unsigned long currentMillis = millis();
  if (ledState == HIGH && (currentMillis - previousMillis >= onInterval)) {
    ledState = LOW;  // Switch to OFF
    previousMillis = currentMillis;
    digitalWrite(LED_PIN, ledState);
  } 
  else if (ledState == LOW && (currentMillis - previousMillis >= offInterval)) {
    ledState = HIGH;
    previousMillis = currentMillis;
    digitalWrite(LED_PIN, ledState);
  }

}