#include <Arduino.h>
#include "config.h"
#include "animation_engine.h"

namespace {
AnimationState state{};

const int8_t EXCITED_BOUNCE_OFFSETS[] = {
  0, -1, -3, -4, -3, -1, 0, 1, 2, 1
};
constexpr uint8_t EXCITED_BOUNCE_COUNT =
  sizeof(EXCITED_BOUNCE_OFFSETS) / sizeof(EXCITED_BOUNCE_OFFSETS[0]);
constexpr unsigned long LOVE_PULSE_MS = 300;
constexpr unsigned long SPARKLE_MS = 220;
constexpr unsigned long EXCITED_BOUNCE_MS = 90;
constexpr unsigned long SAD_TEAR_MS = 110;
constexpr uint8_t SAD_TEAR_FRAMES = 9;

bool moodCanBlink(Mood mood) {
  return !(mood == EXCITED || mood == ENJOYING ||
           mood == PLAYFUL || mood == PEACEFUL || mood == LOVE);
}

bool updateBlink(Mood mood, unsigned long now) {
  if (!moodCanBlink(mood)) return false;

  if (!state.isBlinking && static_cast<int32_t>(now - state.nextBlinkTime) >= 0) {
    state.isBlinking = true;
    state.blinkFrame = 1;
    state.lastFrameTime = now;
    return true;
  }

  if (state.isBlinking && now - state.lastFrameTime >= BLINK_FRAME_MS) {
    state.lastFrameTime = now;
    ++state.blinkFrame;

    if (state.blinkFrame > 4) {
      state.isBlinking = false;
      state.blinkFrame = 0;
      state.nextBlinkTime = now + random(BLINK_MIN_INTERVAL_MS, BLINK_MAX_INTERVAL_MS + 1);
    }
    return true;
  }

  return false;
}
}

void resetAnimations(unsigned long now) {
  state = AnimationState{};
  state.heartScale = 1;
  state.curiousLookingRight = true;
  state.lastLoveAnimationTime = now;
  state.lastSparkleTime = now;
  state.lastExcitedBounceTime = now;
  state.lastSadAnimationTime = now;
  state.lastCheerfulTime = now;
  state.lastRefreshedTime = now;
  state.lastEnjoyingTime = now;
  state.lastCaringTime = now;
  state.lastSmirkTime = now;
  state.lastConfidentTime = now;
  state.lastCuriousTime = now;
  state.lastPeacefulTime = now;
  state.lastAngryTime = now;
  state.playfulWinkStart = now;
  state.nextPlayfulWinkTime = now + random(1200, 2400);
  state.nextBlinkTime = now + random(BLINK_MIN_INTERVAL_MS, BLINK_MAX_INTERVAL_MS + 1);
}

const AnimationState& getAnimationState() {
  return state;
}

bool updateAnimations(Mood mood, unsigned long now) {
  bool dirty = updateBlink(mood, now);

  switch (mood) {
    case CHEERFUL:
      if (now - state.lastCheerfulTime >= 320) {
        state.lastCheerfulTime = now;
        state.cheerfulBubbleFrame = (state.cheerfulBubbleFrame + 1) % 5;
        dirty = true;
      }
      break;

    case EXCITED:
      if (now - state.lastExcitedBounceTime >= EXCITED_BOUNCE_MS) {
        state.lastExcitedBounceTime = now;
        state.excitedBounceFrame = (state.excitedBounceFrame + 1) % EXCITED_BOUNCE_COUNT;
        state.excitedYOffset = EXCITED_BOUNCE_OFFSETS[state.excitedBounceFrame];
        dirty = true;
      }
      break;

    case RADIANT:
      if (now - state.lastSparkleTime >= SPARKLE_MS) {
        state.lastSparkleTime = now;
        state.sparkleFrame = (state.sparkleFrame + 1) % 4;
        dirty = true;
      }
      break;

    case REFRESHED:
      if (now - state.lastRefreshedTime >= 260) {
        state.lastRefreshedTime = now;
        state.refreshedWaveFrame = (state.refreshedWaveFrame + 1) % 5;
        dirty = true;
      }
      break;

    case ENJOYING:
      if (now - state.lastEnjoyingTime >= 280) {
        state.lastEnjoyingTime = now;
        state.enjoyingNoteFrame = (state.enjoyingNoteFrame + 1) % 5;
        dirty = true;
      }
      break;

    case CARING:
      if (now - state.lastCaringTime >= 300) {
        state.lastCaringTime = now;
        state.caringHeartFrame = (state.caringHeartFrame + 1) % 6;
        dirty = true;
      }
      break;

    case SMIRK:
      if (now - state.lastSmirkTime >= 260) {
        state.lastSmirkTime = now;
        state.smirkGlintFrame = (state.smirkGlintFrame + 1) % 4;
        dirty = true;
      }
      break;

    case LOVE:
      if (now - state.lastLoveAnimationTime >= LOVE_PULSE_MS) {
        state.lastLoveAnimationTime = now;
        state.lovePulseFrame = (state.lovePulseFrame + 1) % 4;
        state.heartScale = (state.lovePulseFrame == 0 || state.lovePulseFrame == 3) ? 1 : 2;
        dirty = true;
      }
      break;

    case PLAYFUL:
      if (!state.playfulWinkActive && static_cast<int32_t>(now - state.nextPlayfulWinkTime) >= 0) {
        state.playfulWinkActive = true;
        state.playfulWinkStart = now;
        dirty = true;
      }
      if (state.playfulWinkActive && now - state.playfulWinkStart >= 170) {
        state.playfulWinkActive = false;
        state.nextPlayfulWinkTime = now + random(1300, 2600);
        dirty = true;
      }
      break;

    case CONFIDENT:
      if (now - state.lastConfidentTime >= 500) {
        state.lastConfidentTime = now;
        state.confidentGlintFrame = (state.confidentGlintFrame + 1) % 3;
        dirty = true;
      }
      break;

    case CURIOUS:
      if (now - state.lastCuriousTime >= 650) {
        state.lastCuriousTime = now;
        state.curiousLookingRight = !state.curiousLookingRight;
        dirty = true;
      }
      break;

    case PEACEFUL:
      if (now - state.lastPeacefulTime >= 500) {
        state.lastPeacefulTime = now;
        state.peacefulZFrame = (state.peacefulZFrame + 1) % 5;
        dirty = true;
      }
      break;

    case SAD:
      if (now - state.lastSadAnimationTime >= SAD_TEAR_MS) {
        state.lastSadAnimationTime = now;
        state.sadTearFrame = (state.sadTearFrame + 1) % SAD_TEAR_FRAMES;
        dirty = true;
      }
      break;

    case ANGRY:
      if (now - state.lastAngryTime >= 100) {
        state.lastAngryTime = now;
        state.angryShakeFrame = (state.angryShakeFrame + 1) % 4;
        dirty = true;
      }
      break;

    case HAPPY:
    case MOOD_COUNT:
    default:
      break;
  }

  return dirty;
}
