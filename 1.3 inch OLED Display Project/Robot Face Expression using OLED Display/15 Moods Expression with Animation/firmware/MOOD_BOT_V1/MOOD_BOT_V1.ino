#include <Arduino.h>
#include "config.h"
#include "mood_manager.h"
#include "button_input.h"
#include "animation_engine.h"
#include "robot_face.h"

// MOOD-BOT: modular firmware entry point.
// Keep this file small; hardware, mood, input, rendering and animation
// logic live in their dedicated .h/.cpp modules.

void setup() {
  Serial.begin(115200);

  beginButtonInput();
  beginRobotDisplay();
  randomSeed(micros());

  const unsigned long now = millis();
  resetAnimations(now);
  renderRobotFace(getCurrentMood(), getAnimationState());

  Serial.println("================================");
  Serial.println("MOOD-BOT V1.0 - MODULAR FIRMWARE");
  Serial.println("15 MOODS READY");
  Serial.println("Current Mood: HAPPY");
  Serial.println("================================");
}

void loop() {
  const unsigned long now = millis();
  bool needsRender = false;

  if (consumeButtonPress()) {
    advanceMood();
    resetAnimations(now);

    Serial.print("Current Mood: ");
    Serial.print(static_cast<uint8_t>(getCurrentMood()) + 1);
    Serial.print(" - ");
    Serial.println(getMoodName(getCurrentMood()));

    needsRender = true;
  }

  if (updateAnimations(getCurrentMood(), millis())) {
    needsRender = true;
  }

  // Render once per loop pass even if more than one state changed.
  if (needsRender) {
    renderRobotFace(getCurrentMood(), getAnimationState());
  }
}
