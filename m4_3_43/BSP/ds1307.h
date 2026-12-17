#pragma once

#include "i2c.h"
#include <stdint.h>
#include <stdbool.h>

#define DS1307_ADDRESS 0xD0 // 0x68 << 1, HAL format
#define DS1307_READ_ONCE_IN_MS 500 // read once in 500ms

typedef enum { DS1307_OK = 1, DS1307_ERROR} ds1307_status_t;

typedef struct {
    I2C_HandleTypeDef *hi2c;
} ds1307_config_t;

typedef struct {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day_of_week;
    uint8_t date;
    uint8_t month;
    uint16_t year;
} ds1307_data;

struct ds1307_s {
    ds1307_config_t config;
    uint64_t last_read_ms;
};

ds1307_status_t ds1307_init(ds1307_config_t config, struct ds1307_s *self);
ds1307_status_t ds1307_set(struct ds1307_s *self, ds1307_data time);
ds1307_status_t ds1307_read(struct ds1307_s *self, ds1307_data *out);
bool ds1307_read_if_allowed(struct ds1307_s *self, ds1307_data *out);
