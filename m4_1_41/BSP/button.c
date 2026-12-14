#include "button.h"
#include "bsp.h"

#define DEBOUNCE_MS 20

bool button_init(button_config_t cfg, struct button_s *self) {
  if (!gpio_clk_enable(cfg.port)) return false;
  self->config = cfg;
  self->last_raw = self->stable = false;
  self->last_change_ms = HAL_GetTick();

  GPIO_InitTypeDef g = {0};
  g.Pin  = (1u << cfg.pin);
  g.Mode = GPIO_MODE_INPUT;
  g.Pull = cfg.active_high ? GPIO_PULLDOWN : GPIO_PULLUP;
  HAL_GPIO_Init(cfg.port, &g);
  return true;
}

bool button_pressed(struct button_s *b) {
  bool level = HAL_GPIO_ReadPin(b->config.port, (1u << b->config.pin)) == GPIO_PIN_SET;
  bool raw = (level == b->config.active_high);
  uint32_t now = HAL_GetTick();

  if (raw != b->last_raw) {
    b->last_raw = raw;
    b->last_change_ms = now;
  } else if (now - b->last_change_ms >= DEBOUNCE_MS) {
    b->stable = raw;
  }
  return b->stable;
}