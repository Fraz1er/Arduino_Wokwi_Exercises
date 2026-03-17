#define LED_PIN 13

byte bitmask;
unsigned long lastBlinkTime = 0;
int bitIndex = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  
  Serial.println("Enter a bitmask (e.g., 10101010):");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    
    if (input.length() == 8) {
      bitmask = 0;
      for (int i = 0; i < 8; i++) {
        if (input.charAt(i) == '1') {
          bitmask |= (1 << (7 - i));
        }
      }
      
      Serial.print("Bitmask set to: ");
      Serial.println(bitmask, BIN);
      bitIndex = 0;
    }
  }
  
  unsigned long currentMillis = millis();
  
  if (currentMillis - lastBlinkTime >= 500) {
    lastBlinkTime = currentMillis;
    
    if (bitmask & (1 << bitIndex)) {
      digitalWrite(LED_PIN, HIGH);
    } else {
      digitalWrite(LED_PIN, LOW);
    }
    
    bitIndex = (bitIndex + 1) % 8;
  }
}