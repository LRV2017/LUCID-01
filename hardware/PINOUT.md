# Baseline pin map

| Signal | GPIO |
|---|---:|
| I2C SDA / SCL | 8 / 9 |
| SPI MOSI / MISO / SCK | 11 / 13 / 12 |
| CC1101 CS / GDO0 | 10 / 6 |
| microSD CS | 14 |
| IR TX / RX | 2 / 1 |
| Up / Down | 15 / 16 |
| Left / Right | 17 / 18 |
| OK / Back | 4 / 5 |
| Buzzer | 21 |

Buttons are active-low to GND with internal pull-ups. Share grounds. CC1101 and SD share SPI lines but have separate CS pins. Verify exact board revision and module logic levels before wiring. PN532 must be in I2C mode. Drive the IR LED through a transistor, never directly from a GPIO. Prototype using USB power.
