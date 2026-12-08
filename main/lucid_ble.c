#include "lucid_ble.h"
#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_gap_ble_api.h"
#include "esp_log.h"
#include <stdbool.h>
#include <string.h>
static const char*TAG="lucid_ble";static bool s_ready=false;
static void gap_cb(esp_gap_ble_cb_event_t event,esp_ble_gap_cb_param_t*p){if(event==ESP_GAP_BLE_SCAN_RESULT_EVT&&p->scan_rst.search_evt==ESP_GAP_SEARCH_INQ_RES_EVT){char name[32]={0};uint8_t len=0;uint8_t*d=esp_ble_resolve_adv_data(p->scan_rst.ble_adv,ESP_BLE_AD_TYPE_NAME_CMPL,&len);if(d&&len){if(len>31)len=31;memcpy(name,d,len);}ESP_LOGI(TAG,"RSSI %d addr %02X:%02X:%02X:%02X:%02X:%02X name=%s",p->scan_rst.rssi,p->scan_rst.bda[0],p->scan_rst.bda[1],p->scan_rst.bda[2],p->scan_rst.bda[3],p->scan_rst.bda[4],p->scan_rst.bda[5],name);}else if(event==ESP_GAP_BLE_SCAN_STOP_COMPLETE_EVT)ESP_LOGI(TAG,"BLE scan complete");}
esp_err_t lucid_ble_scan_start(uint32_t seconds){if(!seconds||seconds>60)return ESP_ERR_INVALID_ARG;if(!s_ready){esp_bt_controller_config_t c=BT_CONTROLLER_INIT_CONFIG_DEFAULT();esp_err_t e=esp_bt_controller_init(&c);if(e!=ESP_OK)return e;e=esp_bt_controller_enable(ESP_BT_MODE_BLE);if(e!=ESP_OK)return e;e=esp_bluedroid_init();if(e!=ESP_OK)return e;e=esp_bluedroid_enable();if(e!=ESP_OK)return e;e=esp_ble_gap_register_callback(gap_cb);if(e!=ESP_OK)return e;s_ready=true;}esp_ble_scan_params_t p={.scan_type=BLE_SCAN_TYPE_PASSIVE,.own_addr_type=BLE_ADDR_TYPE_PUBLIC,.scan_filter_policy=BLE_SCAN_FILTER_ALLOW_ALL,.scan_interval=0x50,.scan_window=0x30,.scan_duplicate=BLE_SCAN_DUPLICATE_DISABLE};esp_err_t e=esp_ble_gap_set_scan_params(&p);if(e==ESP_OK)e=esp_ble_gap_start_scanning(seconds);return e;}
