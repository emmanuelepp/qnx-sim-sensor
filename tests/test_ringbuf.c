#include "ringbuf.h"

#include <assert.h>
#include <stdio.h>

static void fill(ringbuf_t *rb, uint64_t n) {
  ringbuf_init(rb);
  for (uint64_t i = 1; i <= n; i++) {
    sample_t s = {.seq = i, .temp_mc = 20000};
    ringbuf_push(rb, &s);
  }
}

static void test_empty(void) {
  ringbuf_t rb;
  sample_t out;

  fill(&rb, 0);
  assert(!ringbuf_get(&rb, 0, &out));
}

static void test_partial(void) {
  ringbuf_t rb;
  sample_t out;

  fill(&rb, 3);
  assert(ringbuf_get(&rb, 0, &out) && out.seq == 1);
  assert(ringbuf_get(&rb, 2, &out) && out.seq == 3);
  assert(!ringbuf_get(&rb, 3, &out));
}

static void test_full(void) {
  ringbuf_t rb;
  sample_t out;

  fill(&rb, RINGBUF_CAPACITY);
  assert(ringbuf_get(&rb, 0, &out) && out.seq == 1);
  assert(ringbuf_get(&rb, RINGBUF_CAPACITY - 1, &out) &&
         out.seq == RINGBUF_CAPACITY);
  assert(!ringbuf_get(&rb, RINGBUF_CAPACITY, &out));
}

static void test_overwrite(void) {
  ringbuf_t rb;
  sample_t out;

  fill(&rb, RINGBUF_CAPACITY + 1);
  assert(ringbuf_get(&rb, 0, &out) && out.seq == 2);
  assert(ringbuf_get(&rb, RINGBUF_CAPACITY - 1, &out) &&
         out.seq == RINGBUF_CAPACITY + 1);
}

int main(void) {
  test_empty();
  test_partial();
  test_full();
  test_overwrite();
  puts("ringbuf: all tests passed");
  return 0;
}