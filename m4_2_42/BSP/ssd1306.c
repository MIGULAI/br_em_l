#include "ssd1306.h"
#include <string.h>

#define SSD1306_CTRL_CMD  0x00
#define SSD1306_CTRL_DATA 0x40
#define SSD1306_TIMEOUT   100

static ssd1306_status_t write_cmds(struct ssd1306_s *self, const uint8_t *cmds, uint16_t len)
{
  if (HAL_I2C_Mem_Write(self->config.hi2c, self->config.address << 1,
                        SSD1306_CTRL_CMD, I2C_MEMADD_SIZE_8BIT,
                        (uint8_t *)cmds, len, SSD1306_TIMEOUT) != HAL_OK)
  {
    return SSD1306_ERROR;
  }
  return SSD1306_OK;
}

ssd1306_status_t ssd1306_init(ssd1306_config_t config, struct ssd1306_s *self)
{
  if (self == NULL || config.hi2c == NULL)
  {
    return SSD1306_ERROR;
  }
  self->config = config;

  HAL_Delay(100); // let the display power up

  static const uint8_t init_seq[] = {
      0xAE,       // display off
      0xD5, 0x80, // clock divide
      0xA8, 0x3F, // multiplex: 64 rows (0x1F for 128x32)
      0xD3, 0x00, // display offset 0
      0x40,       // start line 0
      0x8D, 0x14, // charge pump ON
      0x20, 0x00, // horizontal addressing mode
      0xA1,       // segment remap (flip X)
      0xC8,       // COM scan descending (flip Y)
      0xDA, 0x12, // COM pins config (0x02 for 128x32)
      0x81, 0xCF, // contrast
      0xD9, 0xF1, // pre-charge
      0xDB, 0x40, // VCOMH
      0xA4,       // display follows RAM
      0xA6,       // normal (not inverted)
      0xAF,       // display ON
  };

  if (write_cmds(self, init_seq, sizeof(init_seq)) != SSD1306_OK)
  {
    return SSD1306_ERROR;
  }

  ssd1306_fill(self, false);
  return ssd1306_update(self);
}

void ssd1306_fill(struct ssd1306_s *self, bool on)
{
  memset(self->buffer, on ? 0xFF : 0x00, SSD1306_BUF_SIZE);
}

void ssd1306_draw_pixel(struct ssd1306_s *self, uint8_t x, uint8_t y, bool on)
{
  if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT)
  {
    return;
  }
  // each byte = 8 vertical pixels in a "page"
  uint16_t index = x + (y / 8) * SSD1306_WIDTH;
  if (on)
  {
    self->buffer[index] |= (1 << (y % 8));
  }
  else
  {
    self->buffer[index] &= ~(1 << (y % 8));
  }
}

ssd1306_status_t ssd1306_update(struct ssd1306_s *self)
{
  static const uint8_t window[] = {
      0x21, 0, SSD1306_WIDTH - 1,          // column range
      0x22, 0, (SSD1306_HEIGHT / 8) - 1,   // page range
  };
  if (write_cmds(self, window, sizeof(window)) != SSD1306_OK)
  {
    return SSD1306_ERROR;
  }

  if (HAL_I2C_Mem_Write(self->config.hi2c, self->config.address << 1,
                        SSD1306_CTRL_DATA, I2C_MEMADD_SIZE_8BIT,
                        self->buffer, SSD1306_BUF_SIZE, SSD1306_TIMEOUT) != HAL_OK)
  {
    return SSD1306_ERROR;
  }
  return SSD1306_OK;
}