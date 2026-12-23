#include "ringbuf.h"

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