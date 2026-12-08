#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct {uint32_t frequency_hz;uint16_t count;uint16_t durations_us[256];} lucid_ir_record_t;
bool lucid_format_is_ir(const char *path);
bool lucid_format_is_sub(const char *path);
bool lucid_ir_parse_raw(const char *text,lucid_ir_record_t *out);
