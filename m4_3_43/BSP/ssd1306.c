#include "ssd1306.h"
#include <string.h>

#define SSD1306_CTRL_CMD 0x00
#define SSD1306_CTRL_DATA 0x40
#define SSD1306_TIMEOUT 100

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
      0xAE, // display off
      0xD5,
      0x80, // clock divide
      0xA8,
      0x3F, // multiplex: 64 rows (0x1F for 128x32)
      0xD3,
      0x00, // display offset 0
      0x40, // start line 0
      0x8D,
      0x14, // charge pump ON
      0x20,
      0x00, // horizontal addressing mode
      0xA1, // segment remap (flip X)
      0xC8, // COM scan descending (flip Y)
      0xDA,
      0x12, // COM pins config (0x02 for 128x32)
      0x81,
      0xCF, // contrast
      0xD9,
      0xF1, // pre-charge
      0xDB,
      0x40, // VCOMH
      0xA4, // display follows RAM
      0xA6, // normal (not inverted)
      0xAF, // display ON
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
      0x21,
      0,
      SSD1306_WIDTH - 1, // column range
      0x22,
      0,
      (SSD1306_HEIGHT / 8) - 1, // page range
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

// 5x7 font, column by column. Each byte is one column, bit 0 = top pixel.
static const uint8_t font5x7_digits[10][5] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x06, 0x49, 0x49, 0x29, 0x1E}, // 9
};
static const uint8_t font5x7_colon[5] = {0x00, 0x36, 0x36, 0x00, 0x00};
static const uint8_t font5x7_dot[5] = {0x00, 0x60, 0x60, 0x00, 0x00};
static const uint8_t font5x7_dash[5] = {0x08, 0x08, 0x08, 0x08, 0x08};
static const uint8_t font5x7_space[5] = {0x00, 0x00, 0x00, 0x00, 0x00};

typedef struct
{
  char c;
  uint8_t glyph[5];
} font_letter_t;

// only the letters needed for MON TUE WED THU FRI SAT SUN
static const font_letter_t font5x7_letters[] = {
    {'A', {0x7E, 0x11, 0x11, 0x11, 0x7E}},
    {'D', {0x7F, 0x41, 0x41, 0x22, 0x1C}},
    {'E', {0x7F, 0x49, 0x49, 0x49, 0x41}},
    {'F', {0x7F, 0x09, 0x09, 0x09, 0x01}},
    {'H', {0x7F, 0x08, 0x08, 0x08, 0x7F}},
    {'I', {0x00, 0x41, 0x7F, 0x41, 0x00}},
    {'M', {0x7F, 0x02, 0x0C, 0x02, 0x7F}},
    {'N', {0x7F, 0x04, 0x08, 0x10, 0x7F}},
    {'O', {0x3E, 0x41, 0x41, 0x41, 0x3E}},
    {'R', {0x7F, 0x09, 0x19, 0x29, 0x46}},
    {'S', {0x46, 0x49, 0x49, 0x49, 0x31}},
    {'T', {0x01, 0x01, 0x7F, 0x01, 0x01}},
    {'U', {0x3F, 0x40, 0x40, 0x40, 0x3F}},
    {'W', {0x3F, 0x40, 0x38, 0x40, 0x3F}},
};

static const uint8_t *font_glyph(char c)
{
  if (c >= '0' && c <= '9')
    return font5x7_digits[c - '0'];
  if (c == ':')
    return font5x7_colon;
  if (c == '.')
    return font5x7_dot;
  if (c == '-')
    return font5x7_dash;
  for (uint8_t i = 0; i < sizeof(font5x7_letters) / sizeof(font5x7_letters[0]); i++)
  {
    if (font5x7_letters[i].c == c)
      return font5x7_letters[i].glyph;
  }
  return font5x7_space; // anything unknown = blank
  return font5x7_space; // anything unknown = blank
}

// scale = 1 -> 5x7 px, scale = 2 -> 10x14 px, ...
void ssd1306_draw_char(struct ssd1306_s *self, uint8_t x, uint8_t y,
                       char c, uint8_t scale)
{
  const uint8_t *glyph = font_glyph(c);

  for (uint8_t col = 0; col < 5; col++)
  {
    uint8_t bits = glyph[col];
    for (uint8_t row = 0; row < 7; row++)
    {
      bool on = (bits >> row) & 0x01; // is this pixel lit?
      // draw each font pixel as a scale x scale block
      for (uint8_t dx = 0; dx < scale; dx++)
        for (uint8_t dy = 0; dy < scale; dy++)
          ssd1306_draw_pixel(self, x + col * scale + dx,
                             y + row * scale + dy, on);
    }
  }
}

void ssd1306_draw_string(struct ssd1306_s *self, uint8_t x, uint8_t y,
                         const char *str, uint8_t scale)
{
  while (*str)
  {
    ssd1306_draw_char(self, x, y, *str++, scale);
    x += 6 * scale; // 5 px char + 1 px gap
  }
}