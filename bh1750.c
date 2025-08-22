#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "bh1750.h"

#define LOG_BH(fmt, ...) printf("[BH1750] " fmt "\n", ##__VA_ARGS__)

static int i2c_write_safe(i2c_inst_t *i2c, uint8_t addr, const uint8_t *buf, size_t len){
    int r = i2c_write_blocking(i2c, addr, buf, len, false);
    if(r < 0) LOG_BH("i2c_write_blocking falhou (0x%02X)", addr);
    return r;
}

static int i2c_read_safe(i2c_inst_t *i2c, uint8_t addr, uint8_t *buf, size_t len){
    int r = i2c_read_blocking(i2c, addr, buf, len, false);
    if(r < 0) LOG_BH("i2c_read_blocking falhou (0x%02X)", addr);
    return r;
}

BH1750_Sensor BH1750_create(i2c_inst_t *i2c, uint8_t addr){
    BH1750_Sensor s = { i2c, addr };
    return s;
}

bool BH1750_init(BH1750_Sensor *sensor){
    uint8_t cmd_on = 0x01;
    uint8_t cmd_reset = 0x07;
    bool ok = (i2c_write_safe(sensor->i2c, sensor->address, &cmd_on, 1) == 1);
    sleep_ms(10);
    ok &= (i2c_write_safe(sensor->i2c, sensor->address, &cmd_reset, 1) == 1);
    sleep_ms(10);
    LOG_BH("Init %s", ok ? "OK" : "FALHOU");
    return ok;
}

bool BH1750_trigger_highres(BH1750_Sensor *sensor){
    uint8_t cmd = 0x20;
    return (i2c_write_safe(sensor->i2c, sensor->address, &cmd, 1) == 1);
}

bool BH1750_read_raw(BH1750_Sensor *sensor, uint16_t *raw){
    uint8_t buf[2];
    int r = i2c_read_safe(sensor->i2c, sensor->address, buf, 2);
    if(r != 2) return false;
    *raw = ((uint16_t)buf[0] << 8) | buf[1];
    return true;
}

float BH1750_read_lux(BH1750_Sensor *sensor){
    if(!BH1750_trigger_highres(sensor)) return -1.0f;
    sleep_ms(180);
    uint16_t raw = 0;
    if(!BH1750_read_raw(sensor, &raw)) return -1.0f;
    return raw / 1.2f;
}
