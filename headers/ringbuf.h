#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "sample.h"

#define RINGBUF_CAPACITY 64

typedef struct {
    sample_t items[RINGBUF_CAPACITY];
    size_t head;
    size_t count;
} ringbuf_t;

void ringbuf_init(ringbuf_t *rb);
void ringbuf_push(ringbuf_t *rb, const sample_t *sample);
bool ringbuf_get(const ringbuf_t *rb, size_t index, sample_t *out);

#endif