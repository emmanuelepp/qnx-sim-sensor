#include "sensor.h"
#include "sample.h"
#include <stdint.h>

static uint32_t next_random(uint32_t *state) {

  uint32_t x = *state;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  *state = x;

  return x;
}

void sensor_init(sensor_t *s, uint32_t seed) {
  s->next_seq = 1;
  s->temp_mc = (SENSOR_MIN_MC + SENSOR_MAX_MC) / 2;
  s->rng = (seed != 0) ? seed : 1;
}

sample_t sensor_next(sensor_t *s) {

  uint32_t range = 2 * SENSOR_STEP_MC + 1;
  int32_t delta = (int32_t)(next_random(&s->rng) % range) - SENSOR_STEP_MC;

  s->temp_mc += delta;
  if (s->temp_mc < SENSOR_MIN_MC) {
    s->temp_mc = SENSOR_MIN_MC;
  }

  if (s->temp_mc > SENSOR_MAX_MC) {
    s->temp_mc = SENSOR_MAX_MC;
  }

  sample_t out = {.seq = s->next_seq, .temp_mc = s->temp_mc};
  s->next_seq++;

  return out;
}