#define LED_PIN 13

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Analog Blink Started - 1 second ON, 1 second OFF");
}

void loop() {
  analogWrite(LED_PIN, 255);
  Serial.println("LED ON (255)");
  delay(1000);
  
  // Turn LED completely OFF
  analogWrite(LED_PIN, 0);
  Serial.println("LED OFF (0)");
  delay(1000);
}