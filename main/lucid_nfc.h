#pragma once
#include "esp_err.h"
#include <stddef.h>
#include <stdint.h>
esp_err_t lucid_nfc_init(void);
esp_err_t lucid_nfc_scan_uid(uint8_t *uid,size_t *uid_len);
