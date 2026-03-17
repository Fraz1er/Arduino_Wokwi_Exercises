#define LED_PIN 13
#define FADE_DELAY 15

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("LED Fade Effect Started");
  Serial.println("Fading IN then OUT continuously");
  Serial.println("--------------------------------");
}

void loop() {
  Serial.println("--- Fading IN ---");
  for (int brightness = 0; brightness <= 255; brightness++) {
    analogWrite(LED_PIN, brightness);
    delay(FADE_DELAY);
    
    // Print at key points (every 25% of the fade)
    if (brightness == 0) {
      Serial.println("  0% (off)");
    } else if (brightness == 64) {
      Serial.println(" 25% brightness");
    } else if (brightness == 128) {
      Serial.println(" 50% brightness");
    } else if (brightness == 192) {
      Serial.println(" 75% brightness");
    } else if (brightness == 255) {
      Serial.println("100% (max brightness)");
    }
  }
  
  Serial.println("--- Fading OUT ---");
  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(LED_PIN, brightness);
    delay(FADE_DELAY);
    
    // Print at key points
    if (brightness == 255) {
      Serial.println("100% (max brightness)");
    } else if (brightness == 192) {
      Serial.println(" 75% brightness");
    } else if (brightness == 128) {
      Serial.println(" 50% brightness");
    } else if (brightness == 64) {
      Serial.println(" 25% brightness");
    } else if (brightness == 0) {
      Serial.println("  0% (off)");
    }
  }
  
  Serial.println("--------------------------------");
  delay(500);
}