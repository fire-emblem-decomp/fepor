#ifndef GAME_PORT_FASTCAST_H
#define GAME_PORT_FASTCAST_H

#include "m2c/port.h"

// the game's OSInitFastCast loads gqr2 to gqr5 with the u8, u16, s8 and s16 types at scale 0. aurora's is empty, so the
// host sets the emulated registers that port_psq_st1 and port_psq_l1 read. the macro renames the calls that follow
#if !defined(__MWERKS__) && !defined(PORT_GAME_SDK)
static inline void port_os_init_fast_cast(void) {
  port_gqr[2] = 0x00040004;
  port_gqr[3] = 0x00050005;
  port_gqr[4] = 0x00060006;
  port_gqr[5] = 0x00070007;
}
#define OSInitFastCast port_os_init_fast_cast
#endif

#endif
