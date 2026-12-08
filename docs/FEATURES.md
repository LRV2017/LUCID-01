# Feature matrix

This is an honest implementation status list; a menu entry does not mean the feature is complete.

| Feature | Status | Detail |
|---|---|---|
| OLED menu | Initial implementation | SH1106-compatible 128x64 renderer and six-button navigation. |
| NVS settings | Initial implementation | Brightness persistence API; UI binding remains. |
| CC1101 | Basic SPI probe | Reset/version probe only; no full radio receive/decode/transmit workflow. |
| IR | RMT transmit primitive | Raw duration transmission; capture/receive and full remote manager remain. |
| Flipper .ir | Partial parser | Common raw frequency/data subset only. |
| Flipper .sub | Not implemented | Extension recognition only. |
| PN532 NFC | Initial implementation | PN532 firmware query, SAM setup and ISO14443-A passive UID inventory. Not a secure-card emulator or access-control bypass. |
| microSD | Mount attempt | SDSPI/FAT mount; needs physical validation with shared SPI bus. |
| Wi-Fi | Passive AP scan | Reports visible beaconed APs; no deauth, jamming or credential attacks. |
| BLE | Passive scan | Reports advertising devices; no pairing bypass or impersonation. |
| USB HID | Planned | Native USB/TinyUSB application still required. |
| App/plugin system | Planned | Registry and bounded script runtime remain future work. |

## Next work
1. Move Wi-Fi/BLE scans into worker tasks and render scan results on screen.
2. Complete IR receive, decode and .ir import/export.
3. Test PN532 framing against supported hardware and add safe tag technology metadata.
4. Implement CC1101 frequency configuration and receive-first capture under regional limits.
5. Implement .sub parser and supported protocol decoders.
6. Add SD browser, app registry, safe script runtime and USB HID confirmation screen.
7. Validate on the exact ESP32-S3 N16R8 board and module revisions.
