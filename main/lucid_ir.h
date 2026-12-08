#pragma once
#include "esp_err.h"
#include <stddef.h>
#include <stdint.h>
esp_err_t lucid_ir_init(void);
esp_err_t lucid_ir_send_raw(const uint16_t *durations_us,size_t count,uint32_t carrier_hz);
