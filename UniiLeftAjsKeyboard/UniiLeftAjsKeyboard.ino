// Unii Left AJS - XIAO nRF52840 Plus, Seeed mbed 2.9.3.
// USB only. Disconnect the coin cell. D2 supplies J2; never bridge it to 3V3.
#include <Arduino.h>
#include <mbed.h>
#include "PluggableUSBHID.h"
#include "USBKeyboard.h"

arduino::USBKeyboard keyboard;
static mbed::DigitalIn pushInput(P1_15, PullUp);
constexpr int CENTER_X = 2075, CENTER_Y = 2065;
constexpr int PRESS = 600, RELEASE = 350;
constexpr uint32_t FIRST_MS = 400, REPEAT_MS = 85;

uint8_t direction(int dx, int dy, uint8_t last) {
  const int ax = abs(dx), ay = abs(dy);
  if (max(ax, ay) < RELEASE) return 0;
  if (last == arduino::LEFT_ARROW && dx <= -RELEASE && ay < ax + 120) return last;
  if (last == arduino::RIGHT_ARROW && dx >= RELEASE && ay < ax + 120) return last;
  if (last == arduino::UP_ARROW && dy >= RELEASE && ax < ay + 120) return last;
  if (last == arduino::DOWN_ARROW && dy <= -RELEASE && ax < ay + 120) return last;
  if (max(ax, ay) < PRESS) return 0;
  if (ax >= ay) return dx < 0 ? arduino::LEFT_ARROW : arduino::RIGHT_ARROW;
  return dy > 0 ? arduino::UP_ARROW : arduino::DOWN_ARROW;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(D2, OUTPUT);
  digitalWrite(D2, HIGH);
  delay(300);
}

void loop() {
  static bool armed = false, candidate = false, pressed = false;
  static uint32_t stableSince = 0, buttonSince = 0, dirSince = 0, sent = 0, logTime = 0;
  static uint8_t pending = 0, active = 0;
  static bool repeated = false;
  const uint32_t now = millis();
  const int x = analogRead(A0), y = analogRead(A1);
  const int dx = x - CENTER_X, dy = y - CENTER_Y;
  const bool down = pushInput.read() == 0;
  if (!armed) {
    if (down || abs(dx) >= RELEASE || abs(dy) >= RELEASE) stableSince = now;
    else if (now - stableSince >= 1000) armed = true;
  } else {
    if (down != candidate) { candidate = down; buttonSince = now; }
    if (candidate != pressed && now - buttonSince >= 20) {
      pressed = candidate;
      if (pressed) keyboard.key_code('a');
    }
    // Suppress movement during a click. Never send a diagonal pair.
    const uint8_t dir = (down || pressed) ? 0 : direction(dx, dy, active);
    if (dir != pending) { pending = dir; dirSince = now; }
    if (pending != active && now - dirSince >= 15) {
      active = pending;
      repeated = false;
      if (active) { keyboard.key_code(active); sent = now; }
    } else if (active && active == pending &&
               now - sent >= (repeated ? REPEAT_MS : FIRST_MS)) {
      keyboard.key_code(active);
      sent = now;
      repeated = true;
    }
  }
  if (Serial && now - logTime >= 100) {
    logTime = now;
    Serial.print("X="); Serial.print(x);
    Serial.print(" Y="); Serial.print(y);
    Serial.print(" SW="); Serial.print(down ? 0 : 1);
    Serial.println(armed ? " READY" : " WAIT_NEUTRAL");
  }
  delay(5);
}
