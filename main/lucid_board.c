#include "lucid_board.h"
#include "lucid_config.h"
#include "lucid_cc1101.h"
#include "driver/i2c.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "esp_log.h"
#include <string.h>
static const char *TAG="lucid_board";
static esp_err_t i2c_init(void){i2c_config_t c={.mode=I2C_MODE_MASTER,.sda_io_num=PIN_I2C_SDA,.scl_io_num=PIN_I2C_SCL,.sda_pullup_en=GPIO_PULLUP_ENABLE,.scl_pullup_en=GPIO_PULLUP_ENABLE,.master.clk_speed=LUCID_I2C_FREQ_HZ,.clk_flags=0};esp_err_t e=i2c_param_config(LUCID_I2C_PORT,&c);if(e!=ESP_OK)return e;e=i2c_driver_install(LUCID_I2C_PORT,I2C_MODE_MASTER,0,0,0);return e==ESP_ERR_INVALID_STATE?ESP_OK:e;}
static void inputs_init(void){const gpio_num_t p[]={PIN_BTN_UP,PIN_BTN_DOWN,PIN_BTN_LEFT,PIN_BTN_RIGHT,PIN_BTN_OK,PIN_BTN_BACK};uint64_t mask=0;for(unsigned i=0;i<sizeof(p)/sizeof(p[0]);i++)mask|=1ULL<<p[i];gpio_config_t c={.pin_bit_mask=mask,.mode=GPIO_MODE_INPUT,.pull_up_en=GPIO_PULLUP_ENABLE,.pull_down_en=GPIO_PULLDOWN_DISABLE,.intr_type=GPIO_INTR_DISABLE};ESP_ERROR_CHECK(gpio_config(&c));}
esp_err_t lucid_board_init(lucid_hw_status_t*s){if(!s)return ESP_ERR_INVALID_ARG;memset(s,0,sizeof(*s));esp_err_t e=i2c_init();if(e!=ESP_OK)return e;inputs_init();s->cc1101=(lucid_cc1101_init()==ESP_OK);s->oled=(i2c_master_write_to_device(LUCID_I2C_PORT,LUCID_OLED_ADDR,NULL,0,80/portTICK_PERIOD_MS)==ESP_OK);s->pn532_bus=(i2c_master_write_to_device(LUCID_I2C_PORT,LUCID_PN532_ADDR,NULL,0,80/portTICK_PERIOD_MS)==ESP_OK);s->ir=true;ESP_LOGI(TAG,"OLED=%d CC1101=%d PN532 bus=%d",s->oled,s->cc1101,s->pn532_bus);return ESP_OK;}
bool lucid_button_pressed(gpio_num_t p){return gpio_get_level(p)==0;}
