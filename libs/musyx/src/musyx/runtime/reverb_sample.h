#ifndef MUSYX_REVERB_SAMPLE_H
#define MUSYX_REVERB_SAMPLE_H

#include "musyx/musyx.h"
#include <stdint.h>

static inline s32 reverb_sample(f32 VALUE) {
  if (VALUE >= 2147483648.0f) return INT32_MAX;
  if (!(VALUE > -2147483648.0f)) return INT32_MIN;
  return (s32)VALUE;
}

#endif
