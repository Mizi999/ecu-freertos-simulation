#include "sensor_sim.h"
#include "data_store.h"
#include "diag.h"
#include <stdio.h>
#include <stdlib.h>

#define SENSOR_ID        0
#define SENSOR_PERIOD_MS 100

static sim_scenario_t g_scenario = SIM_VALID;
static uint32_t g_seq = 0;

void sim_set_scenario(sim_scenario_t sc)
{
    g_scenario = sc;
}

void sensor_sim_task(void *pv)
{
    (void)pv;
    TickType_t last_wake = xTaskGetTickCount();
    for (;;) {
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(SENSOR_PERIOD_MS));
        sensor_data_t d;
        d.sensor_id = SENSOR_ID;
        d.seq       = ++g_seq;
        d.rx_time   = xTaskGetTickCount();
        d.valid     = true;
        switch (g_scenario) {
        case SIM_VALID:
            d.value = 25.0f + (float)(rand() % 5);
            if (data_store_write(&d))
                printf("[SENSOR] t=%u ms | seq=%u | val=%.2f | VALID\n",
                       (unsigned)(d.rx_time * portTICK_PERIOD_MS),
                       (unsigned)d.seq, d.value);
            break;
        case SIM_INVALID_CRC:
            printf("[SENSOR] t=%u ms | seq=%u | INVALID CRC\n",
                   (unsigned)(d.rx_time * portTICK_PERIOD_MS),
                   (unsigned)d.seq);
            diag_send(ERR_INVALID_MSG, SRC_B_CAN);
            break;
        case SIM_DELAY:
            printf("[SENSOR] t=%u ms | seq=%u | DELAYED\n",
                   (unsigned)(d.rx_time * portTICK_PERIOD_MS),
                   (unsigned)d.seq);
            diag_send(ERR_SENSOR_TIMEOUT, SRC_B_CAN);
            break;
        case SIM_STALE:
            printf("[SENSOR] t=%u ms | seq=%u | STALE (no update)\n",
                   (unsigned)(d.rx_time * portTICK_PERIOD_MS),
                   (unsigned)d.seq);
            break;
        case SIM_RECOVER:
            d.value = 30.0f;
            if (data_store_write(&d))
                printf("[SENSOR] t=%u ms | seq=%u | val=%.2f | RECOVER\n",
                       (unsigned)(d.rx_time * portTICK_PERIOD_MS),
                       (unsigned)d.seq, d.value);
            break;
        }
    }
}
