#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);

// Output Pins
#define light 47
#define fan 20
#define forward 37
#define backward 45
#define left 4
#define right 5

String mode = "";
String action = "";

// 🔹 Receive data
void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";

  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.println("Received: " + message);

  int separator = message.indexOf(':');

  if (separator != -1) {
    mode = message.substring(0, separator);
    action = message.substring(separator + 1);
  }
}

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
    if (client.connect("ESP32_DEVICE")) {
      Serial.println("Connected!");
      client.subscribe("esp32/control");
    } else {
      delay(1000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(light, OUTPUT);
  pinMode(fan, OUTPUT);
  pinMode(forward, OUTPUT);
  pinMode(backward, OUTPUT);
  pinMode(left, OUTPUT);
  pinMode(right, OUTPUT);

  setup_wifi();

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  // 🔹 IOT CONTROL
  if (mode == "iot") {
    if (action == "lo") digitalWrite(light, HIGH);
    else if (action == "loff") digitalWrite(light, LOW);
    else if (action == "fanon") digitalWrite(fan, HIGH);
    else if (action == "fanoff") digitalWrite(fan, LOW);
  }

  // 🔹 ROBOT CONTROL
  else if (mode == "robot") {

    if (action == "forward") {
      digitalWrite(forward, HIGH);
      digitalWrite(backward, LOW);
      digitalWrite(left,LOW);
      digitalWrite(right, LOW);
    }
    else if (action == "backward") {
      digitalWrite(backward, HIGH);
      digitalWrite(forward, LOW);
      digitalWrite(left, LOW);
      digitalWrite(right, LOW);
    }
    else if (action == "left") {
      digitalWrite(left, HIGH);
      digitalWrite(right, LOW);
      digitalWrite(forward,LOW);
      digitalWrite(backward, LOW);
    }
    else if (action == "right") {
      digitalWrite(right, HIGH);
      digitalWrite(left, LOW);
      digitalWrite(forward, LOW);
      digitalWrite(backward, LOW);
    }
    else if (action == "stop") {
      digitalWrite(forward, LOW);
      digitalWrite(backward, LOW);
      digitalWrite(left, LOW);
      digitalWrite(right, LOW);
    }
  }

  delay(50);
}