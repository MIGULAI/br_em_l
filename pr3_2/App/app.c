#include "app.h"
#include "button.h"
#include "encoder.h"
#include "calculator.h"
#include "led.h"
#include "usart.h"
#include <stdint.h>
#include <stdio.h>

struct led_s board_led_instance;
encoder_t encoder;
button_t button;
calculator_t calculator;
calculator_action_t current_action = CALCULATOR_ACTION_SUM;

led_config_t led_config = {
    .pin = 13, .port = GPIOC, .active_high = true, .change_delay_ms = 500};

encoder_config_t encoder_config = {
    .tim_instance = TIM3,
    .ch_a_config = {.pin = GPIO_PIN_6,
                    .port = GPIOA,
                    .alternate = GPIO_AF2_TIM3}, // CLK
    .ch_b_config = {.pin = GPIO_PIN_7,
                    .port = GPIOA,
                    .alternate = GPIO_AF2_TIM3}, // DT
    .counts_per_detent = 4U,
    .input_filter = 15U,
    .invert_direction = false};
button_config_t button_config = {.pin_mask = GPIO_PIN_0,
                                 .port = GPIOB,
                                 .active_low = true,
                                 .debounce_ms = 50,
                                 .long_press_ms = 800};

void app_init(void) {
     led_status_t board_led = led_init(led_config, &board_led_instance);
       encoder_status_t status = encoder_init(&encoder, &encoder_config);
  button_status_t button_status = button_init(&button, &button_config);
  if (board_led != LED_OK) {
    printf("LED initialization failed\n");
  } else {
    printf("LED initialized successfully\n");
  }
  if (status != ENCODER_OK) {
    printf("Encoder initialization failed\n");
  } else {
    printf("Encoder initialized successfully\n");
  }
  if (button_status != BUTTON_OK) {
    printf("Button initialization failed\n");
  } else {
    printf("Button initialized successfully\n");
  }
  calculator = calculator_init(0);
}

void app_run(void) {
    // Main application loop here
    led_toggle(&board_led_instance); 
    button_process(&button);
    if (button_was_pressed(&button)) {
      if (calculator.state == CALCULATOR_STATE_OPERAND_ENTRY) {
        calculator_next_active(&calculator);
      }
      print_calculator_state(&calculator);
    }
    if (button_was_long_pressed(&button)) {
      if (calculator.state == CALCULATOR_STATE_OPERAND_ENTRY) {
        calculator_reset_active(&calculator);
        calculator_set_state(&calculator, CALCULATOR_STATE_ACTION_ENTRY);
        calculator_action(&calculator);
      } else if (calculator.state == CALCULATOR_STATE_ACTION_ENTRY) {
        if (calculator.action == CALCULATOR_ACTION_RESET) {
          calculator_reset(&calculator);
        } else {
          calculator_set_state(&calculator, CALCULATOR_STATE_OPERAND_ENTRY);
        }
      }
      print_calculator_state(&calculator);

    }
    int32_t step = encoder_get_step(&encoder);
    if (step != 0) {
      switch (calculator.state) {
        case CALCULATOR_STATE_OPERAND_ENTRY:
          if (step > 0) {
            calculator_increment(&calculator);
          } else {
            calculator_decrement(&calculator);
          }
          break;
        case CALCULATOR_STATE_ACTION_ENTRY:
          calculator_action_t new_action = (calculator_action_t)((calculator.action + step + CALCULATOR_ACTION_LENGTH) % CALCULATOR_ACTION_LENGTH);
          calculator_set_action(&calculator, new_action);
          break;
      }
      print_calculator_state(&calculator);
    }
}

int _write(int file, char *ptr, int len) {
  (void)file;
  HAL_UART_Transmit(&huart1, (uint8_t *)ptr, len, HAL_MAX_DELAY);
  return len;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if (GPIO_Pin == button_config.pin_mask) {
    button_irq_handler(&button);
  }
}