idf_component_register(
 SRCS "app_main.c" "lucid_ui.c" "lucid_board.c" "lucid_cc1101.c" "lucid_ir.c" "lucid_storage.c" "lucid_formats.c" "lucid_settings.c" "lucid_wifi.c" "lucid_ble.c" "lucid_nfc.c"
 INCLUDE_DIRS "."
 REQUIRES driver nvs_flash esp_timer esp_wifi esp_event esp_netif bt sdmmc fatfs
)
