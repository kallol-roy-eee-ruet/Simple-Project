# Troubleshooting

## Common troubleshooting

| Symptom | Likely cause | What to check |
|---|---|---|
| OLED not found by I2C scanner | Wiring, power, wrong pins, or display interface | Check VCC/GND, SDA GPIO21, SCL GPIO22, and module labels; scan again |
| I2C address is `0x3D` instead of `0x3C` | Module uses a different address strap | Update `OLED_I2C_ADDRESS` in `config.h` to `0x3D`, then rebuild |
| Display is blank or graphics are corrupted | Wrong U8g2 constructor / controller / resolution | Confirm SH1106 128×64 I2C; check actual module specification |
| `U8g2lib.h: No such file` | U8g2 not installed | Install **U8g2 by olikraus** in Library Manager |
| `Wire.h: No such file` | ESP32 platform installation is incomplete or wrong board platform selected | Reinstall/update ESP32 board package and confirm board selection; Wire is provided by the framework |
| Button does not change mood | Wrong terminal placement or wrong GPIO | One button side to GPIO23, opposite side to GND; verify it spans the breadboard trench |
| One press skips multiple moods | Switch bouncing or wiring issue | Confirm `INPUT_PULLUP`, normally-open wiring and 40 ms debounce; inspect the switch orientation |
| Upload fails / port busy | Wrong COM port, cable, or another serial tool has the port open | Select the correct port, use a data cable, close Serial Monitor before upload |
| Some effects clip at screen edges | OLED module / drawing coordinates differ | Capture a photo and tune pixel coordinates in `robot_face.cpp` |
| Display flickers during effects | Too many redraws or weak USB supply / wiring | Check power and ground; review animation redraw timing |

For the current project limitations and outstanding work items, see [`known_issues.md`](known_issues.md).

## When opening a bug report

Include: board variant, OLED controller/resolution/address, Arduino IDE version, ESP32 core version, U8g2 version, steps to reproduce, expected result, actual result, Serial Monitor output, and a clear OLED/hardware photo. Remove Wi-Fi passwords or other secrets from logs before posting.
