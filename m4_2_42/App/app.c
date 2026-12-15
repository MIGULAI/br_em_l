#include "app.h"
#include "led.h"
#include "usart.h"
#include <stdio.h>
#include "i2c.h"   
#include "ssd1306.h"

struct led_s board_led_instance;
struct ssd1306_s display;


led_config_t led_config = {
    .pin = 13, .port = GPIOC, .active_high = true, .change_delay_ms = 500};

ssd1306_config_t display_config = { .hi2c = &hi2c1, .address = 0x3C };


void app_init(void) {
    // Initialization code here
    led_status_t board_led = led_init(led_config, &board_led_instance);
    if (board_led != LED_OK)
    {
        printf("LED initialization failed\n");
    }
    else
    {
        printf("LED initialized successfully\n");
    }
    if (ssd1306_init(display_config, &display) != SSD1306_OK)
{
    printf("Display init failed\n");
}
else
{
    printf("Display initialized\n");
    // draw a border + diagonal as a test
    for (uint8_t x = 0; x < SSD1306_WIDTH; x++)
    {
        ssd1306_draw_pixel(&display, x, 0, true);
        ssd1306_draw_pixel(&display, x, SSD1306_HEIGHT - 1, true);
    }
    for (uint8_t y = 0; y < SSD1306_HEIGHT; y++)
    {
        ssd1306_draw_pixel(&display, 0, y, true);
        ssd1306_draw_pixel(&display, SSD1306_WIDTH - 1, y, true);
        ssd1306_draw_pixel(&display, y * 2, y, true);
    }
    ssd1306_update(&display);
}

}

void app_run(void) {
    // Main application loop here
    led_toggle(&board_led_instance);

}

int _write(int file, char *ptr, int len)
{
  (void)file;
  HAL_UART_Transmit(&huart1, (uint8_t *)ptr, len, HAL_MAX_DELAY);
  return len;
}