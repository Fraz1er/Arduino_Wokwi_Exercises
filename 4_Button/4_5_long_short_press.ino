#define BUTTON_PIN 21
#define LED_PIN 13
#define BUZZER_PIN 12

int buttonState = 0;
int lastButtonState = 0;
unsigned long pressStartTime = 0;
bool buttonPressed = false;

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
    buttonPressed = true;
    Serial.println("Button pressed");
  }
  
  if (buttonState == LOW && lastButtonState == HIGH) {
    unsigned long pressDuration = millis() - pressStartTime;
    Serial.print("Press duration: ");
    Serial.println(pressDuration);
    
    if (pressDuration < 5000) {
      digitalWrite(LED_PIN, HIGH);
      delay(2000);
      digitalWrite(LED_PIN, LOW);
    } else {
      digitalWrite(BUZZER_PIN, HIGH);
      delay(2000);
      digitalWrite(BUZZER_PIN, LOW);
    }
    
    buttonPressed = false;
  }
  
  lastButtonState = buttonState;
}