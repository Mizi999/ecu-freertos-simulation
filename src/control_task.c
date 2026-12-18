#include "control.h"
#include "data_store.h"
#include "diag.h"
#include <stdio.h>

#define SENSOR_ID          0
#define CONTROL_PERIOD_MS  10
#define FRESHNESS_LIMIT_MS 30

static bool g_is_degraded = false;

float control_compute(float sensor_value)
{
    return sensor_value * 2.0f + 1.0f;
}

static void enter_degraded(void)
{
    printf("[CONTROL] DEGRADED -> safe output (hold last)\n");
    diag_send(ERR_STALE_DATA, SRC_B_CAN);
}

static void enter_normal(void)
{
    printf("[CONTROL] NORMAL -> recovered\n");
    diag_send(ERR_NONE, SRC_B_CAN);
}

void control_task(void *pv)
{
    (void)pv;
    TickType_t last_wake = xTaskGetTickCount();
    for (;;) {
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(CONTROL_PERIOD_MS));

        sensor_data_t d;
        if (!data_store_read(SENSOR_ID, &d)) {
            if (!g_is_degraded) {
                g_is_degraded = true;
                enter_degraded();
            }
            continue;
        }

        uint32_t age = data_store_get_age_ms(SENSOR_ID);

        if (d.valid && age <= FRESHNESS_LIMIT_MS) {
            if (g_is_degraded) {
                g_is_degraded = false;
                enter_normal();
            }
            float out = control_compute(d.value);
            printf("[CONTROL] t=%u ms | val=%.2f | age=%u ms | OUT=%.2f\n",
                   (unsigned)(xTaskGetTickCount() * portTICK_PERIOD_MS),
                   d.value, (unsigned)age, out);
        } else {
            if (!g_is_degraded) {
                g_is_degraded = true;
                enter_degraded();
            }
        }
    }
}
