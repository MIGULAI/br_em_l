#include "ds1307.h"

static uint8_t dec_to_bcd(uint8_t v)
{
    return (uint8_t)(((v / 10) << 4) | (v % 10));
}

static uint8_t bcd_to_dec(uint8_t b)
{
    return (uint8_t)(((b >> 4) * 10) + (b & 0x0F));
}

ds1307_status_t ds1307_init(ds1307_config_t config, struct ds1307_s *self)
{
    if (self == NULL || config.hi2c == NULL)
    {
        return DS1307_ERROR;
    }
    self->config = config;
    self->last_read_ms = 0;

    if (HAL_I2C_IsDeviceReady(self->config.hi2c, DS1307_ADDRESS, 3, 100) != HAL_OK)
    {
        return DS1307_ERROR;
    }
    uint8_t sec;

    if (HAL_I2C_Mem_Read(self->config.hi2c, DS1307_ADDRESS, 0x00,
                         I2C_MEMADD_SIZE_8BIT, &sec, 1, 100) != HAL_OK)
    {
        return DS1307_ERROR;
    }
    if (sec & 0x80)
    {                // CH = 1, clock halted
        sec &= 0x7F; // keep seconds, clear CH
        if (HAL_I2C_Mem_Write(self->config.hi2c, DS1307_ADDRESS, 0x00,
                              I2C_MEMADD_SIZE_8BIT, &sec, 1, 100) != HAL_OK)
        {
            return DS1307_ERROR;
        }
    }

    return DS1307_OK;
}

ds1307_status_t ds1307_set(struct ds1307_s *self, ds1307_data time)
{
    if (self == NULL || self->config.hi2c == NULL)
    {
        return DS1307_ERROR;
    }

    if (time.seconds > 59 || time.minutes > 59 || time.hours > 23 ||
        time.day_of_week < 1 || time.day_of_week > 7 ||
        time.date < 1 || time.date > 31 ||
        time.month < 1 || time.month > 12 ||
        time.year < 2000 || time.year > 2099)
    {
        return DS1307_ERROR;
    }

    uint8_t buf[7];
    buf[0] = dec_to_bcd(time.seconds) & 0x7F;
    buf[1] = dec_to_bcd(time.minutes);
    buf[2] = dec_to_bcd(time.hours) & 0x3F;
    buf[3] = dec_to_bcd(time.day_of_week);
    buf[4] = dec_to_bcd(time.date);
    buf[5] = dec_to_bcd(time.month);
    buf[6] = dec_to_bcd((uint8_t)(time.year % 100));

    if (HAL_I2C_Mem_Write(self->config.hi2c, DS1307_ADDRESS, 0x00, I2C_MEMADD_SIZE_8BIT, buf, sizeof(buf), 100) != HAL_OK)
    {
        return DS1307_ERROR;
    }
    return DS1307_OK;
}

ds1307_status_t ds1307_read(struct ds1307_s *self, ds1307_data *out)
{
    if (self == NULL || self->config.hi2c == NULL || out == NULL)
    {
        return DS1307_ERROR;
    }
    uint8_t buf[7];
    if (HAL_I2C_Mem_Read(self->config.hi2c, DS1307_ADDRESS, 0x00,
                         I2C_MEMADD_SIZE_8BIT, buf, sizeof(buf), 100) != HAL_OK)
    {
        return DS1307_ERROR;
    }

    out->seconds = bcd_to_dec(buf[0] & 0x7F);
    out->minutes = bcd_to_dec(buf[1] & 0x7F);
    out->hours = bcd_to_dec(buf[2] & 0x3F);
    out->day_of_week = bcd_to_dec(buf[3] & 0x07);
    out->date = bcd_to_dec(buf[4] & 0x3F);
    out->month = bcd_to_dec(buf[5] & 0x1F);
    out->year = 2000 + bcd_to_dec(buf[6]);

    return DS1307_OK;
}

bool ds1307_read_if_allowed(struct ds1307_s *self, ds1307_data *out)
{
    uint64_t current_time = HAL_GetTick();
    if (current_time - self->last_read_ms >= DS1307_READ_ONCE_IN_MS)
    {
        ds1307_read(self, out);
        self->last_read_ms = current_time;
        return true;
    }
    return false;
}
