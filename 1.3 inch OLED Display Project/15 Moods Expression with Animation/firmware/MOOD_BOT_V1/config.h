#pragma once

#include <Arduino.h>
#include <U8g2lib.h>

// Hardware configuration for the tested breadboard prototype.
constexpr uint8_t BUTTON_PIN = 23;
constexpr uint8_t OLED_SDA_PIN = 21;
constexpr uint8_t OLED_SCL_PIN = 22;
constexpr uint8_t OLED_I2C_ADDRESS = 0x3C;

constexpr unsigned long BUTTON_DEBOUNCE_MS = 40;
constexpr unsigned long BLINK_FRAME_MS = 65;
constexpr unsigned long BLINK_MIN_INTERVAL_MS = 2500;
constexpr unsigned long BLINK_MAX_INTERVAL_MS = 5000;

// Mood order is also the single-button navigation order.
enum Mood : uint8_t {
  HAPPY = 0,
  CHEERFUL,
  EXCITED,
  RADIANT,
  REFRESHED,
  ENJOYING,
  CARING,
  SMIRK,
  LOVE,
  PLAYFUL,
  CONFIDENT,
  CURIOUS,
  PEACEFUL,
  SAD,
  ANGRY,
  MOOD_COUNT
};

struct AnimationState {
  // General blink
  bool isBlinking;
  uint8_t blinkFrame;
  unsigned long lastFrameTime;
  unsigned long nextBlinkTime;

  // LOVE
  uint8_t heartScale;
  uint8_t lovePulseFrame;
  unsigned long lastLoveAnimationTime;

  // RADIANT
  uint8_t sparkleFrame;
  unsigned long lastSparkleTime;

  // EXCITED
  uint8_t excitedBounceFrame;
  int8_t excitedYOffset;
  unsigned long lastExcitedBounceTime;

  // SAD
  uint8_t sadTearFrame;
  unsigned long lastSadAnimationTime;

  // Other mood effects
  uint8_t cheerfulBubbleFrame;
  unsigned long lastCheerfulTime;

  uint8_t refreshedWaveFrame;
  unsigned long lastRefreshedTime;

  uint8_t enjoyingNoteFrame;
  unsigned long lastEnjoyingTime;

  uint8_t caringHeartFrame;
  unsigned long lastCaringTime;

  uint8_t smirkGlintFrame;
  unsigned long lastSmirkTime;

  bool playfulWinkActive;
  unsigned long playfulWinkStart;
  unsigned long nextPlayfulWinkTime;

  uint8_t confidentGlintFrame;
  unsigned long lastConfidentTime;

  bool curiousLookingRight;
  unsigned long lastCuriousTime;

  uint8_t peacefulZFrame;
  unsigned long lastPeacefulTime;

  uint8_t angryShakeFrame;
  unsigned long lastAngryTime;
};
