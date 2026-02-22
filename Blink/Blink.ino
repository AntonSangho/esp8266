#define LED_PIN 0  // Feather HUZZAH 내장 LED (GPIO0, active low)

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Feather HUZZAH Blink Start");
}

void loop() {
  digitalWrite(LED_PIN, LOW);   // LED ON
  delay(1000);
  digitalWrite(LED_PIN, HIGH);  // LED OFF
  delay(1000);
}
