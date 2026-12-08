# LUCID-01

Custom ESP32-S3 handheld multitool firmware and operating environment.

> **Development status:** early-stage firmware. This repository is the source of truth. Hardware-dependent features are being implemented incrementally and must be validated on the target board before being described as working.

## Target
- ESP32-S3 N16R8 (16 MB flash, 8 MB PSRAM)
- 1.3-inch 128x64 SH1106 OLED
- CC1101 sub-GHz transceiver
- PN532 NFC reader
- IR receiver and transistor-driven IR LED
- microSD storage
- Six-button navigation

## Build
Install ESP-IDF 5.2 or newer and run:

```sh
idf.py set-target esp32s3
idf.py build
idf.py flash monitor
```

See `docs/` and `hardware/` for architecture and wiring. Verify all GPIO assignments against your exact development board before connecting modules. Initial testing should use USB power.

## Compatibility
LUCID aims to import/export documented Flipper-compatible `.ir` and `.sub` file formats for supported protocols. This does not imply compatibility with every Flipper feature, rolling-code remote, encrypted credential, or proprietary protocol. Only test equipment you own or are authorized to assess.

## License
MIT
