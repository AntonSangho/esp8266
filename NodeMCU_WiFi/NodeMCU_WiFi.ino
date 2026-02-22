#include <ESP8266WiFi.h>
#include "config.h"

#define LED_BUILTIN_PIN 2  // NodeMCU V3 내장 LED (GPIO2, active low)

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN_PIN, OUTPUT);
  digitalWrite(LED_BUILTIN_PIN, HIGH);  // LED OFF

  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_BUILTIN_PIN, LOW);   // LED ON (연결 중 깜빡임)
    delay(250);
    digitalWrite(LED_BUILTIN_PIN, HIGH);  // LED OFF
    delay(250);
    Serial.print(".");
  }

  digitalWrite(LED_BUILTIN_PIN, LOW);  // LED ON (연결 완료)

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("RSSI: ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected, reconnecting...");
    digitalWrite(LED_BUILTIN_PIN, HIGH);  // LED OFF
    WiFi.reconnect();

    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }

    Serial.println("\nReconnected!");
    digitalWrite(LED_BUILTIN_PIN, LOW);  // LED ON
  }

  delay(5000);
}
