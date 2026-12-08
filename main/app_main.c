#include "lucid_config.h"
#include "lucid_board.h"
#include "lucid_ui.h"
#include "lucid_ir.h"
#include "lucid_storage.h"
#include "lucid_settings.h"
#include "lucid_wifi.h"
#include "lucid_ble.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
static const char*TAG="LUCID-01";
static void wait_release(gpio_num_t p){while(lucid_button_pressed(p))vTaskDelay(pdMS_TO_TICKS(20));vTaskDelay(pdMS_TO_TICKS(90));}
void app_main(void){esp_err_t n=nvs_flash_init();if(n==ESP_ERR_NVS_NO_FREE_PAGES||n==ESP_ERR_NVS_NEW_VERSION_FOUND){ESP_ERROR_CHECK(nvs_flash_erase());ESP_ERROR_CHECK(nvs_flash_init());}(void)lucid_settings_init();lucid_hw_status_t hw={0};ESP_ERROR_CHECK(lucid_board_init(&hw));lucid_ui_init();(void)lucid_ir_init();(void)lucid_storage_init();const char*items[]={"SUB-GHZ LAB","IR STUDIO","NFC STUDIO","WIFI TOOLS","BLUETOOTH","FILES","SETTINGS","SYSTEM INFO"};unsigned sel=0;bool detail=false;ESP_LOGI(TAG,"LUCID OS %s ready",LUCID_VERSION);while(1){lucid_ui_render(&hw,sel,detail);if(lucid_button_pressed(PIN_BTN_BACK)){detail=false;wait_release(PIN_BTN_BACK);}else if(lucid_button_pressed(PIN_BTN_UP)){sel=(sel+7)%8;wait_release(PIN_BTN_UP);}else if(lucid_button_pressed(PIN_BTN_DOWN)){sel=(sel+1)%8;wait_release(PIN_BTN_DOWN);}else if(lucid_button_pressed(PIN_BTN_OK)){wait_release(PIN_BTN_OK);detail=true;switch(sel){case 3:ESP_LOGI(TAG,"Wi-Fi scan");(void)lucid_wifi_scan();break;case 4:ESP_LOGI(TAG,"BLE scan");(void)lucid_ble_scan_start(8);break;default:ESP_LOGI(TAG,"App selected: %s; see feature matrix",items[sel]);break;}}vTaskDelay(pdMS_TO_TICKS(30));}}
