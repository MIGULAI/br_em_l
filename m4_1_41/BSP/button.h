#pragma once
#include "gpio.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct {
  GPIO_TypeDef *port;
  uint8_t pin;
  bool active_high;
} button_config_t;

struct button_s {
  button_config_t config;
  bool last_raw;
  bool stable;
  uint32_t last_change_ms;
};

bool button_init(button_config_t cfg, struct button_s *self);
bool button_pressed(struct button_s *self);   // debounced