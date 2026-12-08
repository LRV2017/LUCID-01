#include "lucid_storage.h"
#include "lucid_config.h"
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "driver/sdspi_host.h"
#include "esp_log.h"
#include <stdio.h>
static const char *TAG="lucid_storage";static bool s_ready=false;
bool lucid_storage_is_ready(void){return s_ready;}
esp_err_t lucid_storage_init(void){sdmmc_host_t host=SDSPI_HOST_DEFAULT();host.slot=LUCID_SPI_HOST;sdspi_device_config_t slot=SDSPI_DEVICE_CONFIG_DEFAULT();slot.gpio_cs=PIN_SD_CS;slot.host_id=LUCID_SPI_HOST;esp_vfs_fat_sdmmc_mount_config_t cfg={.format_if_mount_failed=false,.max_files=8,.allocation_unit_size=16*1024};sdmmc_card_t *card=NULL;esp_err_t e=esp_vfs_fat_sdspi_mount(LUCID_SD_MOUNT_POINT,&host,&slot,&cfg,&card);if(e==ESP_OK){s_ready=true;sdmmc_card_print_info(stdout,card);ESP_LOGI(TAG,"microSD mounted");}else ESP_LOGW(TAG,"microSD unavailable: %s",esp_err_to_name(e));return e;}
