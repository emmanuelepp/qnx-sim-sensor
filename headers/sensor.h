#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>
#include "sample.h"

#define SENSOR_MIN_MC 20000  // 20C
#define SENSOR_MAX_MC 30000  // 30C
#define SENSOR_STEP_MC 200

typedef struct {
    uint64_t next_seq;
    int32_t temp_mc;
    uint32_t rng;

} sensor_t;

void sensor_init(sensor_t *s, uint32_t seed);
sample_t sensor_next(sensor_t *s);

#endif