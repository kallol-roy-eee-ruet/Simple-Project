#include <Wire.h>
#include <U8g2lib.h>

// =====================================================
// MOOD-BOT V1.0 - FINAL 15 MOODS FIRMWARE
// ESP32 DevKit V1 + 1.3 inch SH1106 OLED (128x64)
// Button: GPIO 23 to GND
// OLED: SDA 21, SCL 22, VCC 3.3V, GND
//
// Design rules:
// - No head border, antenna, ears, or cheeks.
// - Existing eye and mouth expressions are retained.
// - RADIANT: sparkle effects only; face expression stays still.
// - LOVE: heart-eye pulse.
// - EXCITED: complete face bounces without changing expression.
// - SAD: falling tears; face expression stays still.
// - Other moods use separate decorative / eye-only effects.
// - All animations are non-blocking (millis based).
// =====================================================

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

#define BUTTON_PIN 23

// =====================================================
// 15 MOOD STATE MACHINE
// =====================================================

enum Mood {
  HAPPY,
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

Mood currentMood = HAPPY;

const char* moodNames[MOOD_COUNT] = {
  "HAPPY", "CHEERFUL", "EXCITED", "RADIANT", "REFRESHED",
  "ENJOYING", "CARING", "SMIRK", "LOVE", "PLAYFUL",
  "CONFIDENT", "CURIOUS", "PEACEFUL", "SAD", "ANGRY"
};

// =====================================================
// BUTTON DEBOUNCING
// =====================================================

bool lastButtonReading = HIGH;
bool buttonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 40;

// =====================================================
// GENERAL BLINK ANIMATION
// =====================================================

bool isBlinking = false;
uint8_t blinkFrame = 0;
unsigned long lastFrameTime = 0;
unsigned long nextBlinkTime = 0;
const unsigned long frameDuration = 65;

// =====================================================
// LOVE HEART PULSE
// =====================================================

uint8_t heartScale = 1;
uint8_t lovePulseFrame = 0;
unsigned long lastLoveAnimationTime = 0;
const unsigned long lovePulseInterval = 300;

// =====================================================
// RADIANT SPARKLES
// =====================================================

uint8_t sparkleFrame = 0;
unsigned long lastSparkleTime = 0;
const unsigned long sparkleInterval = 220;

// =====================================================
// EXCITED BOUNCE (whole face moves; expression unchanged)
// =====================================================

const int8_t excitedBounceOffsets[] = {
  0, -1, -3, -4, -3, -1, 0, 1, 2, 1
};
const uint8_t excitedBounceFrameCount =
  sizeof(excitedBounceOffsets) / sizeof(excitedBounceOffsets[0]);
uint8_t excitedBounceFrame = 0;
int8_t excitedYOffset = 0;
unsigned long lastExcitedBounceTime = 0;
const unsigned long excitedBounceInterval = 90;

// =====================================================
// SAD FALLING TEARS
// =====================================================

uint8_t sadTearFrame = 0;
unsigned long lastSadAnimationTime = 0;
const unsigned long sadTearInterval = 110;
const uint8_t sadTearFrameCount = 9;

// =====================================================
// OTHER MOOD EFFECT STATE
// =====================================================

uint8_t cheerfulBubbleFrame = 0;
unsigned long lastCheerfulTime = 0;

uint8_t refreshedWaveFrame = 0;
unsigned long lastRefreshedTime = 0;

uint8_t enjoyingNoteFrame = 0;
unsigned long lastEnjoyingTime = 0;

uint8_t caringHeartFrame = 0;
unsigned long lastCaringTime = 0;

uint8_t smirkGlintFrame = 0;
unsigned long lastSmirkTime = 0;

bool playfulWinkActive = false;
unsigned long playfulWinkStart = 0;
unsigned long nextPlayfulWinkTime = 0;
const unsigned long playfulWinkDuration = 170;

uint8_t confidentGlintFrame = 0;
unsigned long lastConfidentTime = 0;

bool curiousLookingRight = true;
unsigned long lastCuriousTime = 0;

uint8_t peacefulZFrame = 0;
unsigned long lastPeacefulTime = 0;

uint8_t angryShakeFrame = 0;
unsigned long lastAngryTime = 0;

// =====================================================
// HELPER: DRAW EYE WITH PUPIL
// =====================================================

void drawPupilEye(
  int x, int y,
  int w, int h,
  int radius,
  int pupilX, int pupilY,
  int pupilRadius
) {
  u8g2.setDrawColor(1);
  u8g2.drawRBox(x, y, w, h, radius);

  u8g2.setDrawColor(0);
  u8g2.drawDisc(pupilX, pupilY, pupilRadius);

  u8g2.setDrawColor(1);
  u8g2.drawPixel(pupilX - 1, pupilY - 2);
}

// =====================================================
// HELPER: DRAW PIXEL HEART
// Used by LOVE eyes and CARING floating hearts.
// =====================================================

void drawHeart(int x, int y, uint8_t scale) {
  const uint8_t offsets[9] = {0, 2, 1, 0, 1, 3, 5, 7, 8};
  const uint8_t widths[9]  = {0, 14, 16, 18, 16, 12, 8, 4, 2};

  for (int row = 0; row < 9; row++) {
    for (int dy = 0; dy < scale; dy++) {
      int yy = y + row * scale + dy;

      if (row == 0) {
        u8g2.drawHLine(x + 4 * scale, yy, 4 * scale);
        u8g2.drawHLine(x + 10 * scale, yy, 4 * scale);
      } else {
        u8g2.drawHLine(
          x + offsets[row] * scale,
          yy,
          widths[row] * scale
        );
      }
    }
  }
}

// =====================================================
// HELPER: DRAW SPARKLE
// =====================================================

void drawSparkle(int x, int y, uint8_t size) {
  u8g2.drawVLine(x, y - size, (2 * size) + 1);
  u8g2.drawHLine(x - size, y, (2 * size) + 1);
  u8g2.drawPixel(x - 1, y - 1);
  u8g2.drawPixel(x + 1, y - 1);
  u8g2.drawPixel(x - 1, y + 1);
  u8g2.drawPixel(x + 1, y + 1);
}

// =====================================================
// HELPER: DRAW TEARDROP
// =====================================================

void drawTearDrop(int x, int y) {
  u8g2.drawPixel(x, y - 3);
  u8g2.drawLine(x - 1, y - 2, x + 1, y - 2);
  u8g2.drawDisc(x, y, 2);
}

// =====================================================
// RADIANT: SPARKLES ONLY
// Eye and mouth expressions do not change.
// =====================================================

void drawRadiantSparkles() {
  switch (sparkleFrame) {
    case 0:
      drawSparkle(13, 18, 3);
      drawSparkle(115, 18, 3);
      break;

    case 1:
      drawSparkle(13, 18, 2);
      drawSparkle(115, 18, 2);
      drawSparkle(64, 7, 3);
      break;

    case 2:
      drawSparkle(13, 44, 3);
      drawSparkle(115, 44, 3);
      break;

    case 3:
      drawSparkle(13, 18, 4);
      drawSparkle(115, 18, 4);
      drawSparkle(64, 7, 2);
      break;
  }
}

// =====================================================
// EXCITED: SAME EXPRESSION, COMPLETE FACE BOUNCES
// =====================================================

void drawExcitedFace(int8_t yOffset) {
  drawPupilEye(28, 17 + yOffset, 24, 22, 9,
               40, 28 + yOffset, 4);
  drawPupilEye(76, 17 + yOffset, 24, 22, 9,
               88, 28 + yOffset, 4);

  u8g2.drawCircle(64, 49 + yOffset, 6);
}

// =====================================================
// CHEERFUL: FLOATING BUBBLES
// =====================================================

void drawCheerfulBubbles() {
  int yLeft = 40 - (cheerfulBubbleFrame * 3);
  int yRight = 23 + (cheerfulBubbleFrame * 2);

  u8g2.drawCircle(13, yLeft, 2);
  u8g2.drawCircle(115, yRight, 2);

  if (cheerfulBubbleFrame % 2 == 0) {
    u8g2.drawPixel(18, yLeft - 7);
    u8g2.drawPixel(109, yRight + 7);
  }
}

// =====================================================
// REFRESHED: UPWARD REFRESH ARROWS
// =====================================================

void drawUpArrow(int x, int y) {
  u8g2.drawVLine(x, y + 2, 7);
  u8g2.drawLine(x, y + 2, x - 3, y + 5);
  u8g2.drawLine(x, y + 2, x + 3, y + 5);
}

void drawRefreshedEffect() {
  int y = 33 - (refreshedWaveFrame * 3);
  drawUpArrow(13, y);
  drawUpArrow(115, y + 5);

  if (refreshedWaveFrame % 2 == 0) {
    u8g2.drawHLine(7, 49, 5);
    u8g2.drawHLine(116, 14, 5);
  }
}

// =====================================================
// ENJOYING: FLOATING MUSIC NOTES
// =====================================================

void drawMusicNote(int x, int y) {
  u8g2.drawDisc(x, y, 2);
  u8g2.drawVLine(x + 2, y - 10, 10);
  u8g2.drawLine(x + 2, y - 10, x + 7, y - 8);
}

void drawEnjoyingNotes() {
  int y1 = 39 - (enjoyingNoteFrame * 3);
  int y2 = 21 + (enjoyingNoteFrame * 2);

  drawMusicNote(13, y1);
  drawMusicNote(107, y2);
}

// =====================================================
// CARING: FLOATING HEARTS
// =====================================================

void drawCaringHearts() {
  int yLeft = 42 - (caringHeartFrame * 3);
  int yRight = 34 - (caringHeartFrame * 3);

  drawHeart(7, yLeft, 1);
  drawHeart(104, yRight, 1);
}

// =====================================================
// SMIRK: OCCASIONAL EYE-CORNER GLINT
// =====================================================

void drawSmirkGlint() {
  if (smirkGlintFrame == 1) {
    drawSparkle(105, 17, 2);
  } else if (smirkGlintFrame == 3) {
    u8g2.drawPixel(107, 18);
    u8g2.drawPixel(109, 18);
  }
}

// =====================================================
// CONFIDENT: SUBTLE GLINT
// =====================================================

void drawConfidentGlint() {
  if (confidentGlintFrame == 1) {
    drawSparkle(109, 19, 2);
  }
}

// =====================================================
// PEACEFUL: FLOATING Z MARKS
// =====================================================

void drawZMark(int x, int y) {
  u8g2.drawHLine(x, y, 5);
  u8g2.drawLine(x + 4, y, x, y + 5);
  u8g2.drawHLine(x, y + 5, 5);
}

void drawPeacefulZ() {
  int y = 24 - (peacefulZFrame * 2);
  drawZMark(105, y);

  if (peacefulZFrame >= 2) {
    drawZMark(115, y + 13);
  }
}

// =====================================================
// SAD: FALLING TEARS
// Eye and mouth expressions stay unchanged.
// =====================================================

void drawSadTears() {
  uint8_t rightFrame = (sadTearFrame + 4) % sadTearFrameCount;

  int leftTearY = 38 + (sadTearFrame * 2);
  int rightTearY = 38 + (rightFrame * 2);

  drawTearDrop(26, leftTearY);
  drawTearDrop(102, rightTearY);
}

// =====================================================
// ANGRY: ALTERNATING VIBRATION MARKS
// Face expression remains unchanged.
// =====================================================

void drawAngryVibration() {
  if (angryShakeFrame == 0 || angryShakeFrame == 2) {
    u8g2.drawLine(11, 23, 15, 19);
    u8g2.drawLine(11, 31, 15, 27);
  }

  if (angryShakeFrame == 1 || angryShakeFrame == 3) {
    u8g2.drawLine(113, 19, 117, 23);
    u8g2.drawLine(113, 27, 117, 31);
  }
}

// =====================================================
// DRAW MOOD EYES (original base expressions retained)
// =====================================================

void drawMoodEyes() {
  u8g2.setDrawColor(1);

  switch (currentMood) {
    case HAPPY:
      drawPupilEye(30,20,20,17,6,40,28,4);
      drawPupilEye(78,20,20,17,6,88,28,4);
      break;

    case CHEERFUL:
      drawPupilEye(30,23,20,13,6,40,29,3);
      drawPupilEye(78,23,20,13,6,88,29,3);
      break;

    case EXCITED:
      drawPupilEye(28,17,24,22,9,40,28,4);
      drawPupilEye(76,17,24,22,9,88,28,4);
      break;

    case RADIANT:
      drawPupilEye(30,18,20,20,8,40,27,3);
      drawPupilEye(78,18,20,20,8,88,27,3);
      break;

    case REFRESHED:
      drawPupilEye(31,21,18,15,7,40,28,3);
      drawPupilEye(79,21,18,15,7,88,28,3);
      break;

    case ENJOYING:
      u8g2.drawLine(30,29,35,25);
      u8g2.drawLine(35,25,40,24);
      u8g2.drawLine(40,24,45,25);
      u8g2.drawLine(45,25,50,29);
      u8g2.drawLine(78,29,83,25);
      u8g2.drawLine(83,25,88,24);
      u8g2.drawLine(88,24,93,25);
      u8g2.drawLine(93,25,98,29);
      break;

    case CARING:
      drawPupilEye(30,22,20,14,7,40,29,3);
      drawPupilEye(78,22,20,14,7,88,29,3);
      break;

    case SMIRK:
      drawPupilEye(30,20,20,17,6,40,28,4);
      u8g2.drawRBox(78,25,20,8,4);
      u8g2.setDrawColor(0);
      u8g2.drawDisc(88,29,2);
      u8g2.setDrawColor(1);
      break;

    case LOVE:
      if (heartScale == 1) {
        drawHeart(27,20,1);
        drawHeart(83,20,1);
      } else {
        drawHeart(18,15,2);
        drawHeart(74,15,2);
      }
      break;

    case PLAYFUL:
      if (playfulWinkActive) {
        // Briefly switch the wink to the left eye.
        u8g2.drawLine(30,28,35,24);
        u8g2.drawLine(35,24,40,23);
        u8g2.drawLine(40,23,45,24);
        u8g2.drawLine(45,24,50,28);
        drawPupilEye(78,20,20,17,6,88,28,4);
      } else {
        drawPupilEye(30,20,20,17,6,40,28,4);
        u8g2.drawLine(78,28,83,24);
        u8g2.drawLine(83,24,88,23);
        u8g2.drawLine(88,23,93,24);
        u8g2.drawLine(93,24,98,28);
      }
      break;

    case CONFIDENT:
      drawPupilEye(30,24,20,11,4,40,29,3);
      drawPupilEye(78,24,20,11,4,88,29,3);
      u8g2.drawHLine(30,19,20);
      u8g2.drawHLine(78,19,20);
      break;

    case CURIOUS:
      if (curiousLookingRight) {
        drawPupilEye(30,20,20,17,6,44,28,3);
        drawPupilEye(78,20,20,17,6,92,28,3);
      } else {
        drawPupilEye(30,20,20,17,6,36,28,3);
        drawPupilEye(78,20,20,17,6,84,28,3);
      }
      u8g2.drawLine(30,15,49,18);
      u8g2.drawHLine(78,18,20);
      break;

    case PEACEFUL:
      u8g2.drawLine(30,27,35,24);
      u8g2.drawLine(35,24,40,23);
      u8g2.drawLine(40,23,45,24);
      u8g2.drawLine(45,24,50,27);
      u8g2.drawLine(78,27,83,24);
      u8g2.drawLine(83,24,88,23);
      u8g2.drawLine(88,23,93,24);
      u8g2.drawLine(93,24,98,27);
      break;

    case SAD:
      u8g2.drawLine(30,22,49,16);
      u8g2.drawLine(79,16,98,22);
      drawPupilEye(30,23,20,15,5,40,32,3);
      drawPupilEye(78,23,20,15,5,88,32,3);
      break;

    case ANGRY:
      u8g2.drawLine(29,15,49,22);
      u8g2.drawLine(79,22,99,15);
      drawPupilEye(30,25,20,10,3,40,29,3);
      drawPupilEye(78,25,20,10,3,88,29,3);
      break;

    default:
      break;
  }
}

// =====================================================
// GENERAL BLINK EYES
// =====================================================

void drawBlinkEyes(uint8_t frame) {
  u8g2.setDrawColor(1);

  if (frame == 1 || frame == 3) {
    u8g2.drawRBox(30,26,20,6,3);
    u8g2.drawRBox(78,26,20,6,3);
  } else if (frame == 2) {
    u8g2.drawRBox(31,28,18,2,1);
    u8g2.drawRBox(79,28,18,2,1);
  }
}

// =====================================================
// DRAW MOOD MOUTH (original base expressions retained)
// =====================================================

void drawMouth() {
  u8g2.setDrawColor(1);

  switch (currentMood) {
    case HAPPY:
      u8g2.drawLine(48,43,56,49);
      u8g2.drawLine(56,49,64,52);
      u8g2.drawLine(64,52,72,49);
      u8g2.drawLine(72,49,80,43);
      break;

    case CHEERFUL:
      u8g2.drawLine(44,41,54,49);
      u8g2.drawLine(54,49,64,53);
      u8g2.drawLine(64,53,74,49);
      u8g2.drawLine(74,49,84,41);
      break;

    case EXCITED:
      u8g2.drawCircle(64,49,6);
      break;

    case RADIANT:
      u8g2.drawRBox(48,42,32,13,4);
      u8g2.setDrawColor(0);
      u8g2.drawHLine(53,46,22);
      u8g2.setDrawColor(1);
      break;

    case REFRESHED:
      u8g2.drawLine(52,46,58,49);
      u8g2.drawLine(58,49,64,50);
      u8g2.drawLine(64,50,70,49);
      u8g2.drawLine(70,49,76,46);
      break;

    case ENJOYING:
      u8g2.drawLine(44,42,54,51);
      u8g2.drawLine(54,51,64,55);
      u8g2.drawLine(64,55,74,51);
      u8g2.drawLine(74,51,84,42);
      break;

    case CARING:
      u8g2.drawLine(51,45,57,49);
      u8g2.drawLine(57,49,64,50);
      u8g2.drawLine(64,50,71,49);
      u8g2.drawLine(71,49,77,45);
      break;

    case SMIRK:
      u8g2.drawLine(49,49,59,50);
      u8g2.drawLine(59,50,69,48);
      u8g2.drawLine(69,48,80,42);
      break;

    case LOVE:
      u8g2.drawLine(51,46,57,51);
      u8g2.drawLine(57,51,64,53);
      u8g2.drawLine(64,53,71,51);
      u8g2.drawLine(71,51,77,46);
      break;

    case PLAYFUL:
      u8g2.drawRBox(52,42,24,13,5);
      u8g2.setDrawColor(0);
      u8g2.drawHLine(56,46,16);
      u8g2.setDrawColor(1);
      u8g2.drawHLine(60,51,8);
      break;

    case CONFIDENT:
      u8g2.drawLine(49,47,58,49);
      u8g2.drawLine(58,49,68,49);
      u8g2.drawLine(68,49,79,45);
      break;

    case CURIOUS:
      u8g2.drawCircle(64,49,4);
      break;

    case PEACEFUL:
      u8g2.drawLine(52,47,58,49);
      u8g2.drawLine(58,49,64,50);
      u8g2.drawLine(64,50,70,49);
      u8g2.drawLine(70,49,76,47);
      break;

    case SAD:
      u8g2.drawLine(48,50,56,44);
      u8g2.drawLine(56,44,64,42);
      u8g2.drawLine(64,42,72,44);
      u8g2.drawLine(72,44,80,50);
      break;

    case ANGRY:
      u8g2.drawHLine(51,51,26);
      break;

    default:
      break;
  }
}

// =====================================================
// RENDER COMPLETE ROBOT
// =====================================================

void drawRobot() {
  u8g2.clearBuffer();

  if (currentMood == EXCITED) {
    // Move the complete face together; do not reshape it.
    drawExcitedFace(excitedYOffset);
  } else {
    bool naturalClosedEyes =
      (currentMood == ENJOYING ||
       currentMood == PEACEFUL ||
       currentMood == LOVE ||
       currentMood == PLAYFUL);

    if (isBlinking && !naturalClosedEyes) {
      drawBlinkEyes(blinkFrame);
    } else {
      drawMoodEyes();
    }

    drawMouth();
  }

  // Mood-specific effects are separate from the face drawing.
  switch (currentMood) {
    case CHEERFUL:
      drawCheerfulBubbles();
      break;

    case RADIANT:
      drawRadiantSparkles();
      break;

    case REFRESHED:
      drawRefreshedEffect();
      break;

    case ENJOYING:
      drawEnjoyingNotes();
      break;

    case CARING:
      drawCaringHearts();
      break;

    case SMIRK:
      drawSmirkGlint();
      break;

    case CONFIDENT:
      drawConfidentGlint();
      break;

    case PEACEFUL:
      drawPeacefulZ();
      break;

    case SAD:
      drawSadTears();
      break;

    case ANGRY:
      drawAngryVibration();
      break;

    default:
      break;
  }

  u8g2.sendBuffer();
}

// =====================================================
// BLINK CONTROL
// =====================================================

bool canBlink() {
  return !(currentMood == EXCITED ||
           currentMood == ENJOYING ||
           currentMood == PLAYFUL ||
           currentMood == PEACEFUL ||
           currentMood == LOVE);
}

void scheduleNextBlink(unsigned long now) {
  nextBlinkTime = now + random(2500, 5000);
}

// =====================================================
// CHANGE MOOD
// =====================================================

void resetMoodAnimations(unsigned long now) {
  isBlinking = false;
  blinkFrame = 0;

  heartScale = 1;
  lovePulseFrame = 0;
  sparkleFrame = 0;

  excitedBounceFrame = 0;
  excitedYOffset = 0;

  sadTearFrame = 0;
  cheerfulBubbleFrame = 0;
  refreshedWaveFrame = 0;
  enjoyingNoteFrame = 0;
  caringHeartFrame = 0;
  smirkGlintFrame = 0;
  playfulWinkActive = false;
  confidentGlintFrame = 0;
  curiousLookingRight = true;
  peacefulZFrame = 0;
  angryShakeFrame = 0;

  lastLoveAnimationTime = now;
  lastSparkleTime = now;
  lastExcitedBounceTime = now;
  lastSadAnimationTime = now;
  lastCheerfulTime = now;
  lastRefreshedTime = now;
  lastEnjoyingTime = now;
  lastCaringTime = now;
  lastSmirkTime = now;
  lastConfidentTime = now;
  lastCuriousTime = now;
  lastPeacefulTime = now;
  lastAngryTime = now;

  nextPlayfulWinkTime = now + random(1200, 2400);
  playfulWinkStart = now;

  scheduleNextBlink(now);
}

void changeMood() {
  currentMood = (Mood)((currentMood + 1) % MOOD_COUNT);

  unsigned long now = millis();
  resetMoodAnimations(now);
  drawRobot();

  Serial.print("Current Mood: ");
  Serial.print((int)currentMood + 1);
  Serial.print(" - ");
  Serial.println(moodNames[currentMood]);
}

// =====================================================
// BUTTON HANDLER
// =====================================================

void checkButton() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime >= debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) {
        changeMood();
      }
    }
  }

  lastButtonReading = reading;
}

// =====================================================
// NORMAL EYE BLINK
// =====================================================

void updateBlink() {
  unsigned long now = millis();

  if (!canBlink()) return;

  if (!isBlinking && (long)(now - nextBlinkTime) >= 0) {
    isBlinking = true;
    blinkFrame = 1;
    lastFrameTime = now;
    drawRobot();
  }

  if (isBlinking && now - lastFrameTime >= frameDuration) {
    lastFrameTime = now;
    blinkFrame++;

    if (blinkFrame > 4) {
      isBlinking = false;
      blinkFrame = 0;
      scheduleNextBlink(now);
    }

    drawRobot();
  }
}

// =====================================================
// CHEERFUL BUBBLES
// =====================================================

void updateCheerfulAnimation() {
  if (currentMood != CHEERFUL) return;

  unsigned long now = millis();
  if (now - lastCheerfulTime >= 320) {
    lastCheerfulTime = now;
    cheerfulBubbleFrame = (cheerfulBubbleFrame + 1) % 5;
    drawRobot();
  }
}

// =====================================================
// LOVE HEART PULSE
// =====================================================

void updateLoveAnimation() {
  if (currentMood != LOVE) return;

  unsigned long now = millis();
  if (now - lastLoveAnimationTime >= lovePulseInterval) {
    lastLoveAnimationTime = now;
    lovePulseFrame = (lovePulseFrame + 1) % 4;
    heartScale = (lovePulseFrame == 0 || lovePulseFrame == 3) ? 1 : 2;
    drawRobot();
  }
}

// =====================================================
// RADIANT SPARKLE
// =====================================================

void updateRadiantAnimation() {
  if (currentMood != RADIANT) return;

  unsigned long now = millis();
  if (now - lastSparkleTime >= sparkleInterval) {
    lastSparkleTime = now;
    sparkleFrame = (sparkleFrame + 1) % 4;
    drawRobot();
  }
}

// =====================================================
// EXCITED BOUNCE
// =====================================================

void updateExcitedAnimation() {
  if (currentMood != EXCITED) return;

  unsigned long now = millis();
  if (now - lastExcitedBounceTime >= excitedBounceInterval) {
    lastExcitedBounceTime = now;
    excitedBounceFrame = (excitedBounceFrame + 1) % excitedBounceFrameCount;
    excitedYOffset = excitedBounceOffsets[excitedBounceFrame];
    drawRobot();
  }
}

// =====================================================
// REFRESHED RISING ARROWS
// =====================================================

void updateRefreshedAnimation() {
  if (currentMood != REFRESHED) return;

  unsigned long now = millis();
  if (now - lastRefreshedTime >= 260) {
    lastRefreshedTime = now;
    refreshedWaveFrame = (refreshedWaveFrame + 1) % 5;
    drawRobot();
  }
}

// =====================================================
// ENJOYING FLOATING MUSIC NOTES
// =====================================================

void updateEnjoyingAnimation() {
  if (currentMood != ENJOYING) return;

  unsigned long now = millis();
  if (now - lastEnjoyingTime >= 280) {
    lastEnjoyingTime = now;
    enjoyingNoteFrame = (enjoyingNoteFrame + 1) % 5;
    drawRobot();
  }
}

// =====================================================
// CARING FLOATING HEARTS
// =====================================================

void updateCaringAnimation() {
  if (currentMood != CARING) return;

  unsigned long now = millis();
  if (now - lastCaringTime >= 300) {
    lastCaringTime = now;
    caringHeartFrame = (caringHeartFrame + 1) % 6;
    drawRobot();
  }
}

// =====================================================
// SMIRK GLINT
// =====================================================

void updateSmirkAnimation() {
  if (currentMood != SMIRK) return;

  unsigned long now = millis();
  if (now - lastSmirkTime >= 260) {
    lastSmirkTime = now;
    smirkGlintFrame = (smirkGlintFrame + 1) % 4;
    drawRobot();
  }
}

// =====================================================
// PLAYFUL ALTERNATING WINK
// Only the eye wink changes; mouth stays fixed.
// =====================================================

void updatePlayfulAnimation() {
  if (currentMood != PLAYFUL) return;

  unsigned long now = millis();

  if (!playfulWinkActive && (long)(now - nextPlayfulWinkTime) >= 0) {
    playfulWinkActive = true;
    playfulWinkStart = now;
    drawRobot();
  }

  if (playfulWinkActive && now - playfulWinkStart >= playfulWinkDuration) {
    playfulWinkActive = false;
    nextPlayfulWinkTime = now + random(1300, 2600);
    drawRobot();
  }
}

// =====================================================
// CONFIDENT GLINT
// =====================================================

void updateConfidentAnimation() {
  if (currentMood != CONFIDENT) return;

  unsigned long now = millis();
  if (now - lastConfidentTime >= 500) {
    lastConfidentTime = now;
    confidentGlintFrame = (confidentGlintFrame + 1) % 3;
    drawRobot();
  }
}

// =====================================================
// CURIOUS LEFT-RIGHT EYE MOVEMENT
// Mouth remains fixed.
// =====================================================

void updateCuriousAnimation() {
  if (currentMood != CURIOUS) return;

  unsigned long now = millis();
  if (now - lastCuriousTime >= 650) {
    lastCuriousTime = now;
    curiousLookingRight = !curiousLookingRight;
    drawRobot();
  }
}

// =====================================================
// PEACEFUL FLOATING Z MARKS
// =====================================================

void updatePeacefulAnimation() {
  if (currentMood != PEACEFUL) return;

  unsigned long now = millis();
  if (now - lastPeacefulTime >= 500) {
    lastPeacefulTime = now;
    peacefulZFrame = (peacefulZFrame + 1) % 5;
    drawRobot();
  }
}

// =====================================================
// SAD FALLING TEARS
// Face expression remains unchanged.
// =====================================================

void updateSadAnimation() {
  if (currentMood != SAD) return;

  unsigned long now = millis();
  if (now - lastSadAnimationTime >= sadTearInterval) {
    lastSadAnimationTime = now;
    sadTearFrame = (sadTearFrame + 1) % sadTearFrameCount;
    drawRobot();
  }
}

// =====================================================
// ANGRY VIBRATION MARKS
// Face expression remains unchanged.
// =====================================================

void updateAngryAnimation() {
  if (currentMood != ANGRY) return;

  unsigned long now = millis();
  if (now - lastAngryTime >= 100) {
    lastAngryTime = now;
    angryShakeFrame = (angryShakeFrame + 1) % 4;
    drawRobot();
  }
}

// =====================================================
// SETUP
// =====================================================

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Wire.begin(21, 22);
  u8g2.setI2CAddress(0x3C * 2);
  u8g2.begin();

  randomSeed(micros());

  unsigned long now = millis();
  resetMoodAnimations(now);
  drawRobot();

  Serial.println("================================");
  Serial.println("MOOD-BOT V1.0 - FINAL FIRMWARE");
  Serial.println("15 MOODS READY");
  Serial.println("All mood effects enabled");
  Serial.println("Current Mood: HAPPY");
  Serial.println("================================");
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {
  checkButton();

  updateBlink();

  updateCheerfulAnimation();
  updateLoveAnimation();
  updateRadiantAnimation();
  updateExcitedAnimation();
  updateRefreshedAnimation();
  updateEnjoyingAnimation();
  updateCaringAnimation();
  updateSmirkAnimation();
  updatePlayfulAnimation();
  updateConfidentAnimation();
  updateCuriousAnimation();
  updatePeacefulAnimation();
  updateSadAnimation();
  updateAngryAnimation();
}
