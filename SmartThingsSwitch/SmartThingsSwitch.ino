#include "secrets.h"

#include <WiFiNINA.h>

#define ON_PIN 2
#define OFF_PIN 10

#define CONNECT_WAIT_SECONDS 10
uint64_t connect_timer = 0;
bool on_clicked = false;
bool off_clicked = false;

WiFiClient client;

const char PAYLOAD[] = "{\"entity_id\":[\"switch.bedroom_bedside_lamp_switch\",\"switch.bedroom_led_strip_switch\"]}";

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(ON_PIN, INPUT_PULLUP);
  pinMode(OFF_PIN, INPUT_PULLUP);
  // Serial.begin(9600); // Serial.println();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void toggleDevice(const char * action) {
  if (!client.connect(HOME_ASSISTANT_URL, HOME_ASSISTANT_PORT)) {
    return;
  }
  client.print("POST /api/services/switch/");
  client.print(action);
  client.println(" HTTP/1.1");
  client.println("Accept: application/json");
  client.println("Content-Type: application/json");
  client.print("Content-Length: ");
  client.println(sizeof(PAYLOAD) - 1);
  client.print("Host: ");
  client.print(HOME_ASSISTANT_URL);
  client.print(":");
  client.println(HOME_ASSISTANT_PORT);
  client.print("Authorization: Bearer ");
  client.println(HOME_ASSISTANT_TOKEN);
  client.println("Connection: close");
  client.println();
  client.print(PAYLOAD);
}

void loop() {
  // Connect, flash LED until connected or indefinitely
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - connect_timer >= 1000 * CONNECT_WAIT_SECONDS) {
      connect_timer = millis();
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
    digitalWrite(LED_BUILTIN, !(digitalRead(LED_BUILTIN)));
    delay(250);
  } else {
    digitalWrite(LED_BUILTIN, false);

    bool on_read = digitalRead(ON_PIN);
    if (!on_clicked && on_read == LOW) {
      on_clicked = true;
      digitalWrite(LED_BUILTIN, true);
      toggleDevice("turn_on");
    } else if (on_read == HIGH) {
      on_clicked = false;
    }

    bool off_read = digitalRead(OFF_PIN);
    if (!off_clicked && off_read == LOW) {
      off_clicked = true;
      digitalWrite(LED_BUILTIN, true);
      toggleDevice("turn_off");
    } else if (off_read == HIGH) {
      off_clicked = false;
    }

    /*while (client.available()) {
      char c = client.read();
      Serial.write(c);
    }*/

    delay(50);
  }
}
