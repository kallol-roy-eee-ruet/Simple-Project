# Known Issues and Limitations

This page is a status register, not a troubleshooting manual. For symptom-by-symptom repair steps, see [`troubleshooting.md`](troubleshooting.md).

## Open / not-yet-completed items

| ID | Item | Current status | Next action |
|---|---|---|---|
| KI-01 | Exact Arduino IDE, ESP32 core and U8g2 versions from the original prototype were not recorded | Open | Record actual installed versions in `development_environment.md` before a tagged release |
| KI-02 | Modular firmware is a refactor of the integrated single-file baseline | Needs hardware regression | Compile and run all 15 mood/effect tests using the modular sketch |
| KI-03 | Mood-specific screenshots are not yet in the repository | Open | Capture and add the 15 files listed in `media/moods/README.md` |
| KI-04 | Full-cycle GIF / short video is not yet added | Open | Record the actual device and add it to `media/demo/` |
| KI-05 | Circuit diagram describes prototype wiring, not a PCB-ready schematic | Open | Produce a complete schematic with selected footprints and power details |
| KI-06 | Custom PCB and final 3D enclosure are not yet designed | Planned | Complete hardware measurements, schematic, PCB and enclosure CAD |
| KI-07 | Long-duration reliability evidence is not yet documented | Open | Run and record a 10-minute or longer stability test |

## Confirmed prototype facts

- The project owner reports all 15 moods and their visual effects were tested on the ESP32 breadboard prototype.
- The OLED I2C scanner reported address `0x3C`.
- The documented button wiring is GPIO 23 to GND with `INPUT_PULLUP`.
- The project is currently an offline, monochrome OLED desktop prototype.

Update this register whenever an open item is completed. Do not mark a firmware version as hardware-validated until it has been compiled and exercised on the target board/display.
