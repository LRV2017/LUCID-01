#pragma once
#include "esp_err.h"
#include <stdint.h>
esp_err_t lucid_cc1101_init(void);
esp_err_t lucid_cc1101_read_partnum(uint8_t *value);
esp_err_t lucid_cc1101_read_version(uint8_t *value);
