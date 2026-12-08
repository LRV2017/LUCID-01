#include "lucid_formats.h"
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <ctype.h>
static bool ends(const char*s,const char*x){if(!s||!x)return false;size_t a=strlen(s),b=strlen(x);return a>=b&&strcasecmp(s+a-b,x)==0;}
bool lucid_format_is_ir(const char*p){return ends(p,".ir");}
bool lucid_format_is_sub(const char*p){return ends(p,".sub");}
bool lucid_ir_parse_raw(const char*text,lucid_ir_record_t*out){if(!text||!out)return false;memset(out,0,sizeof(*out));const char*p=strstr(text,"frequency:");if(p){p+=10;while(isspace((unsigned char)*p))p++;char*end=NULL;unsigned long f=strtoul(p,&end,10);if(end!=p&&f>=20000&&f<=60000)out->frequency_hz=(uint32_t)f;}p=strstr(text,"data:");if(!p)return false;p+=5;while(*p&&out->count<256){while(*p&&(isspace((unsigned char)*p)||*p==','))p++;if(!*p)break;char*end=NULL;unsigned long v=strtoul(p,&end,10);if(end==p||v==0||v>32767)return false;out->durations_us[out->count++]=(uint16_t)v;p=end;}return out->count>0&&out->frequency_hz>0;}
