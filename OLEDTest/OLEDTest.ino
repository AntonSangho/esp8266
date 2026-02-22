#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED 설정
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1  // FeatherWing은 리셋 핀 없음

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ESP8266 FeatherWing 버튼 핀
#define BUTTON_A 0
#define BUTTON_B 16
#define BUTTON_C 2

void setup() {
  Serial.begin(115200);

  // 버튼 설정
  pinMode(BUTTON_A, INPUT_PULLUP);
  pinMode(BUTTON_B, INPUT_PULLUP);
  pinMode(BUTTON_C, INPUT_PULLUP);

  // OLED 초기화
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    while (1);
  }

  // 시작 메시지 표시
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("OLED FeatherWing");
  display.println("Ready!");
  display.display();
}

void loop() {
  // 버튼 A 눌림
  if (!digitalRead(BUTTON_A)) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Button A pressed");
    display.display();
  }

  // 버튼 B 눌림
  if (!digitalRead(BUTTON_B)) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Button B pressed");
    display.display();
  }

  // 버튼 C 눌림
  if (!digitalRead(BUTTON_C)) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Button C pressed");
    display.display();
  }

  delay(10);
}
