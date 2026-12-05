# Development Environment and Version Record

> Important: exact versions from the original prototype were not captured in the supplied project notes. Do not publish guessed version numbers as tested versions. Fill the table from the actual computer used to compile the release firmware.

## Version record

| Tool / package | Version used for the hardware-tested build | How to find it |
|---|---|---|
| Arduino IDE | **NOT RECORDED — fill before release** | Arduino IDE → Help → About |
| ESP32 board package (`esp32` by Espressif Systems) | **NOT RECORDED — fill before release** | Tools → Board → Boards Manager → search `esp32`; read Installed version |
| U8g2 library by olikraus | **NOT RECORDED — fill before release** | Sketch → Include Library → Manage Libraries → search `U8g2`; read Installed version |
| Selected board | DOIT ESP32 DEVKIT V1 | Tools → Board |
| ESP32 Arduino FQBN used in CI | `esp32:esp32:esp32` (generic ESP32 target) | CI workflow |
| OLED controller | SH1106 | OLED module marking / seller datasheet |
| OLED resolution | 128 × 64 | Module specification |
| OLED I2C address | `0x3C` | I2C scanner result reported during prototype bring-up |

## Record versions before publishing a release

1. Open Arduino IDE and select **Help → About**. Copy the IDE version.
2. Open **Tools → Board → Boards Manager**. Search for `esp32` and record the installed version for **esp32 by Espressif Systems**.
3. Open **Sketch → Include Library → Manage Libraries**. Search for `U8g2` by olikraus and record its installed version.
4. Record the date, board label, OLED module label, and whether the complete firmware compiled and ran on hardware.
5. Update this file and the README version table.

## Reproducibility recommendation

After the versions are confirmed, pin the ESP32 core and U8g2 library versions in the CI workflow instead of relying on latest releases. Update the pins deliberately and rerun the hardware smoke test before changing the documented tested environment.
