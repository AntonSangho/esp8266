#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

// OLED 설정
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ESP8266 FeatherWing 버튼 핀
#define BUTTON_A 0
#define BUTTON_B 16
#define BUTTON_C 2

// MQTT
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

// 토픽 (rpi_mqtt 프로젝트와 동일한 구조)
const char* topic_temp = "home/plant/pot2/temperature";
const char* topic_humi = "home/plant/pot2/humidity";
const char* topic_light = "home/plant/pot2/light";

void displayMessage(const char* line1, const char* line2 = "", const char* line3 = "") {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(line1);
  if (strlen(line2) > 0) display.println(line2);
  if (strlen(line3) > 0) display.println(line3);
  display.display();
}

void connectWiFi() {
  WiFi.begin(ssid, password);
  displayMessage("WiFi...", ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected: " + WiFi.localIP().toString());
}

void connectMQTT() {
  mqtt.setServer(mqtt_broker, mqtt_port);

  displayMessage("MQTT...", mqtt_broker);

  while (!mqtt.connected()) {
    Serial.print("MQTT connecting...");
    if (mqtt.connect(mqtt_client_id)) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, rc=");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_A, INPUT_PULLUP);
  pinMode(BUTTON_B, INPUT_PULLUP);
  pinMode(BUTTON_C, INPUT_PULLUP);

  // OLED 초기화
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 failed");
    while (1);
  }

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // WiFi 연결
  connectWiFi();

  // MQTT 연결
  connectMQTT();

  // 상태 표시
  String ip = "IP: " + WiFi.localIP().toString();
  displayMessage("MQTT Connected!", ip.c_str(), mqtt_broker);
}

void loop() {
  // MQTT 연결 유지
  if (!mqtt.connected()) {
    connectMQTT();
  }
  mqtt.loop();

  // 버튼 A: 테스트 데이터 발행
  if (!digitalRead(BUTTON_A)) {
    float temp = 23.5;   // TODO: 실제 센서로 교체
    float humi = 60.2;
    float light = 850.0;

    mqtt.publish(topic_temp, String(temp).c_str());
    mqtt.publish(topic_humi, String(humi).c_str());
    mqtt.publish(topic_light, String(light).c_str());

    displayMessage("Published!", "T:23.5 H:60.2", "L:850.0");
    Serial.println("Data published");
    delay(500);
  }

  // 버튼 B: 연결 상태 확인
  if (!digitalRead(BUTTON_B)) {
    String rssi = "RSSI: " + String(WiFi.RSSI()) + "dBm";
    String mqttStatus = mqtt.connected() ? "MQTT: OK" : "MQTT: FAIL";
    displayMessage(mqttStatus.c_str(), rssi.c_str(), WiFi.localIP().toString().c_str());
    delay(500);
  }

  // 버튼 C: IP/브로커 정보
  if (!digitalRead(BUTTON_C)) {
    String ip = "IP: " + WiFi.localIP().toString();
    String broker = "Broker: " + String(mqtt_broker);
    displayMessage("Network Info", ip.c_str(), broker.c_str());
    delay(500);
  }

  delay(10);
  yield();
}
