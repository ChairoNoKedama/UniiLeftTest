// Unii left PCB J2 - Seeed XIAO nRF52840 Plus (Seeed nRF52 Boards)
// USB serial only. Disconnect the coin cell. Do not bridge D2 to 3V3.
#include <Arduino.h>
#if defined(ARDUINO_ARCH_NRF52) && !defined(ARDUINO_ARCH_MBED)
#include <Adafruit_TinyUSB.h>
#endif

constexpr uint8_t kAxisX = A0;  // J2.5 P0.02
constexpr uint8_t kAxisY = A1;  // J2.2 P0.03
#if defined(ARDUINO_ARCH_MBED)
#include <mbed.h>
static mbed::DigitalIn pushInput(P1_15, PullUp);
#else
constexpr uint8_t kPush = D10;
#endif
constexpr uint8_t kSupply = D2; // J2.1 P0.28, J2.4 = GND

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
#if !defined(ARDUINO_ARCH_MBED)
  pinMode(kPush, INPUT_PULLUP);
#endif
  pinMode(kSupply, OUTPUT);
  digitalWrite(kSupply, HIGH);
  delay(100);
}

void loop() {
  static uint32_t lastPrint = 0;
  static int lastSwitch = -1;
  if (!Serial) {
    lastSwitch = -1;
    delay(20);
    return;
  }

#if defined(ARDUINO_ARCH_MBED)
  const int sw = pushInput.read();
#else
  const int sw = digitalRead(kPush);
#endif
  const uint32_t now = millis();
  if (now - lastPrint >= 100 || sw != lastSwitch) {
    lastPrint = now;
    lastSwitch = sw;
    const int x = analogRead(kAxisX);
    const int y = analogRead(kAxisY);
    Serial.print("V2 X=");
    Serial.print(x);
    Serial.print("\tY=");
    Serial.print(y);
    Serial.print("\tSW=");
    Serial.print(sw);
    Serial.println(sw == LOW ? " (PRESSED)" : " (RELEASED)");
  }
  delay(5);
}

