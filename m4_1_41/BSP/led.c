#include "led.h"
#include "bsp.h"
#include <stdio.h>

led_status_t led_init(led_config_t led_config, struct led_s *self) {
  if (!gpio_clk_enable(led_config.port)) {
    return LED_ERROR; // Failed to enable GPIO clock
  }

  self->config = led_config;
  self->state = false;

  HAL_GPIO_WritePin(self->config.port, (1 << self->config.pin),
                    self->config.active_high ? GPIO_PIN_RESET : GPIO_PIN_SET);

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = (1 << led_config.pin);
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(led_config.port, &GPIO_InitStruct);
  return LED_OK;
}


void led_set(struct led_s *led, bool on) {
  led->state = on;
  HAL_GPIO_WritePin(led->config.port, (1u << led->config.pin),
                    (on == led->config.active_high) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}