#ifndef BH1750_H
#define BH1750_H

#include "hardware/i2c.h"
#include <stdint.h>
#include <stdbool.h>

#define BH1750_DEFAULT_ADDR 0x23
#define BH1750_ALT_ADDR     0x5C

typedef struct {
    i2c_inst_t *i2c;
    uint8_t address;
} BH1750_Sensor;

BH1750_Sensor BH1750_create(i2c_inst_t *i2c, uint8_t addr);
bool BH1750_init(BH1750_Sensor *sensor);
bool BH1750_trigger_highres(BH1750_Sensor *sensor);
bool BH1750_read_raw(BH1750_Sensor *sensor, uint16_t *raw);
float BH1750_read_lux(BH1750_Sensor *sensor);

#endif
