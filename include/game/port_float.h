#ifndef GAME_PORT_FLOAT_H
#define GAME_PORT_FLOAT_H

// PORT_F2U turns a float into an unsigned word as the mwcc runtime does (__cvt_fp2unsigned): below zero is 0 and past the end is the
// largest word. x64 gives the low half of a signed conversion instead, so -5 became a huge width
//
// PORT_FMADDS and its neighbours round once, as the console does when it multiplies and adds in one step (fmadds, fmsubs, fnmsubs). the
// host needs them where the result becomes a price or a cost, or moves the cursor or the map camera. two roundings gave a forged sword a
// price one gold off
#ifdef __MWERKS__
#define PORT_F2U(V) (V)
#define PORT_FMADDS(A, B, C) ((A) * (B) + (C))
#define PORT_FMSUBS(A, B, C) ((A) * (B) - (C))
#define PORT_FNMSUBS(A, B, C) ((C) - (A) * (B))
#else
#ifdef PORT_AURORA
#include <math.h>
#else
#ifdef __cplusplus
extern "C"
#endif
f32 fmaf(f32 A, f32 B, f32 C);
#endif
#define PORT_FMADDS(A, B, C) fmaf(A, B, C)
#define PORT_FMSUBS(A, B, C) fmaf(A, B, -(C))
#define PORT_FNMSUBS(A, B, C) (-fmaf(A, B, -(C)))
static inline u32 port_f2u(f64 V) {
  if (!(V > 0.0)) return 0;
  return V >= 4294967296.0 ? 0xFFFFFFFFu : (u32)V;
}
#define PORT_F2U(V) port_f2u(V)
#endif

#endif
