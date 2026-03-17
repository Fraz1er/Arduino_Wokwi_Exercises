#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "test.mosquitto.org";
const int mqtt_port = 1883;
const char* send_topic = "esp32/gui/sensor";
const char* receive_topic = "esp32/gui/command";

WiFiClient espClient;
PubSubClient client(espClient);

#define LED_PIN 13
#define SENSOR_PIN 36

void callback(char* topic, byte* message, unsigned int length) {
  String command;
  for (int i = 0; i < length; i++) {
    command += (char)message[i];
  }
  
  Serial.print("Command: ");
  Serial.println(command);
  
  if (command == "LED_ON") {
    digitalWrite(LED_PIN, HIGH);
    client.publish(send_topic, "LED_ON");
  } else if (command == "LED_OFF") {
    digitalWrite(LED_PIN, LOW);
    client.publish(send_topic, "LED_OFF");
  } else if (command == "READ_SENSOR") {
    int value = analogRead(SENSOR_PIN);
    client.publish(send_topic, String(value).c_str());
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  
  while (!client.connected()) {
    if (client.connect("ESP32GUI")) {
      client.subscribe(receive_topic);
    } else {
      delay(5000);
    }
  }
}

void loop() {
  client.loop();
}