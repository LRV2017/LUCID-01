#include "lucid_ir.h"
#include "lucid_config.h"
#include "driver/rmt.h"
#include <stdbool.h>
#include <stdlib.h>
#define IR_RMT_CHANNEL RMT_CHANNEL_0
static bool s_ready=false;
esp_err_t lucid_ir_init(void){rmt_config_t tx={.rmt_mode=RMT_MODE_TX,.channel=IR_RMT_CHANNEL,.gpio_num=PIN_IR_TX,.clk_div=80,.mem_block_num=1,.tx_config={.loop_en=false,.carrier_en=true,.carrier_freq_hz=38000,.carrier_duty_percent=33,.carrier_level=RMT_CARRIER_LEVEL_HIGH,.idle_level=RMT_IDLE_LEVEL_LOW,.idle_output_en=true}};esp_err_t e=rmt_config(&tx);if(e==ESP_OK)e=rmt_driver_install(IR_RMT_CHANNEL,0,0);if(e==ESP_OK)s_ready=true;return e;}
esp_err_t lucid_ir_send_raw(const uint16_t*d,size_t n,uint32_t hz){if(!s_ready||!d||n==0||n>512||hz<20000||hz>60000)return ESP_ERR_INVALID_ARG;size_t count=(n+1)/2;rmt_item32_t*items=calloc(count,sizeof(*items));if(!items)return ESP_ERR_NO_MEM;for(size_t i=0;i<n;i++){if(!d[i]||d[i]>32767){free(items);return ESP_ERR_INVALID_ARG;}rmt_item32_t*it=&items[i/2];if((i&1)==0){it->level0=1;it->duration0=d[i];}else{it->level1=0;it->duration1=d[i];}}uint32_t period=1000000U/hz;uint16_t hi=(uint16_t)((period*33U)/100U);uint16_t lo=(uint16_t)(period-hi);esp_err_t e=rmt_set_tx_carrier(IR_RMT_CHANNEL,true,hi,lo,RMT_CARRIER_LEVEL_HIGH);if(e==ESP_OK)e=rmt_write_items(IR_RMT_CHANNEL,items,count,true);free(items);return e;}
