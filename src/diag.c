#include "diag.h"
#include <stdio.h>

#define DIAG_QUEUE_LEN 16
static QueueHandle_t g_diag_queue = NULL;

static diag_code_t g_last_code = ERR_NONE;
static uint32_t    g_last_count = 0;

void diag_init(void)
{
    g_diag_queue = xQueueCreate(DIAG_QUEUE_LEN, sizeof(diag_event_t));
}

bool diag_send(diag_code_t code, diag_source_t src)
{
    if (g_diag_queue == NULL) return false;

    if (code == g_last_code) {
        g_last_count++;
    } else {
        g_last_code = code;
        g_last_count = 1;
    }

    diag_event_t ev;
    ev.event_code = code;
    ev.source     = src;
    ev.event_time = xTaskGetTickCount();
    ev.count      = g_last_count;
    return (xQueueSend(g_diag_queue, &ev, pdMS_TO_TICKS(5)) == pdTRUE);
}

bool diag_receive(diag_event_t *out, TickType_t timeout)
{
    if (g_diag_queue == NULL || out == NULL) return false;
    return (xQueueReceive(g_diag_queue, out, timeout) == pdTRUE);
}

void diag_reporter_task(void *pv)
{
    (void)pv;
    diag_event_t ev;
    for (;;) {
        if (diag_receive(&ev, portMAX_DELAY)) {
            printf("[DIAG] t=%u ms | code=%d | src=%d | count=%u\n",
                   (unsigned)(ev.event_time * portTICK_PERIOD_MS),
                   (int)ev.event_code,
                   (int)ev.source,
                   (unsigned)ev.count);
        }
    }
}
