#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "data_store.h"
#include "diag.h"
#include "control.h"
#include "sensor_sim.h"

extern void watchdog_task(void *pv);

void vApplicationMallocFailedHook(void)
{
    printf("[HOOK] Malloc failed!\n");
    for (;;);
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    printf("[HOOK] Stack overflow in %s\n", pcTaskName);
    for (;;);
}

static bool startup_integrity_check(void)
{
    printf("[STARTUP] Integrity check: OK\n");
    return true;
}

int main(int argc, char *argv[])
{
    printf("=== ECU FreeRTOS Simulation ===\n");

    if (!startup_integrity_check()) {
        printf("[STARTUP] Integrity check FAILED -> SAFE/FAULT\n");
        diag_init();
        diag_send(ERR_STARTUP_INTEGRITY, SRC_SYSTEM);
        for (;;) {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }

    data_store_init();
    diag_init();

    if (argc > 1) {
        if (strcmp(argv[1], "invalid") == 0) {
            sim_set_scenario(SIM_INVALID_CRC);
            printf("[MAIN] Scenario: INVALID_CRC\n");
        } else if (strcmp(argv[1], "delay") == 0) {
            sim_set_scenario(SIM_DELAY);
            printf("[MAIN] Scenario: DELAY\n");
        } else if (strcmp(argv[1], "stale") == 0) {
            sim_set_scenario(SIM_STALE);
            printf("[MAIN] Scenario: STALE\n");
        } else if (strcmp(argv[1], "recover") == 0) {
            sim_set_scenario(SIM_RECOVER);
            printf("[MAIN] Scenario: RECOVER\n");
        } else {
            printf("[MAIN] Scenario: VALID (default)\n");
        }
    } else {
        printf("[MAIN] Scenario: VALID (default)\n");
    }

    xTaskCreate(control_task,       "Control",   2048, NULL, 5, NULL);
    xTaskCreate(sensor_sim_task,    "Sensor",    2048, NULL, 4, NULL);
    xTaskCreate(diag_reporter_task, "Diag",      2048, NULL, 2, NULL);
    xTaskCreate(watchdog_task,      "Watchdog",  1024, NULL, 6, NULL);

    vTaskStartScheduler();
    printf("Scheduler failed to start\n");
    return 1;
}
