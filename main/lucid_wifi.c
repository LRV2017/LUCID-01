#include "lucid_wifi.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_log.h"
#include <stdbool.h>
static const char*TAG="lucid_wifi";static bool s_init=false;
esp_err_t lucid_wifi_scan(void){if(!s_init){esp_err_t e=esp_netif_init();if(e!=ESP_OK&&e!=ESP_ERR_INVALID_STATE)return e;e=esp_event_loop_create_default();if(e!=ESP_OK&&e!=ESP_ERR_INVALID_STATE)return e;if(!esp_netif_create_default_wifi_sta())return ESP_FAIL;wifi_init_config_t cfg=WIFI_INIT_CONFIG_DEFAULT();e=esp_wifi_init(&cfg);if(e!=ESP_OK)return e;e=esp_wifi_set_mode(WIFI_MODE_STA);if(e!=ESP_OK)return e;e=esp_wifi_start();if(e!=ESP_OK)return e;s_init=true;}esp_err_t e=esp_wifi_scan_start(NULL,true);if(e!=ESP_OK)return e;uint16_t n=0;e=esp_wifi_scan_get_ap_num(&n);if(e!=ESP_OK)return e;if(n>20)n=20;wifi_ap_record_t rec[20];e=esp_wifi_scan_get_ap_records(&n,rec);if(e!=ESP_OK)return e;ESP_LOGI(TAG,"Visible APs: %u",n);for(int i=0;i<n;i++)ESP_LOGI(TAG,"%d dBm ch%u auth=%u %s",rec[i].rssi,rec[i].primary,rec[i].authmode,rec[i].ssid);return ESP_OK;}
