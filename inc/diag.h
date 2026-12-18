#ifndef DIAG_H
#define DIAG_H

#include <stdint.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

typedef enum {
    ERR_NONE = 0,
    ERR_INVALID_MSG,
    ERR_SENSOR_TIMEOUT,
    ERR_STALE_DATA,
    ERR_INCONSISTENT,
    ERR_WATCHDOG,
    ERR_STARTUP_INTEGRITY
} diag_code_t;

typedef enum {
    SRC_A_UART = 1,
    SRC_B_CAN,
    SRC_C_ETH,
    SRC_D_DIAG,
    SRC_SYSTEM
} diag_source_t;

typedef struct {
    diag_code_t   event_code;
    diag_source_t source;
    TickType_t    event_time;
    uint32_t      count;
} diag_event_t;

void diag_init(void);
bool diag_send(diag_code_t code, diag_source_t src);
bool diag_receive(diag_event_t *out, TickType_t timeout);
void diag_reporter_task(void *pv);

#endif
