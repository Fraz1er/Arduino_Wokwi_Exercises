#include <Servo.h>

Servo myservo;
String serialData = "";

void setup() {
  myservo.attach(5);
  Serial.begin(9600);
  myservo.write(90);
  Serial.println("Send 0-180 to control servo");
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      int angle = serialData.toInt();
      angle = constrain(angle, 0, 180);
      myservo.write(angle);
      Serial.print("Servo at: ");
      Serial.println(angle);
      serialData = "";
    } else {
      serialData += c;
    }
  }
}