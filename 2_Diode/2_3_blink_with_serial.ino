#define LED_PIN 13

int ledState = LOW;
unsigned long previousLedMillis = 0;
const long onInterval = 500;
const long offInterval = 2000;

unsigned long previousSerialMillis = 0;
const long serialInterval = 1000;
int secondsCounter = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Program Started - Blinking LED with Counter");
  Serial.println("===========================================");
}

void loop() {
  unsigned long currentMillis = millis();
  
  if (ledState == HIGH && (currentMillis - previousLedMillis >= onInterval)) {
    ledState = LOW;
    previousLedMillis = currentMillis;
    digitalWrite(LED_PIN, ledState);
  } 
  else if (ledState == LOW && (currentMillis - previousLedMillis >= offInterval)) {
    ledState = HIGH;
    previousLedMillis = currentMillis;
    digitalWrite(LED_PIN, ledState);
  }
  
  if (currentMillis - previousSerialMillis >= serialInterval) {
    previousSerialMillis = currentMillis;
    secondsCounter++;
    
    Serial.print("Running for ");
    Serial.print(secondsCounter);
    Serial.println(" seconds");
  }
}