# Architecture

LUCID-01 is an ESP-IDF application on FreeRTOS, not a Linux distribution.

- Runtime: ESP-IDF bootloader, FreeRTOS, NVS and partition table.
- HAL: GPIO, I2C, SPI, RMT, SDSPI, Wi-Fi and BLE.
- Services: settings, storage, hardware discovery, logging and format parsers.
- Apps: Sub-GHz Lab, IR Studio, NFC Studio, Wi-Fi Tools, Bluetooth, Files, Settings and System Info.
- UI: 128x64 monochrome display and six-button navigation.

Design rules: optional hardware must not crash boot; blocking scans belong in worker tasks; parsers are bounded and never execute imported data; Flipper compatibility is file/protocol-specific; RF operation must obey local laws and only be used on authorized devices.
