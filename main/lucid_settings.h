#pragma once
#include "esp_err.h"
#include <stdint.h>
esp_err_t lucid_settings_init(void);
uint8_t lucid_settings_get_brightness(void);
esp_err_t lucid_settings_set_brightness(uint8_t value);
