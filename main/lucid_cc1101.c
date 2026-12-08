#include "lucid_cc1101.h"
#include "lucid_config.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define CC_READ_BURST 0xC0
#define CC_SRES 0x30
#define CC_PARTNUM 0x30
#define CC_VERSION 0x31
static const char*TAG="cc1101";static spi_device_handle_t dev;
static esp_err_t xfer(const uint8_t*tx,uint8_t*rx,size_t n){spi_transaction_t t={.length=n*8,.tx_buffer=tx,.rx_buffer=rx};return spi_device_transmit(dev,&t);}
static esp_err_t status(uint8_t a,uint8_t*v){uint8_t tx[2]={(uint8_t)(a|CC_READ_BURST),0},rx[2]={0};esp_err_t e=xfer(tx,rx,2);if(e==ESP_OK)*v=rx[1];return e;}
esp_err_t lucid_cc1101_read_partnum(uint8_t*v){return v?status(CC_PARTNUM,v):ESP_ERR_INVALID_ARG;}
esp_err_t lucid_cc1101_read_version(uint8_t*v){return v?status(CC_VERSION,v):ESP_ERR_INVALID_ARG;}
esp_err_t lucid_cc1101_init(void){spi_bus_config_t b={.mosi_io_num=PIN_SPI_MOSI,.miso_io_num=PIN_SPI_MISO,.sclk_io_num=PIN_SPI_SCK,.quadwp_io_num=-1,.quadhd_io_num=-1,.max_transfer_sz=128};esp_err_t e=spi_bus_initialize(LUCID_SPI_HOST,&b,SPI_DMA_CH_AUTO);if(e!=ESP_OK&&e!=ESP_ERR_INVALID_STATE)return e;spi_device_interface_config_t c={.clock_speed_hz=1000000,.mode=0,.spics_io_num=PIN_CC1101_CS,.queue_size=1,.cs_ena_pretrans=2,.cs_ena_posttrans=2};e=spi_bus_add_device(LUCID_SPI_HOST,&c,&dev);if(e!=ESP_OK)return e;vTaskDelay(pdMS_TO_TICKS(5));uint8_t cmd=CC_SRES;e=xfer(&cmd,NULL,1);if(e==ESP_OK){vTaskDelay(pdMS_TO_TICKS(5));uint8_t ver=0;e=lucid_cc1101_read_version(&ver);if(e==ESP_OK)ESP_LOGI(TAG,"CC1101 version=0x%02X",ver);}return e;}
