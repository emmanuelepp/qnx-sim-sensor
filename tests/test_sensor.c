#include "sensor.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define SAMPLES 10000

static void test_first_sample(void) {
  sensor_t s;

  sensor_init(&s, 42);
  sample_t first = sensor_next(&s);
  assert(first.seq == 1);
  assert(first.temp_mc == 25115);
}

static void test_sequence_and_limits(void) {
  sensor_t s;

  sensor_init(&s, 42);
  int32_t previous = s.temp_mc;

  for (uint64_t i = 1; i <= SAMPLES; i++) {
    sample_t x = sensor_next(&s);
    assert(x.seq == i);
    assert(x.temp_mc >= SENSOR_MIN_MC && x.temp_mc <= SENSOR_MAX_MC);
    assert(abs(x.temp_mc - previous) <= SENSOR_STEP_MC);
    previous = x.temp_mc;
  }
}

static void test_same_seed(void) {
  sensor_t a;
  sensor_t b;

  sensor_init(&a, 7);
  sensor_init(&b, 7);
  for (int i = 0; i < SAMPLES; i++) {
    assert(sensor_next(&a).temp_mc == sensor_next(&b).temp_mc);
  }
}

static void test_zero_seed(void) {
  sensor_t s;

  sensor_init(&s, 0);
  assert(s.rng != 0);
}

int main(void) {
  test_first_sample();
  test_sequence_and_limits();
  test_same_seed();
  test_zero_seed();
  puts("sensor: all tests passed");
  return 0;
}