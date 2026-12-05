#include <Arduino.h>
#include "config.h"
#include "button_input.h"

namespace {
bool lastReading = HIGH;
bool stableState = HIGH;
unsigned long lastChangeTime = 0;
}

void beginButtonInput() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  lastReading = digitalRead(BUTTON_PIN);
  stableState = lastReading;
  lastChangeTime = millis();
}

bool consumeButtonPress() {
  const bool reading = digitalRead(BUTTON_PIN);
  const unsigned long now = millis();

  if (reading != lastReading) {
    lastChangeTime = now;
  }

  bool pressed = false;
  if (now - lastChangeTime >= BUTTON_DEBOUNCE_MS) {
    if (reading != stableState) {
      stableState = reading;
      pressed = (stableState == LOW);
    }
  }

  lastReading = reading;
  return pressed;
}
