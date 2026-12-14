#include "app.h"
#include "config.h"
#include "led.h"
#include "button.h"
#include "message.h"
#include "usart.h"


struct led_s onboard_led;
struct button_s onboard_button;

static bool last_pressed = false;

void app_init(void)
{
    led_init((led_config_t){ .port = LED_PORT, .pin = LED_PIN,
                           .active_high = LED_ACTIVE_HIGH }, &onboard_led);
    button_init((button_config_t){ .port = BUTTON_PORT, .pin = BUTTON_PIN,
                                   .active_high = BUTTON_ACTIVE_HIGH }, &onboard_button);
    send_msg(MSG_HELLO, false);
}

void app_run(void)
{
    bool pressed = button_pressed(&onboard_button);
    if (pressed != last_pressed) {
        send_msg(MSG_BUTTON, pressed);
        last_pressed = pressed;
    }

    // H750 need to clear the overrun flag, but F411 doesn't have it, and it brakes rx on F411
    if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_ORE)) {
        __HAL_UART_CLEAR_OREFLAG(&huart1);
    }

    if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_RXNE)) {
        uint8_t b;
        if (HAL_UART_Receive(&huart1, &b, 1, 1) == HAL_OK) {
            handle_msg(b, &onboard_led);
        }
    }
}