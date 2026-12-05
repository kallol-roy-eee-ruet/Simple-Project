#include "mood_manager.h"

namespace {
Mood activeMood = HAPPY;

const char* const MOOD_NAMES[MOOD_COUNT] = {
  "HAPPY", "CHEERFUL", "EXCITED", "RADIANT", "REFRESHED",
  "ENJOYING", "CARING", "SMIRK", "LOVE", "PLAYFUL",
  "CONFIDENT", "CURIOUS", "PEACEFUL", "SAD", "ANGRY"
};
}

Mood getCurrentMood() {
  return activeMood;
}

const char* getMoodName(Mood mood) {
  const uint8_t index = static_cast<uint8_t>(mood);
  if (index >= MOOD_COUNT) return "UNKNOWN";
  return MOOD_NAMES[index];
}

void advanceMood() {
  activeMood = static_cast<Mood>(
    (static_cast<uint8_t>(activeMood) + 1U) % MOOD_COUNT
  );
}
