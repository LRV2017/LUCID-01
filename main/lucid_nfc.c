#include "lucid_nfc.h"
#include "lucid_config.h"
#include "driver/i2c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include <string.h>
#define PN532_ADDR LUCID_PN532_ADDR
static const char *TAG="lucid_nfc";
static bool s_ready=false;
static esp_err_t wait_ready(void){
 for(int i=0;i<80;i++){uint8_t v=0;esp_err_t e=i2c_master_read_from_device(LUCID_I2C_PORT,PN532_ADDR,&v,1,pdMS_TO_TICKS(80));if(e==ESP_OK&&(v&1))return ESP_OK;vTaskDelay(pdMS_TO_TICKS(10));}
 return ESP_ERR_TIMEOUT;
}
static esp_err_t command(uint8_t cmd,const uint8_t *args,size_t n,uint8_t *reply,size_t cap,size_t *reply_len){
 if(n>48||cap<8)return ESP_ERR_INVALID_SIZE;
 uint8_t f[64];size_t body=n+2;f[0]=0;f[1]=0;f[2]=0xFF;f[3]=(uint8_t)body;f[4]=(uint8_t)(0-body);f[5]=0xD4;f[6]=cmd;uint8_t sum=(uint8_t)(0xD4+cmd);
 for(size_t i=0;i<n;i++){f[7+i]=args[i];sum=(uint8_t)(sum+args[i]);}f[7+n]=(uint8_t)(0-sum);f[8+n]=0;
 esp_err_t e=i2c_master_write_to_device(LUCID_I2C_PORT,PN532_ADDR,f,n+9,pdMS_TO_TICKS(300));if(e!=ESP_OK)return e;
 e=wait_ready();if(e!=ESP_OK)return e;
 uint8_t ack[7]={0};e=i2c_master_read_from_device(LUCID_I2C_PORT,PN532_ADDR,ack,sizeof(ack),pdMS_TO_TICKS(300));if(e!=ESP_OK)return e;
 static const uint8_t expected[7]={0x01,0x00,0x00,0xFF,0x00,0xFF,0x00};
 if(memcmp(ack,expected,sizeof(expected))!=0)return ESP_ERR_INVALID_RESPONSE;
 e=wait_ready();if(e!=ESP_OK)return e;
 uint8_t r[64]={0};size_t want=cap+8;if(want>sizeof(r))want=sizeof(r);
 e=i2c_master_read_from_device(LUCID_I2C_PORT,PN532_ADDR,r,want,pdMS_TO_TICKS(400));if(e!=ESP_OK)return e;
 if(r[0]!=0x01||r[1]!=0x00||r[2]!=0x00||r[3]!=0xFF||r[6]!=0xD5||r[7]!=(uint8_t)(cmd+1))return ESP_ERR_INVALID_RESPONSE;
 size_t len=r[4];if(len<2||len>cap+2)return ESP_ERR_INVALID_SIZE;
 size_t data_len=len-2;if(reply&&data_len)memcpy(reply,&r[8],data_len);if(reply_len)*reply_len=data_len;return ESP_OK;
}
esp_err_t lucid_nfc_init(void){
 uint8_t fw[8]={0};size_t n=0;esp_err_t e=command(0x02,NULL,0,fw,sizeof(fw),&n);
 if(e!=ESP_OK){ESP_LOGW(TAG,"PN532 firmware query failed: %s",esp_err_to_name(e));return e;}
 if(n<4)return ESP_ERR_INVALID_RESPONSE;
 ESP_LOGI(TAG,"PN532 firmware %u.%u",fw[1],fw[2]);
 const uint8_t sam[]={0x01,0x14,0x01};e=command(0x14,sam,sizeof(sam),NULL,8,NULL);
 if(e==ESP_OK)s_ready=true;return e;
}
esp_err_t lucid_nfc_scan_uid(uint8_t *uid,size_t *uid_len){
 if(!s_ready||!uid||!uid_len||*uid_len<4)return ESP_ERR_INVALID_ARG;
 const uint8_t args[]={0x01,0x00};uint8_t r[32]={0};size_t n=0;
 esp_err_t e=command(0x4A,args,sizeof(args),r,sizeof(r),&n);if(e!=ESP_OK)return e;
 if(n<6||r[0]==0)return ESP_ERR_NOT_FOUND;
 size_t ulen=r[5];if(ulen==0||ulen>10||n<6+ulen||*uid_len<ulen)return ESP_ERR_INVALID_SIZE;
 memcpy(uid,&r[6],ulen);*uid_len=ulen;return ESP_OK;
}
