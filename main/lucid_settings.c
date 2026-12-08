#include "lucid_settings.h"
#include "nvs.h"
static uint8_t s_brightness=80;
esp_err_t lucid_settings_init(void){nvs_handle_t h;esp_err_t e=nvs_open("lucid",NVS_READONLY,&h);if(e!=ESP_OK)return e;uint8_t v=80;e=nvs_get_u8(h,"bright",&v);nvs_close(h);if(e==ESP_OK)s_brightness=v;return e;}
uint8_t lucid_settings_get_brightness(void){return s_brightness;}
esp_err_t lucid_settings_set_brightness(uint8_t v){if(v<5||v>100)return ESP_ERR_INVALID_ARG;nvs_handle_t h;esp_err_t e=nvs_open("lucid",NVS_READWRITE,&h);if(e!=ESP_OK)return e;e=nvs_set_u8(h,"bright",v);if(e==ESP_OK)e=nvs_commit(h);nvs_close(h);if(e==ESP_OK)s_brightness=v;return e;}
