# Bill of Materials (BOM)

## Working breadboard prototype

| No. | Component | Qty. | Specification / role | Status |
|---:|---|---:|---|---|
| 1 | ESP32 DevKit V1 | 1 | DOIT ESP32 DEVKIT V1 used in the prototype | In use |
| 2 | OLED display | 1 | 1.3-inch, SH1106, 128 × 64, I2C; address `0x3C` detected | In use |
| 3 | Momentary push button | 1 | Normally-open tactile switch | In use |
| 4 | Breadboard | 1 | Temporary prototyping | In use |
| 5 | Jumper wires | As required | Power, ground, I2C and button signals | In use |
| 6 | USB data cable | 1 | Programming and ESP32 power | In use |

## Planned for permanent build

| Component | Purpose | Status |
|---|---|---|
| Custom PCB or perfboard | Replace temporary breadboard wiring | Planned |
| 3D-printed enclosure | Protect and present the device | Planned |
| Standoffs and screws | Secure board and display | Planned |
| Panel-mount USB extension | External power access | Planned |

## Compatibility checklist

Before replacing the OLED, check the module's actual documentation and confirm: 1.3-inch diagonal, 128 × 64 resolution, SH1106 controller, I2C interface, and compatible 3.3 V supply. A different OLED controller may need a different U8g2 constructor.

The prototype button uses the ESP32 internal pull-up; an external pull-up resistor is not required for the documented connection.
