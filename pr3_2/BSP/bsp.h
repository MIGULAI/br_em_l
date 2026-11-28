#pragma once

#include "gpio.h"
#include <stdbool.h>

bool gpio_clk_enable(GPIO_TypeDef *port);
bool tim_clock_enable(TIM_TypeDef *tim);