# LUCID-01 OS

A custom ESP32-S3 handheld multitool OS with a Flipper-inspired monochrome UI. Built with ESP-IDF and FreeRTOS; this is embedded firmware, not Linux.

**Status: v0.2.0-dev.** The repository includes an initial OLED menu, CC1101 SPI reset/version probe, IR RMT transmit primitive, common raw .ir parser, NVS brightness settings API, SPI microSD mount attempt, passive Wi-Fi AP scan, passive BLE scan, and an initial PN532 command/Type-A UID inventory implementation. These are development features and have not yet been validated on physical hardware. See docs/FEATURES.md for the exact feature matrix.

## Hardware target
- ESP32-S3 N16R8 development board
- 1.3-inch 128x64 SH1106 OLED
- CC1101 sub-GHz transceiver (regional module/frequency selection matters)
- PN532 NFC module in I2C mode (initial firmware query and Type-A UID inventory)
- IR receiver + transistor-driven IR LED
- microSD SPI module
- Six active-low buttons

See hardware/BOM.md and hardware/PINOUT.md. The $50 target is an estimate; shipping and component variations may exceed it.

## Build
Install Espressif ESP-IDF 5.2.3 or newer. From the repository root in an ESP-IDF terminal:

```bash
idf.py set-target esp32s3
idf.py build
idf.py -p COMx flash monitor
```

The GitHub Actions workflow attempts a clean ESP-IDF build on pushes and pull requests. A green workflow is required before calling a release hardware-ready.

## Compatibility
The project targets practical file-level compatibility with Flipper .ir and .sub formats where protocol/hardware support exists. The current .ir parser handles a limited raw-signal subset; .sub is not yet implemented beyond file-extension recognition. Rolling-code remotes, encrypted credentials, proprietary protocols and hardware-specific features are not guaranteed.

## Safety
Use only on devices and tags you own or are authorized to test. LUCID does not implement jamming, deauthentication, credential theft or access-control bypass. Do not transmit on restricted frequencies or exceed local power/duty-cycle limits. Start hardware bring-up over USB, and use a protected battery with a correctly rated charger/regulator.

## License
MIT.
