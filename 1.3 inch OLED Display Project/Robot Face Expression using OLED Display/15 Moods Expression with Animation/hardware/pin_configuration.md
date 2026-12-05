# Hardware Pin Configuration

## Prototype wiring

| Device pin | ESP32 DevKit V1 pin | Purpose |
|---|---|---|
| OLED GND | GND | Common ground |
| OLED VCC | 3V3 | OLED supply (for the documented module) |
| OLED SCL | GPIO 22 | I2C clock |
| OLED SDA | GPIO 21 | I2C data |
| Button terminal 1 | GPIO 23 | Active-low digital input |
| Button terminal 2 | GND | Button return |

The firmware configures the button as `INPUT_PULLUP`. A released button reads HIGH; a pressed button reads LOW. No external pull-up resistor is required for this wiring.

## I2C settings

- Controller: SH1106, 128 × 64 pixels
- Interface: I2C
- Detected 7-bit address: `0x3C`
- SDA: GPIO 21
- SCL: GPIO 22

The U8g2 API expects the I2C address in its shifted form, so the firmware calls `setI2CAddress(0x3C * 2)`.

## Power and wiring cautions

- Power the OLED from 3.3 V as used in this prototype. Verify the exact breakout-board datasheet before changing the supply voltage.
- Share GND between the ESP32, OLED, and button circuit.
- The OLED connector pin order differs between modules. Follow the labels printed on the actual board; do not infer pin order from a product photo.
- For a four-leg tactile switch, the two legs on one side are commonly internally connected. Place the switch across the breadboard center trench and use opposite sides.
- Disconnect USB power before changing wiring.

See [`circuit_diagram.png`](circuit_diagram.png) for the prototype connection diagram.
