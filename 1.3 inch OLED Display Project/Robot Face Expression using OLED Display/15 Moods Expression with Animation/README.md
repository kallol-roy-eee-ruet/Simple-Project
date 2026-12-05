# Robot Face Expression using OLED Display

**Project nickname:** MOOD-BOT  
**Type:** ESP32-based offline desktop mood display  
**Controller:** DOIT ESP32 DevKit V1  
**Display:** 1.3-inch SH1106 I2C OLED, 128 × 64  
**Input:** One normally-open momentary push button  
**Firmware:** Arduino C++ / U8g2

MOOD-BOT is a compact desktop companion that displays a minimalist animated robot face. A single button cycles through 15 expressions. Each mood has a distinct facial design and a visual effect. The prototype is designed to operate locally without Wi-Fi or a cloud service.

## Prototype preview

The following photographs were supplied from the working breadboard prototype:

![MOOD-BOT happy face on the SH1106 OLED](media/hardware/prototype-happy-face.jpg)

More prototype photographs: [`media/hardware/`](media/hardware/README.md).  
Mood-by-mood screenshots: [`media/moods/`](media/moods/README.md).  
Video/GIF instructions: [`media/demo/`](media/demo/README.md).

## Demo

A full-cycle video/GIF has not been added yet. Follow [`documentation/media_upload_guide.md`](documentation/media_upload_guide.md) to record the real device and add `media/demo/mood-bot-full-cycle.mp4` or `media/demo/mood-bot-full-cycle.gif`.

## Features

- 15 moods: HAPPY, CHEERFUL, EXCITED, RADIANT, REFRESHED, ENJOYING, CARING, SMIRK, LOVE, PLAYFUL, CONFIDENT, CURIOUS, PEACEFUL, SAD and ANGRY.
- Single-button sequential mood selection with software debouncing.
- Non-blocking animation timing using `millis()`.
- Automatic eye blinking where appropriate.
- LOVE: pulsing heart-shaped eyes.
- RADIANT: decorative sparkles; base expression stays fixed.
- EXCITED: the complete face bounces while its expression geometry stays fixed.
- SAD: falling tears; base expression stays fixed.
- Additional effects: floating bubbles, rising arrows, music notes, hearts, eye glints, winks, pupil movement, floating Z marks and vibration marks.
- Minimal face design: no head border, antenna, ears or cheeks.

## Hardware

| Component | Quantity | Notes |
|---|---:|---|
| ESP32 DevKit V1 | 1 | DOIT ESP32 DEVKIT V1 used in prototype |
| OLED | 1 | 1.3-inch SH1106, 128 × 64, I2C |
| Momentary push button | 1 | Normally open |
| Breadboard | 1 | Prototype wiring |
| Jumper wires | As needed | Power, ground, I2C and input |
| USB data cable | 1 | Programming and power |

Full BOM: [`documentation/components.md`](documentation/components.md).

## Circuit and pin connections

![MOOD-BOT connection diagram](hardware/circuit_diagram.png)

| OLED / Button | ESP32 DevKit V1 |
|---|---|
| OLED VCC | 3V3 |
| OLED GND | GND |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Button terminal 1 | GPIO 23 |
| Button terminal 2 | GND |

The button uses `INPUT_PULLUP`: released = HIGH, pressed = LOW. The OLED is powered from 3.3 V in this prototype. Check the exact module labels and specifications before wiring; OLED pin order and input-voltage tolerance vary by breakout board. See [`hardware/pin_configuration.md`](hardware/pin_configuration.md).

## Quick start

1. Install Arduino IDE.
2. Install the ESP32 board package by Espressif Systems.
3. Install **U8g2 by olikraus** from Library Manager. `Wire` is provided by the ESP32 Arduino framework and is not a separate Library Manager installation.
4. Connect the OLED and button as shown above.
5. Open `firmware/MOOD_BOT_V1/MOOD_BOT_V1.ino` in Arduino IDE. Keep the `.h` and `.cpp` files beside the `.ino` in the same sketch folder.
6. Select the DOIT ESP32 DEVKIT V1 board and correct serial port.
7. Verify/compile and upload. Open Serial Monitor at 115200 baud.

Detailed instructions: [`documentation/working_principle.md`](documentation/working_principle.md) and [`UPLOAD_TO_GITHUB.md`](UPLOAD_TO_GITHUB.md).

## Mood sequence

`HAPPY → CHEERFUL → EXCITED → RADIANT → REFRESHED → ENJOYING → CARING → SMIRK → LOVE → PLAYFUL → CONFIDENT → CURIOUS → PEACEFUL → SAD → ANGRY → HAPPY`

## Repository structure

```text
Robot-Face-Expression-using-OLED-Display/
├── .github/
│   ├── ISSUE_TEMPLATE/
│   ├── PULL_REQUEST_TEMPLATE.md
│   └── workflows/arduino-ci.yml
├── firmware/
│   ├── MOOD_BOT_V1/
│   │   ├── MOOD_BOT_V1.ino
│   │   ├── config.h
│   │   ├── mood_manager.h / .cpp
│   │   ├── button_input.h / .cpp
│   │   ├── animation_engine.h / .cpp
│   │   └── robot_face.h / .cpp
│   └── reference/
│       └── MOOD_BOT_V1_MONOLITHIC_REFERENCE/
│           └── MOOD_BOT_V1_MONOLITHIC_REFERENCE.ino
├── hardware/
├── enclosure/
├── documentation/
├── media/
│   ├── hardware/
│   ├── moods/
│   └── demo/
├── CONTRIBUTING.md
├── CHANGELOG.md
├── LICENSE
└── README.md
```

## Firmware architecture

The modular firmware separates input, mood state, animation updates and rendering. `loop()` checks the button and updates animation state; the display renderer redraws once when the state changes. See [`documentation/architecture.md`](documentation/architecture.md) and [`documentation/animation_guide.md`](documentation/animation_guide.md).

A single-file integrated reference sketch is kept in a separate `firmware/reference/` folder. It is deliberately outside the active Arduino sketch folder so Arduino IDE does not combine two `.ino` files into one build.

## Development environment versions

Exact Arduino IDE, ESP32 core and U8g2 versions from the original prototype were not recorded. They are intentionally marked as not recorded instead of guessed. Before creating a public release, fill in [`documentation/development_environment.md`](documentation/development_environment.md) with the versions shown on the development computer.

## Testing and validation status

The project owner reports that all 15 moods and their visual effects were tested on the ESP32 breadboard prototype. The supplied hardware photographs document early prototype checks. The reorganized modular firmware in this repository still needs a fresh compile and hardware regression run; the monolithic reference file is retained for comparison. Record test details and add mood-specific screenshots in [`documentation/testing_results.md`](documentation/testing_results.md) and [`media/moods/`](media/moods/README.md).

## Troubleshooting and limitations

See [`documentation/troubleshooting.md`](documentation/troubleshooting.md) and [`documentation/known_issues.md`](documentation/known_issues.md). The current connection drawing documents prototype wiring, not a PCB-ready electrical schematic. A custom PCB and final 3D-printed enclosure are future work; see [`documentation/future_roadmap.md`](documentation/future_roadmap.md) and [`enclosure/README.md`](enclosure/README.md).

## Contributing

Bug reports, documentation improvements and tested feature contributions are welcome. Read [`CONTRIBUTING.md`](CONTRIBUTING.md) before opening an issue or pull request.

## License

Project source is offered under the MIT License. U8g2 is a separate third-party library and remains subject to its own license and notices.
