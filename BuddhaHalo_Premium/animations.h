// animations.h - Buddhist-flag-colour animations on a 36-spoke x 9-ring grid. Pure C++ (no FastLED), tested on a PC.
// Spoke i sits at 10*i degrees clockwise from the top. Ring 0 = inner, ring 8 = outer rim.
#pragma once
#include <math.h>
#include <stdint.h>

#define A_SPOKES 36
#define A_RINGS  9
#define A_COUNT  6

struct Fc { float r, g, b; };
typedef Fc Frame[A_SPOKES][A_RINGS];

static const Fc FLAG5[5] = {
  {  0.f,  70.f, 255.f},   // blue
  {255.f, 200.f,   0.f},   // yellow
  {255.f,   0.f,   0.f},   // red
  {255.f, 255.f, 255.f},   // white
  {255.f,  90.f,   0.f}    // orange
};

static inline float aClamp(float v, float lo = 0.f, float hi = 1.f) { return v < lo ? lo : (v > hi ? hi : v); }
static inline float aSmooth(float x) { x = aClamp(x); return x * x * (3.f - 2.f * x); }
static inline float aPosMod(float a, float m) { float r = fmodf(a, m); return r < 0 ? r + m : r; }

// Sixth colour: a slowly shimmering mix of the five flag colours.
static inline Fc flagSixth(float ph) {
  float w[5], sw = 0, r = 0, g = 0, b = 0;
  for (int k = 0; k < 5; k++) {
    w[k] = 0.55f + 0.45f * sinf(ph * 6.2831853f + k * 1.2566371f);
    sw += w[k]; r += FLAG5[k].r * w[k]; g += FLAG5[k].g * w[k]; b += FLAG5[k].b * w[k];
  }
  return Fc{r / sw, g / sw, b / sw};
}
static inline Fc flagColor(int k, float ph) {
  k = ((k % 6) + 6) % 6;
  return k < 5 ? FLAG5[k] : flagSixth(ph);
}
static inline Fc scaleC(Fc c, float s) { return Fc{c.r * s, c.g * s, c.b * s}; }
static inline void addC(Fc &d, Fc c) { d.r += c.r; d.g += c.g; d.b += c.b; }
static inline Fc mixC(Fc a, Fc b, float t) { return Fc{a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t}; }

static inline void clearFrame(Frame f) { for (int s = 0; s < A_SPOKES; s++) for (int r = 0; r < A_RINGS; r++) f[s][r] = Fc{0, 0, 0}; }

// ---- A0: original Buddha halo - rings travel slowly from inner to outer and fade ----
static const float HALO_GAP_S = 1.25f, HALO_TRAVEL_S = 3.6f;
static void animHalo(Frame f, float at) {
  float cycle = HALO_GAP_S + HALO_TRAVEL_S;
  int n = (int)floorf(at / cycle);
  float t = at - n * cycle;
  clearFrame(f);
  if (t < HALO_GAP_S) return;
  float prog = (t - HALO_GAP_S) / HALO_TRAVEL_S;
  float c = -0.8f + prog * (A_RINGS - 1 + 1.6f);
  float fade = 1.f - 0.85f * prog;
  Fc col = flagColor(n, at * 0.1f);
  for (int r = 0; r < A_RINGS; r++) {
    float b = aClamp(1.6f - fabsf(r - c)) * fade;
    for (int s = 0; s < A_SPOKES; s++) addC(f[s][r], scaleC(col, b));
  }
}
// ---- A1: curved spiral, six arms, turning clockwise ----
static void animSpiral(Frame f, float at) {
  for (int s = 0; s < A_SPOKES; s++) for (int r = 0; r < A_RINGS; r++) {
    float v = (10.f * s - 28.f * at + 11.f * r) / 60.f;
    float fl = floorf(v), fr = v - fl;
    int arm = (int)aPosMod(fl, 6.f);
    float b = sinf(3.1415927f * fr); b = b * b * b;
    f[s][r] = scaleC(flagColor(arm, at * 0.1f), b);
  }
}
// ---- A2: Dharma wheel - gold rim, hub and 8 turning spokes ----
static void animWheel(Frame f, float at) {
  const Fc gold = {255.f, 170.f, 0.f};
  clearFrame(f);
  float shimmer = 0.9f + 0.1f * sinf(at * 1.7f);
  for (int s = 0; s < A_SPOKES; s++) {
    float ang = 10.f * s;
    f[s][A_RINGS - 1] = scaleC(gold, shimmer);
    f[s][0] = scaleC(gold, 0.9f * shimmer);
    f[s][1] = scaleC(gold, 0.9f * shimmer);
    for (int k = 0; k < 8; k++) {
      float sa = 45.f * k + 12.f * at;
      float d = fabsf(aPosMod(ang - sa + 180.f, 360.f) - 180.f);
      float b = aClamp(1.f - d / 12.f); b *= b;
      if (b > 0) for (int r = 2; r < A_RINGS - 1; r++) addC(f[s][r], scaleC(gold, b * shimmer));
    }
  }
}
// ---- Golden Glow: slow gold breathing with a soft wave moving outward ----
static void animGlow(Frame f, float at) {
  const Fc gold = {255.f, 160.f, 10.f};
  float breath = 0.55f + 0.45f * sinf(at * 1.05f);
  for (int r = 0; r < A_RINGS; r++) {
    float m = breath * (0.65f + 0.35f * sinf(at * 1.3f - r * 0.6f));
    for (int s = 0; s < A_SPOKES; s++) f[s][r] = scaleC(gold, m);
  }
}
// ---- Lotus Bloom: eight petals open outward, then close; colour changes every bloom ----
static void animLotus(Frame f, float at) {
  const float cyc = 9.f;
  int n = (int)floorf(at / cyc);
  float bloom = 0.5f - 0.5f * cosf(6.2831853f * (at - n * cyc) / cyc);
  Fc col = flagColor(n, at * 0.1f);
  float reach = bloom * (A_RINGS - 1 + 0.8f);
  clearFrame(f);
  for (int s = 0; s < A_SPOKES; s++) {
    float ang = 10.f * s;
    float d = fabsf(aPosMod(ang - 11.25f + 22.5f, 45.f) - 22.5f);   // distance to the nearest petal centre
    for (int r = 0; r < A_RINGS; r++) {
      float gate = aClamp(reach - r + 1.f);
      float w = 6.f + 16.f * sinf(3.1415927f * (r + 0.5f) / A_RINGS);
      float b = aClamp(1.f - d / w) * gate;
      if (r < 2) b = fmaxf(b, 0.5f * bloom);
      f[s][r] = scaleC(col, b);
    }
  }
}
// ---- A4: flag rays - six sectors rotating clockwise with soft edges ----
static void animRays(Frame f, float at) {
  for (int s = 0; s < A_SPOKES; s++) {
    float v = (10.f * s - 10.f * at) / 60.f;
    float fl = floorf(v), fr = v - fl;
    float e = aSmooth(fr / 0.15f) * aSmooth((1.f - fr) / 0.15f);
    Fc c = scaleC(flagColor((int)aPosMod(fl, 6.f), at * 0.1f), e);
    for (int r = 0; r < A_RINGS; r++) f[s][r] = c;
  }
}
// Order matches the app list: 0 Buddha Halo, 1 Golden Glow, 2 Spiral, 3 Six Rays, 4 Lotus Bloom, 5 Dharma Wheel
static void renderAnim(int a, Frame f, float at) {
  switch (a) {
    case 1: animGlow(f, at); break;
    case 2: animSpiral(f, at); break;
    case 3: animRays(f, at); break;
    case 4: animLotus(f, at); break;
    case 5: animWheel(f, at); break;
    default: animHalo(f, at); break;
  }
}

// ---- Breathing helper. phase 0=in, 1=hold, 2=out, 3=rest; p = 0..1 inside the phase ----
static void renderBreath(int phase, float p, Frame f) {
  const Fc cIn = {70.f, 140.f, 255.f}, cHold = {170.f, 215.f, 255.f}, cOut = {130.f, 120.f, 255.f};
  const float lvl = 0.7f;
  clearFrame(f);
  for (int r = 0; r < A_RINGS; r++) {
    float b = 0; Fc col = cIn;
    if (phase == 0) {                       // breathe in: light travels outside -> inside
      float c = (A_RINGS - 1) * (1.f - p);
      float d = r - c;
      b = d >= 0 ? expf(-d * 0.55f) : expf(d * 2.5f);
      col = cIn;
    } else if (phase == 1) {                // hold: fills from the centre outward
      float fr = p * (A_RINGS + 1.f);
      b = aClamp(fr - r);
      col = cHold;
    } else if (phase == 2) {                // breathe out: fades from the centre outward
      float u = p * (A_RINGS + 2.f);
      b = aClamp(1.f - (u - r) / 2.f);
      col = cOut;
    }
    b *= lvl;
    for (int s = 0; s < A_SPOKES; s++) f[s][r] = scaleC(col, b);
  }
}
