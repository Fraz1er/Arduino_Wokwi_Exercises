#define BUTTON_PIN 21
#define LED_PIN 13
#define BUZZER_PIN 12

int buttonState = 0;
int lastButtonState = 0;
unsigned long pressStartTime = 0;
bool longPressTriggered = false;

void setup() {
  pinMode(BUTTON_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  buttonState = digitalRead(BUTTON_PIN);
  
  if (buttonState == HIGH && lastButtonState == LOW) {
    pressStartTime = millis();
    longPressTriggered = false;
    Serial.println("Button pressed");
  }
  
  if (buttonState == HIGH && !longPressTriggered) {
    unsigned long currentPressDuration = millis() - pressStartTime;
    
    if (currentPressDuration >= 5000) {
      digitalWrite(BUZZER_PIN, HIGH);
      longPressTriggered = true;
      Serial.println("Long press detected - buzzer ON");
    }
  }
  
  if (buttonState == LOW && lastButtonState == HIGH) {
    digitalWrite(BUZZER_PIN, LOW);
    
    if (!longPressTriggered) {
      unsigned long pressDuration = millis() - pressStartTime;
      Serial.print("Short press - LED ON for ");
      Serial.println(pressDuration);
      digitalWrite(LED_PIN, HIGH);
      delay(2000);
      digitalWrite(LED_PIN, LOW);
    } else {
      Serial.println("Long press ended - buzzer OFF");
    }
  }
  
  lastButtonState = buttonState;
}