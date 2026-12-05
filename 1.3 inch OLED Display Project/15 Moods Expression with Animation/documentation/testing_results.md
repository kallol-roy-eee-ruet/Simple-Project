# Testing Results

## Test scope and evidence

The project owner reports that all 15 mood expressions and their corresponding visual effects were tested on the ESP32 hardware prototype. The repository also includes user-supplied prototype photographs in `media/hardware/`.

**Validation distinction:** the modular source in `firmware/MOOD_BOT_V1/` reorganizes the integrated single-file firmware into separate modules. Its C++ translation units passed a host-side compile/link check against lightweight Arduino/U8g2 interface stubs during repository preparation. This is not a substitute for compiling with the actual ESP32 Arduino core and U8g2 library. The modular build still requires a fresh Arduino IDE compile and a complete hardware regression test before it can be described as hardware-validated. The monolithic baseline is retained as `MOOD_BOT_V1_MONOLITHIC_REFERENCE.ino` for comparison and recovery.

## Hardware test configuration

- Controller: DOIT ESP32 DevKit V1
- Display: 1.3-inch SH1106, 128 × 64, I2C
- Detected I2C address: `0x3C`
- Button: GPIO 23 to GND, `INPUT_PULLUP`
- OLED SDA/SCL: GPIO 21 / GPIO 22

## Mood regression checklist

| # | Mood | Expected effect | Owner-reported prototype test | Screenshot/video evidence |
|---:|---|---|---|---|
| 1 | HAPPY | Natural eye blinking | Reported tested | Add `media/moods/01-happy.png` |
| 2 | CHEERFUL | Floating bubbles | Reported tested | Add `media/moods/02-cheerful.png` |
| 3 | EXCITED | Whole-face bounce | Reported tested | Add `media/moods/03-excited.png` |
| 4 | RADIANT | Sparkles; face fixed | Reported tested | Add `media/moods/04-radiant.png` |
| 5 | REFRESHED | Rising arrows | Reported tested | Add `media/moods/05-refreshed.png` |
| 6 | ENJOYING | Floating music notes | Reported tested | Add `media/moods/06-enjoying.png` |
| 7 | CARING | Floating hearts | Reported tested | Add `media/moods/07-caring.png` |
| 8 | SMIRK | Eye-corner glint | Reported tested | Add `media/moods/08-smirk.png` |
| 9 | LOVE | Heart-eye pulse | Reported tested | Add `media/moods/09-love.png` |
| 10 | PLAYFUL | Intermittent alternating wink | Reported tested | Add `media/moods/10-playful.png` |
| 11 | CONFIDENT | Subtle glint | Reported tested | Add `media/moods/11-confident.png` |
| 12 | CURIOUS | Left/right pupil movement | Reported tested | Add `media/moods/12-curious.png` |
| 13 | PEACEFUL | Floating Z marks | Reported tested | Add `media/moods/13-peaceful.png` |
| 14 | SAD | Falling tears | Reported tested | Add `media/moods/14-sad.png` |
| 15 | ANGRY | Vibration marks | Reported tested | Add `media/moods/15-angry.png` |

## Regression tests to perform on the modular sketch

- [ ] Compile with the exact versions recorded in `development_environment.md`.
- [ ] Confirm boot starts at HAPPY.
- [ ] Confirm each physical press advances exactly one mood.
- [ ] Confirm ANGRY wraps to HAPPY.
- [ ] Confirm each of the 15 effects is visible and stays within the OLED area.
- [ ] Confirm button input remains responsive during each active animation.
- [ ] Confirm no display freeze or unexpected reset during a 10-minute run.
- [ ] Confirm OLED and ESP32 remain stable on USB power.

## Test session record

| Field | Value to fill for a release |
|---|---|
| Test date | `YYYY-MM-DD` |
| Firmware commit / tag | `e.g. v1.0.0` |
| Arduino IDE version | Fill from IDE |
| ESP32 core version | Fill from Boards Manager |
| U8g2 version | Fill from Library Manager |
| Board marking | Record exact marking |
| Result / notes | Record pass, fail, and observations |
