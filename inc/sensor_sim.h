#ifndef SENSOR_SIM_H
#define SENSOR_SIM_H

#include "data_store.h"
#include "diag.h"

void sensor_sim_task(void *pv);

typedef enum {
    SIM_VALID = 0,
    SIM_INVALID_CRC,
    SIM_DELAY,
    SIM_STALE,
    SIM_RECOVER
} sim_scenario_t;

void sim_set_scenario(sim_scenario_t sc);

#endif
