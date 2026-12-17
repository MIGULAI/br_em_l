#pragma once

#include "i2c.h"
#include <stdbool.h>
#include <stdint.h>

#define SSD1306_WIDTH 128
#define SSD1306_HEIGHT 64
#define SSD1306_BUF_SIZE (SSD1306_WIDTH * SSD1306_HEIGHT / 8)

typedef enum
{
  SSD1306_OK = 1,
  SSD1306_ERROR
} ssd1306_status_t;

typedef struct
{
  I2C_HandleTypeDef *hi2c;
  uint8_t address; // 7-bit address, e.g. 0x3C
} ssd1306_config_t;

struct ssd1306_s
{
  ssd1306_config_t config;
  uint8_t buffer[SSD1306_BUF_SIZE];
};

ssd1306_status_t ssd1306_init(ssd1306_config_t config, struct ssd1306_s *self);
void ssd1306_fill(struct ssd1306_s *self, bool on);
void ssd1306_draw_pixel(struct ssd1306_s *self, uint8_t x, uint8_t y, bool on);
ssd1306_status_t ssd1306_update(struct ssd1306_s *self);
void ssd1306_draw_char(struct ssd1306_s *self, uint8_t x, uint8_t y, char c, uint8_t scale);
void ssd1306_draw_string(struct ssd1306_s *self, uint8_t x, uint8_t y, const char *str, uint8_t scale);