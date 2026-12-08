#pragma once
#include <stdbool.h>
#include "esp_err.h"
#include "driver/gpio.h"
typedef struct { bool oled, cc1101, pn532_bus, sd_card, ir; } lucid_hw_status_t;
esp_err_t lucid_board_init(lucid_hw_status_t *status);
bool lucid_button_pressed(gpio_num_t pin);
