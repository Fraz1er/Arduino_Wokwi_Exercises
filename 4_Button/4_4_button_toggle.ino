#define BUTTON_PIN 21
#define LED_PIN 13

int buttonState = 0;
int lastButtonState = 0;
int ledState = LOW;

void setup() {
  pinMode(BUTTON_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  digitalWrite(LED_PIN, ledState);
}

void loop() {
  buttonState = digitalRead(BUTTON_PIN);
  
  if (buttonState != lastButtonState) {
    if (buttonState == HIGH) {
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
      Serial.print("LED toggled: ");
      Serial.println(ledState);
      delay(50);
    }
    lastButtonState = buttonState;
  }
}