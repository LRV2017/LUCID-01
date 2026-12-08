#pragma once
#include "esp_err.h"
#include <stdbool.h>
esp_err_t lucid_storage_init(void);
bool lucid_storage_is_ready(void);
