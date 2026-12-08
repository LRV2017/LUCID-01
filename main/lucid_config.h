#pragma once
#include "driver/gpio.h"
#include "driver/i2c.h"
#include "driver/spi_master.h"
#define LUCID_VERSION "0.2.0-dev"
#define LUCID_DEVICE_NAME "LUCID-01"
#define LUCID_SCREEN_WIDTH 128
#define LUCID_SCREEN_HEIGHT 64
/* Baseline ESP32-S3 DevKitC-1 N16R8 map. Verify the exact board revision. */
#define PIN_I2C_SDA GPIO_NUM_8
#define PIN_I2C_SCL GPIO_NUM_9
#define PIN_CC1101_CS GPIO_NUM_10
#define PIN_CC1101_GDO0 GPIO_NUM_6
#define PIN_SPI_MOSI GPIO_NUM_11
#define PIN_SPI_MISO GPIO_NUM_13
#define PIN_SPI_SCK GPIO_NUM_12
#define PIN_SD_CS GPIO_NUM_14
#define PIN_IR_RX GPIO_NUM_1
#define PIN_IR_TX GPIO_NUM_2
#define PIN_BTN_UP GPIO_NUM_15
#define PIN_BTN_DOWN GPIO_NUM_16
#define PIN_BTN_LEFT GPIO_NUM_17
#define PIN_BTN_RIGHT GPIO_NUM_18
#define PIN_BTN_OK GPIO_NUM_4
#define PIN_BTN_BACK GPIO_NUM_5
#define PIN_BUZZER GPIO_NUM_21
#define LUCID_I2C_PORT I2C_NUM_0
#define LUCID_I2C_FREQ_HZ 400000
#define LUCID_SPI_HOST SPI2_HOST
#define LUCID_OLED_ADDR 0x3C
#define LUCID_PN532_ADDR 0x24
#define LUCID_SD_MOUNT_POINT "/sd"
