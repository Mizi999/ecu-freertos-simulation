#include "FreeRTOS.h"
#include "task.h"
#include "diag.h"
#include <stdio.h>

void watchdog_task(void *pv)
{
    (void)pv;
    TickType_t last_wake = xTaskGetTickCount();
    for (;;) {
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(5));
        TaskHandle_t ctrl = xTaskGetHandle("Control");
        if (ctrl == NULL) {
            printf("[WATCHDOG] Control task not found -> SAFE/FAULT\n");
            diag_send(ERR_WATCHDOG, SRC_SYSTEM);
        }
    }
}
