// HaloCoverage.h - coverage slider logic (100% = whole circle, lower = a gap opens at the exact bottom
// and spokes fade out one by one). Pure C++, tested on a PC.
// Spoke i is at 10*i degrees clockwise from the top; the exact bottom is spoke 18.
#pragma once
#include <stdint.h>
#include <math.h>

#define HALO_SPOKES 36
#define HALO_BOTTOM 18

enum HaloGapStyle : uint8_t {
  GAP_SWEEP    = 0,   // gap grows clockwise from the bottom
  GAP_CENTERED = 1    // gap opens on both sides of the bottom
};

static inline float haloSpokeLevel(int spoke, float coverage, HaloGapStyle style) {
  if (coverage >= 100.0f) return 1.0f;
  if (coverage <= 0.0f)   return 0.0f;
  float lit  = HALO_SPOKES * coverage / 100.0f;
  float gone = HALO_SPOKES - lit;
  int k = ((spoke - HALO_BOTTOM) % HALO_SPOKES + HALO_SPOKES) % HALO_SPOKES;  // clockwise from bottom
  float b;
  if (style == GAP_SWEEP) {
    b = 1.0f - (gone - k);
  } else {
    int d = k > HALO_SPOKES / 2 ? HALO_SPOKES - k : k;
    float before = (d == 0) ? 0.0f : (2.0f * d - 1.0f);
    float count  = (d == 0 || d == HALO_SPOKES / 2) ? 1.0f : 2.0f;
    b = 1.0f - (gone - before) / count;
  }
  return b < 0.0f ? 0.0f : (b > 1.0f ? 1.0f : b);
}

struct HaloCoverage {
  float target  = 100.0f;
  float current = 100.0f;
  HaloGapStyle style = GAP_SWEEP;
  void set(float v) { target = v < 0 ? 0 : (v > 100 ? 100 : v); }
  void update(float ease = 0.18f) {
    float diff = target - current;
    if (fabsf(diff) < 0.05f) current = target; else current += diff * ease;
  }
  float level(int spoke) const { return haloSpokeLevel(spoke, current, style); }
};
