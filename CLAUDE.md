# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 개요
ESP8266 기반 IoT 프로젝트. Arduino CLI로 개발하며, 기존 rpi_mqtt 프로젝트의 MQTT 브로커에 연결하여 센서 데이터를 발행한다.

## 하드웨어

### Adafruit Feather HUZZAH ESP8266
- **디스플레이**: Adafruit OLED FeatherWing (128x32, I2C, 주소 0x3C)
- **USB 칩**: CP2104
- **FQBN**: `esp8266:esp8266:huzzah`
- **내장 LED**: GPIO0 (active low)

#### OLED FeatherWing 버튼 핀
| 버튼 | GPIO |
|------|------|
| A | 0 |
| B | 16 |
| C | 2 |

### ESP8266 NodeMCU V3 (ESP-12F)
- **USB 칩**: CH340
- **FQBN**: `esp8266:esp8266:nodemcuv2`
- **내장 LED**: GPIO2 (active low)

## 개발 환경
- **도구**: Arduino CLI
- **보드 매니저 URL**: `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
- **라이브러리**:
  - Adafruit SSD1306
  - Adafruit GFX Library
  - Adafruit BusIO
  - PubSubClient (MQTT)

## 프로젝트 구조
```
esp8266/
├── .gitignore              # config.h 제외
├── CLAUDE.md
├── Blink/
│   └── Blink.ino           # LED 점멸 테스트 (Feather HUZZAH)
├── OLEDWiFi/
│   ├── OLEDWiFi.ino        # OLED + WiFi + MQTT 메인 코드 (Feather HUZZAH)
│   └── config.h            # WiFi/MQTT 설정 (git 추적 안됨)
└── NodeMCU_WiFi/
    ├── NodeMCU_WiFi.ino    # WiFi 접속 + 자동 재연결 (NodeMCU V3)
    └── config.h            # WiFi 설정 (git 추적 안됨)
```

## config.h 형식
```cpp
#ifndef CONFIG_H
#define CONFIG_H

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

const char* mqtt_broker = "192.168.1.158";
const int mqtt_port = 1883;
const char* mqtt_client_id = "esp8266_pot2";

#endif
```

## MQTT 연동
- **브로커**: 192.168.1.158:1883 (rpi_mqtt 프로젝트와 동일)
- **토픽 구조**: `home/plant/{pot_id}/{metric}`
- **사용 토픽**:
  - `home/plant/pot2/temperature`
  - `home/plant/pot2/humidity`
  - `home/plant/pot2/light`
- 기존 subscriber가 `home/plant/#`로 구독하므로 자동 수집됨

## 빌드/업로드
```bash
# Feather HUZZAH
arduino-cli compile --fqbn esp8266:esp8266:huzzah <프로젝트폴더>
arduino-cli upload --fqbn esp8266:esp8266:huzzah --port /dev/ttyUSB0 <프로젝트폴더>

# NodeMCU V3
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 <프로젝트폴더>
arduino-cli upload --fqbn esp8266:esp8266:nodemcuv2 --port /dev/ttyUSB0 <프로젝트폴더>

# 시리얼 모니터
arduino-cli monitor --port /dev/ttyUSB0 --config baudrate=115200
```

## 버튼 동작 (OLEDWiFi)
| 버튼 | 동작 |
|------|------|
| A | MQTT로 테스트 데이터 발행 |
| B | WiFi 신호세기 + MQTT 연결 상태 |
| C | IP + 브로커 정보 표시 |

## TODO
- [ ] 실제 센서 연결 (현재 테스트용 고정 값)
- [ ] 웹 대시보드에서 pot2 데이터 확인
