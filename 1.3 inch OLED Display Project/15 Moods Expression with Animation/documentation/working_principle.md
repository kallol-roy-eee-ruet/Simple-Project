# Working Principle

## 1. System overview

MOOD-BOT is an offline desktop expression display. An ESP32 controls a monochrome SH1106 OLED over I2C and reads one normally-open momentary push button. Each debounced press advances the active mood through a fixed 15-mood sequence.

## 2. Functional blocks

1. **Input:** GPIO 23 is configured as `INPUT_PULLUP`. Released = HIGH; pressed = LOW.
2. **Debouncing:** the button input must remain stable for 40 ms before a press event is accepted.
3. **Mood manager:** stores the current mood and advances it modulo 15. ANGRY wraps back to HAPPY.
4. **Animation engine:** updates timing and animation state using elapsed-time checks with `millis()`; animation state is separate from drawing code.
5. **Face renderer:** draws the chosen eyes, pupils, and mouth plus the active mood effect into a U8g2 frame buffer.
6. **Display output:** `sendBuffer()` transfers the rendered 128 × 64 monochrome frame to the OLED.

## 3. Mood sequence and effects

| Order | Mood | Visual effect |
|---:|---|---|
| 1 | HAPPY | Natural eye blinking |
| 2 | CHEERFUL | Floating bubbles |
| 3 | EXCITED | Whole face bounces; eye/mouth geometry stays fixed |
| 4 | RADIANT | Sparkle effects; face expression stays fixed |
| 5 | REFRESHED | Rising arrow / refresh accents |
| 6 | ENJOYING | Floating music notes |
| 7 | CARING | Floating hearts |
| 8 | SMIRK | Occasional eye-corner glint |
| 9 | LOVE | Heart-shaped eyes pulse between two sizes |
| 10 | PLAYFUL | Intermittent alternating wink; mouth stays fixed |
| 11 | CONFIDENT | Subtle eye-corner glint |
| 12 | CURIOUS | Pupils look left and right; mouth stays fixed |
| 13 | PEACEFUL | Floating Z marks |
| 14 | SAD | Falling tears; base expression stays fixed |
| 15 | ANGRY | Alternating vibration marks; base expression stays fixed |

## 4. Non-blocking timing

The firmware avoids long `delay()` calls in the main animation flow. Each animation stores its previous update time and changes its state only when its interval has elapsed. This allows the input handler to keep checking the button while effects are active.

## 5. Rendering rule

Each redraw follows this order:

1. Clear the frame buffer.
2. Draw the base face (or the EXCITED face at its current vertical offset).
3. Draw the mood-specific decorative effect.
4. Transfer the frame buffer to the OLED.

The face design intentionally omits a head border, antenna, ears, and cheeks. Visual identity comes from the eyes, pupils, mouth, and animation effects.

## 6. Current hardware configuration

- ESP32 DevKit V1 (DOIT variant used during development)
- 1.3-inch SH1106 128 × 64 I2C OLED
- I2C address `0x3C`
- SDA GPIO 21; SCL GPIO 22
- Momentary button GPIO 23 to GND with `INPUT_PULLUP`
- OLED powered from the ESP32 3.3 V pin in the prototype

## 7. Limitations

- The OLED is monochrome; expressions are differentiated by geometry and movement, not color.
- Exact OLED breakout wiring and accepted voltage are module-specific; verify the actual board labels.
- The included modular sketch is a refactor of the working single-file baseline. It must be compiled and re-tested on the user's exact ESP32/OLED hardware before being treated as hardware-validated.
- No custom PCB or final 3D enclosure is included in this release.
