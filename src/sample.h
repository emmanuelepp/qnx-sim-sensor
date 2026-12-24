#ifndef SAMPLE_H
#define SAMPLE_H

#include <stdint.h>

typedef struct {
    uint64_t seq;
    int32_t temp_mc;
} sample_t;

#endif