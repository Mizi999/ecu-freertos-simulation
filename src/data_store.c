#include "data_store.h"
#include <string.h>

#define MAX_SENSORS 4

static sensor_data_t g_store[MAX_SENSORS];
static SemaphoreHandle_t g_mutex = NULL;

void data_store_init(void)
{
    memset(g_store, 0, sizeof(g_store));
    g_mutex = xSemaphoreCreateMutex();
}

bool data_store_write(const sensor_data_t *data)
{
    if (data == NULL || data->sensor_id >= MAX_SENSORS) return false;
    if (xSemaphoreTake(g_mutex, pdMS_TO_TICKS(10)) != pdTRUE) return false;
    g_store[data->sensor_id] = *data;
    xSemaphoreGive(g_mutex);
    return true;
}

bool data_store_read(uint16_t sensor_id, sensor_data_t *out)
{
    if (out == NULL || sensor_id >= MAX_SENSORS) return false;
    if (xSemaphoreTake(g_mutex, pdMS_TO_TICKS(10)) != pdTRUE) return false;
    *out = g_store[sensor_id];
    xSemaphoreGive(g_mutex);
    return true;
}

uint32_t data_store_get_age_ms(uint16_t sensor_id)
{
    if (sensor_id >= MAX_SENSORS) return UINT32_MAX;
    if (xSemaphoreTake(g_mutex, pdMS_TO_TICKS(10)) != pdTRUE) return UINT32_MAX;
    TickType_t now = xTaskGetTickCount();
    TickType_t rx  = g_store[sensor_id].rx_time;
    uint32_t age_ms = (uint32_t)((now - rx) * portTICK_PERIOD_MS);
    xSemaphoreGive(g_mutex);
    return age_ms;
}
