#ifndef DATA_STORE_H
#define DATA_STORE_H

#include <stdint.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

typedef struct {
    uint16_t sensor_id;
    float    value;
    uint32_t seq;
    TickType_t rx_time;
    bool     valid;
} sensor_data_t;

void data_store_init(void);
bool data_store_write(const sensor_data_t *data);
bool data_store_read(uint16_t sensor_id, sensor_data_t *out);
uint32_t data_store_get_age_ms(uint16_t sensor_id);

#endif
