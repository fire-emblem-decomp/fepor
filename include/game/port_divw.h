// signed word division as the gamecube's divw does it. where the divisor is 0, or the dividend is 0x80000000 and the
// divisor -1, divw leaves 0 for a dividend of 0 or more and -1 (all ones) for a negative one, and the remainder that
// mwcc forms as a - (a / b) * b follows from that quotient. x86 traps on both cases. mwcc sees the plain operators
#ifndef GAME_PORT_DIVW_H
#define GAME_PORT_DIVW_H
#ifdef __MWERKS__
#define PORT_DIVW(A, B) ((A) / (B))
#define PORT_REMW(A, B) ((A) % (B))
#else
static inline s32 port_divw(s32 A, s32 B) {
  if (B == 0 || ((u32)A == 0x80000000U && B == -1)) return A < 0 ? -1 : 0;
  return A / B;
}
// the remainder in 32-bit wrapping arithmetic, as mullw and subf give it
static inline s32 port_remw(s32 A, s32 B) {
  return (s32)(int)((u32)A - (u32)port_divw(A, B) * (u32)B);
}
#define PORT_DIVW(A, B) port_divw((s32)(A), (s32)(B))
#define PORT_REMW(A, B) port_remw((s32)(A), (s32)(B))
#endif
#endif
