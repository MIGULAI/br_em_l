#include "app.h"
#include "led.h"
#include "usart.h"
#include <stdio.h>
#include "i2c.h"
#include "ssd1306.h"
#include "ds1307.h"
#include <string.h>

struct led_s board_led_instance;
struct ssd1306_s display;
struct ds1307_s timer;

led_config_t led_config = {
    .pin = 13, .port = GPIOC, .active_high = true, .change_delay_ms = 500};

ssd1306_config_t display_config = {.hi2c = &hi2c1, .address = 0x3C};

ds1307_config_t timer_config = {
    .hi2c = &hi2c1,
};

ds1307_data start_timer_data = {
    .seconds = 0,
    .minutes = 0,
    .hours = 12,
    .day_of_week = 4,
    .date = 17,
    .month = 12,
    .year = 2026};

static const char *day_name(uint8_t dow)
{
    static const char *names[] = {"MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};
    if (dow < 1 || dow > 7)
        return "---";
    return names[dow - 1]; // DS1307 stores 1..7, the array starts at 0
}

static void display_show_time(const ds1307_data *t)
{
    char line[16];

    ssd1306_fill(&display, false); // clear buffer

    // time, large: 8 chars * 12 px = 96 px wide, 14 px high
    snprintf(line, sizeof(line), "%02u:%02u:%02u",
             t->hours, t->minutes, t->seconds);
    uint8_t w = strlen(line) * 6 * 2;
    ssd1306_draw_string(&display, (SSD1306_WIDTH - w) / 2, 16, line, 2);

    // date, small: 10 chars * 6 px = 60 px wide
    snprintf(line, sizeof(line), "%02u.%02u.%04u",
             t->date, t->month, t->year);
    w = strlen(line) * 6;
    ssd1306_draw_string(&display, (SSD1306_WIDTH - w) / 2, 42, line, 1);
    // date, small: "THU 17.12.2026" = 14 chars * 6 px = 84 px wide
    snprintf(line, sizeof(line), "%s %02u.%02u.%04u",
             day_name(t->day_of_week), t->date, t->month, t->year);
    w = strlen(line) * 6;
    ssd1306_draw_string(&display, (SSD1306_WIDTH - w) / 2, 42, line, 1);
    ssd1306_update(&display); // send to screen
}

void app_init(void)
{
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

    ds1307_status_t timer_status = ds1307_init(timer_config, &timer);
    if (timer_status != DS1307_OK)
    {
        printf("Timer initialization failed\n");
    }
    else
    {
        printf("Timer initialized successfully\n");
        ds1307_set(&timer, start_timer_data);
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

void app_run(void)
{
    // Main application loop here
    led_toggle(&board_led_instance);
    ds1307_data now;
    if (ds1307_read_if_allowed(&timer, &now))
    {
        display_show_time(&now);
        printf("%02u:%02u:%02u  %02u.%02u.%04u\r\n",
               now.hours, now.minutes, now.seconds,
               now.date, now.month, now.year);
    }
}

int _write(int file, char *ptr, int len)
{
    (void)file;
    HAL_UART_Transmit(&huart1, (uint8_t *)ptr, len, HAL_MAX_DELAY);
    return len;
}