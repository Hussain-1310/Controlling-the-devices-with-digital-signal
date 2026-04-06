#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid ="Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);

#define sig 11

String mode = "";
String action = "";

void setup_wifi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
}

void reconnect() {
  while (!client.connected()) {
    Serial.println("Connecting MQTT...");
    if (client.connect("ESP32_HUB")) {
      Serial.println("Connected!");
    } else {
      delay(1000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(sig, INPUT_PULLUP);

  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  // 🔹 OPTION 1: SERIAL INPUT
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    int spaceIndex = input.indexOf(' ');

    if (spaceIndex != -1) {
      mode = input.substring(0, spaceIndex);
      action = input.substring(spaceIndex + 1);

      String message = mode + ":" + action;
      client.publish("esp32/control", message.c_str());

      Serial.println("Sent: " + message);
    }
  }

  // 🔹 OPTION 2: BUTTON SENSOR
  int x = digitalRead(sig);

  if (x == LOW) {
    // Example: send forward command
    client.publish("esp32/control","x");
    //Serial.println("Button Press → robot:forward");

    delay(1000); // avoid multiple triggers
  }

  delay(10);
}