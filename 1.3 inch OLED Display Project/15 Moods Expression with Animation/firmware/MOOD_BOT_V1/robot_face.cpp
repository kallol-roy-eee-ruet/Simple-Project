#include <Wire.h>
#include "config.h"
#include "robot_face.h"

namespace {
U8G2_SH1106_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

void drawPupilEye(int x, int y, int w, int h, int radius,
                  int pupilX, int pupilY, int pupilRadius) {
  display.setDrawColor(1);
  display.drawRBox(x, y, w, h, radius);
  display.setDrawColor(0);
  display.drawDisc(pupilX, pupilY, pupilRadius);
  display.setDrawColor(1);
  display.drawPixel(pupilX - 1, pupilY - 2);
}

void drawHeart(int x, int y, uint8_t scale) {
  const uint8_t offsets[9] = {0, 2, 1, 0, 1, 3, 5, 7, 8};
  const uint8_t widths[9]  = {0, 14, 16, 18, 16, 12, 8, 4, 2};
  for (int row = 0; row < 9; ++row) {
    for (int dy = 0; dy < scale; ++dy) {
      const int yy = y + row * scale + dy;
      if (row == 0) {
        display.drawHLine(x + 4 * scale, yy, 4 * scale);
        display.drawHLine(x + 10 * scale, yy, 4 * scale);
      } else {
        display.drawHLine(x + offsets[row] * scale, yy, widths[row] * scale);
      }
    }
  }
}

void drawSparkle(int x, int y, uint8_t size) {
  display.drawVLine(x, y - size, (2 * size) + 1);
  display.drawHLine(x - size, y, (2 * size) + 1);
  display.drawPixel(x - 1, y - 1);
  display.drawPixel(x + 1, y - 1);
  display.drawPixel(x - 1, y + 1);
  display.drawPixel(x + 1, y + 1);
}

void drawTearDrop(int x, int y) {
  display.drawPixel(x, y - 3);
  display.drawLine(x - 1, y - 2, x + 1, y - 2);
  display.drawDisc(x, y, 2);
}

void drawRadiantSparkles(const AnimationState& a) {
  switch (a.sparkleFrame) {
    case 0:
      drawSparkle(13, 18, 3); drawSparkle(115, 18, 3); break;
    case 1:
      drawSparkle(13, 18, 2); drawSparkle(115, 18, 2);
      drawSparkle(64, 7, 3); break;
    case 2:
      drawSparkle(13, 44, 3); drawSparkle(115, 44, 3); break;
    case 3:
      drawSparkle(13, 18, 4); drawSparkle(115, 18, 4);
      drawSparkle(64, 7, 2); break;
  }
}

void drawExcitedFace(int8_t yOffset) {
  drawPupilEye(28, 17 + yOffset, 24, 22, 9, 40, 28 + yOffset, 4);
  drawPupilEye(76, 17 + yOffset, 24, 22, 9, 88, 28 + yOffset, 4);
  display.drawCircle(64, 49 + yOffset, 6);
}

void drawCheerfulBubbles(const AnimationState& a) {
  const int yLeft = 40 - (a.cheerfulBubbleFrame * 3);
  const int yRight = 23 + (a.cheerfulBubbleFrame * 2);
  display.drawCircle(13, yLeft, 2);
  display.drawCircle(115, yRight, 2);
  if (a.cheerfulBubbleFrame % 2 == 0) {
    display.drawPixel(18, yLeft - 7);
    display.drawPixel(109, yRight + 7);
  }
}

void drawUpArrow(int x, int y) {
  display.drawVLine(x, y + 2, 7);
  display.drawLine(x, y + 2, x - 3, y + 5);
  display.drawLine(x, y + 2, x + 3, y + 5);
}

void drawRefreshedEffect(const AnimationState& a) {
  const int y = 33 - (a.refreshedWaveFrame * 3);
  drawUpArrow(13, y);
  drawUpArrow(115, y + 5);
  if (a.refreshedWaveFrame % 2 == 0) {
    display.drawHLine(7, 49, 5);
    display.drawHLine(116, 14, 5);
  }
}

void drawMusicNote(int x, int y) {
  display.drawDisc(x, y, 2);
  display.drawVLine(x + 2, y - 10, 10);
  display.drawLine(x + 2, y - 10, x + 7, y - 8);
}

void drawEnjoyingNotes(const AnimationState& a) {
  const int y1 = 39 - (a.enjoyingNoteFrame * 3);
  const int y2 = 21 + (a.enjoyingNoteFrame * 2);
  drawMusicNote(13, y1);
  drawMusicNote(107, y2);
}

void drawCaringHearts(const AnimationState& a) {
  const int yLeft = 42 - (a.caringHeartFrame * 3);
  const int yRight = 34 - (a.caringHeartFrame * 3);
  drawHeart(7, yLeft, 1);
  drawHeart(104, yRight, 1);
}

void drawSmirkGlint(const AnimationState& a) {
  if (a.smirkGlintFrame == 1) drawSparkle(105, 17, 2);
  else if (a.smirkGlintFrame == 3) {
    display.drawPixel(107, 18);
    display.drawPixel(109, 18);
  }
}

void drawConfidentGlint(const AnimationState& a) {
  if (a.confidentGlintFrame == 1) drawSparkle(109, 19, 2);
}

void drawZMark(int x, int y) {
  display.drawHLine(x, y, 5);
  display.drawLine(x + 4, y, x, y + 5);
  display.drawHLine(x, y + 5, 5);
}

void drawPeacefulZ(const AnimationState& a) {
  const int y = 24 - (a.peacefulZFrame * 2);
  drawZMark(105, y);
  if (a.peacefulZFrame >= 2) drawZMark(115, y + 13);
}

void drawSadTears(const AnimationState& a) {
  const uint8_t rightFrame = (a.sadTearFrame + 4) % 9;
  const int leftTearY = 38 + (a.sadTearFrame * 2);
  const int rightTearY = 38 + (rightFrame * 2);
  drawTearDrop(26, leftTearY);
  drawTearDrop(102, rightTearY);
}

void drawAngryVibration(const AnimationState& a) {
  if (a.angryShakeFrame == 0 || a.angryShakeFrame == 2) {
    display.drawLine(11, 23, 15, 19);
    display.drawLine(11, 31, 15, 27);
  }
  if (a.angryShakeFrame == 1 || a.angryShakeFrame == 3) {
    display.drawLine(113, 19, 117, 23);
    display.drawLine(113, 27, 117, 31);
  }
}

void drawMoodEyes(Mood mood, const AnimationState& a) {
  display.setDrawColor(1);
  switch (mood) {
    case HAPPY:
      drawPupilEye(30,20,20,17,6,40,28,4);
      drawPupilEye(78,20,20,17,6,88,28,4); break;
    case CHEERFUL:
      drawPupilEye(30,23,20,13,6,40,29,3);
      drawPupilEye(78,23,20,13,6,88,29,3); break;
    case EXCITED:
      drawPupilEye(28,17,24,22,9,40,28,4);
      drawPupilEye(76,17,24,22,9,88,28,4); break;
    case RADIANT:
      drawPupilEye(30,18,20,20,8,40,27,3);
      drawPupilEye(78,18,20,20,8,88,27,3); break;
    case REFRESHED:
      drawPupilEye(31,21,18,15,7,40,28,3);
      drawPupilEye(79,21,18,15,7,88,28,3); break;
    case ENJOYING:
      display.drawLine(30,29,35,25); display.drawLine(35,25,40,24);
      display.drawLine(40,24,45,25); display.drawLine(45,25,50,29);
      display.drawLine(78,29,83,25); display.drawLine(83,25,88,24);
      display.drawLine(88,24,93,25); display.drawLine(93,25,98,29); break;
    case CARING:
      drawPupilEye(30,22,20,14,7,40,29,3);
      drawPupilEye(78,22,20,14,7,88,29,3); break;
    case SMIRK:
      drawPupilEye(30,20,20,17,6,40,28,4);
      display.drawRBox(78,25,20,8,4);
      display.setDrawColor(0); display.drawDisc(88,29,2); display.setDrawColor(1); break;
    case LOVE:
      if (a.heartScale == 1) { drawHeart(27,20,1); drawHeart(83,20,1); }
      else { drawHeart(18,15,2); drawHeart(74,15,2); }
      break;
    case PLAYFUL:
      if (a.playfulWinkActive) {
        display.drawLine(30,28,35,24); display.drawLine(35,24,40,23);
        display.drawLine(40,23,45,24); display.drawLine(45,24,50,28);
        drawPupilEye(78,20,20,17,6,88,28,4);
      } else {
        drawPupilEye(30,20,20,17,6,40,28,4);
        display.drawLine(78,28,83,24); display.drawLine(83,24,88,23);
        display.drawLine(88,23,93,24); display.drawLine(93,24,98,28);
      }
      break;
    case CONFIDENT:
      drawPupilEye(30,24,20,11,4,40,29,3);
      drawPupilEye(78,24,20,11,4,88,29,3);
      display.drawHLine(30,19,20); display.drawHLine(78,19,20); break;
    case CURIOUS:
      if (a.curiousLookingRight) {
        drawPupilEye(30,20,20,17,6,44,28,3);
        drawPupilEye(78,20,20,17,6,92,28,3);
      } else {
        drawPupilEye(30,20,20,17,6,36,28,3);
        drawPupilEye(78,20,20,17,6,84,28,3);
      }
      display.drawLine(30,15,49,18); display.drawHLine(78,18,20); break;
    case PEACEFUL:
      display.drawLine(30,27,35,24); display.drawLine(35,24,40,23);
      display.drawLine(40,23,45,24); display.drawLine(45,24,50,27);
      display.drawLine(78,27,83,24); display.drawLine(83,24,88,23);
      display.drawLine(88,23,93,24); display.drawLine(93,24,98,27); break;
    case SAD:
      display.drawLine(30,22,49,16); display.drawLine(79,16,98,22);
      drawPupilEye(30,23,20,15,5,40,32,3);
      drawPupilEye(78,23,20,15,5,88,32,3); break;
    case ANGRY:
      display.drawLine(29,15,49,22); display.drawLine(79,22,99,15);
      drawPupilEye(30,25,20,10,3,40,29,3);
      drawPupilEye(78,25,20,10,3,88,29,3); break;
    case MOOD_COUNT: default: break;
  }
}

void drawBlinkEyes(uint8_t frame) {
  display.setDrawColor(1);
  if (frame == 1 || frame == 3) {
    display.drawRBox(30,26,20,6,3);
    display.drawRBox(78,26,20,6,3);
  } else if (frame == 2) {
    display.drawRBox(31,28,18,2,1);
    display.drawRBox(79,28,18,2,1);
  }
}

void drawMouth(Mood mood) {
  display.setDrawColor(1);
  switch (mood) {
    case HAPPY:
      display.drawLine(48,43,56,49); display.drawLine(56,49,64,52);
      display.drawLine(64,52,72,49); display.drawLine(72,49,80,43); break;
    case CHEERFUL:
      display.drawLine(44,41,54,49); display.drawLine(54,49,64,53);
      display.drawLine(64,53,74,49); display.drawLine(74,49,84,41); break;
    case EXCITED: display.drawCircle(64,49,6); break;
    case RADIANT:
      display.drawRBox(48,42,32,13,4); display.setDrawColor(0);
      display.drawHLine(53,46,22); display.setDrawColor(1); break;
    case REFRESHED:
      display.drawLine(52,46,58,49); display.drawLine(58,49,64,50);
      display.drawLine(64,50,70,49); display.drawLine(70,49,76,46); break;
    case ENJOYING:
      display.drawLine(44,42,54,51); display.drawLine(54,51,64,55);
      display.drawLine(64,55,74,51); display.drawLine(74,51,84,42); break;
    case CARING:
      display.drawLine(51,45,57,49); display.drawLine(57,49,64,50);
      display.drawLine(64,50,71,49); display.drawLine(71,49,77,45); break;
    case SMIRK:
      display.drawLine(49,49,59,50); display.drawLine(59,50,69,48);
      display.drawLine(69,48,80,42); break;
    case LOVE:
      display.drawLine(51,46,57,51); display.drawLine(57,51,64,53);
      display.drawLine(64,53,71,51); display.drawLine(71,51,77,46); break;
    case PLAYFUL:
      display.drawRBox(52,42,24,13,5); display.setDrawColor(0);
      display.drawHLine(56,46,16); display.setDrawColor(1);
      display.drawHLine(60,51,8); break;
    case CONFIDENT:
      display.drawLine(49,47,58,49); display.drawLine(58,49,68,49);
      display.drawLine(68,49,79,45); break;
    case CURIOUS: display.drawCircle(64,49,4); break;
    case PEACEFUL:
      display.drawLine(52,47,58,49); display.drawLine(58,49,64,50);
      display.drawLine(64,50,70,49); display.drawLine(70,49,76,47); break;
    case SAD:
      display.drawLine(48,50,56,44); display.drawLine(56,44,64,42);
      display.drawLine(64,42,72,44); display.drawLine(72,44,80,50); break;
    case ANGRY: display.drawHLine(51,51,26); break;
    case MOOD_COUNT: default: break;
  }
}
}

void beginRobotDisplay() {
  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  display.setI2CAddress(OLED_I2C_ADDRESS * 2);
  display.begin();
}

void renderRobotFace(Mood mood, const AnimationState& a) {
  display.clearBuffer();

  if (mood == EXCITED) {
    drawExcitedFace(a.excitedYOffset);
  } else {
    const bool naturalClosedEyes =
      (mood == ENJOYING || mood == PEACEFUL || mood == LOVE || mood == PLAYFUL);

    if (a.isBlinking && !naturalClosedEyes) drawBlinkEyes(a.blinkFrame);
    else drawMoodEyes(mood, a);

    drawMouth(mood);
  }

  switch (mood) {
    case CHEERFUL: drawCheerfulBubbles(a); break;
    case RADIANT: drawRadiantSparkles(a); break;
    case REFRESHED: drawRefreshedEffect(a); break;
    case ENJOYING: drawEnjoyingNotes(a); break;
    case CARING: drawCaringHearts(a); break;
    case SMIRK: drawSmirkGlint(a); break;
    case CONFIDENT: drawConfidentGlint(a); break;
    case PEACEFUL: drawPeacefulZ(a); break;
    case SAD: drawSadTears(a); break;
    case ANGRY: drawAngryVibration(a); break;
    default: break;
  }

  display.sendBuffer();
}
