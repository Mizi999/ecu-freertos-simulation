#ifndef CONTROL_H
#define CONTROL_H

#include "data_store.h"

float control_compute(float sensor_value);
void control_task(void *pv);

#endif
