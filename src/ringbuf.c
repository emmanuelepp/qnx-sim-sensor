#include "ringbuf.h"
#include <stddef.h>

void ringbuf_init(ringbuf_t *rb) {

  rb->head = 0;
  rb->count = 0;
}

void ringbuf_push(ringbuf_t *rb, const sample_t *sample) {

  rb->items[rb->head] = *sample;
  rb->head = (rb->head + 1) % RINGBUF_CAPACITY;

  if (rb->count < RINGBUF_CAPACITY) {
    rb->count++;
  }
}

bool ringbuf_get(const ringbuf_t *rb, size_t index, sample_t *out) {
  if (index >= rb->count) {
    return false;
  }

  size_t oldest = (rb->head + RINGBUF_CAPACITY - rb->count) % RINGBUF_CAPACITY;
  *out = rb->items[(oldest + index) % RINGBUF_CAPACITY];

  return true;
}