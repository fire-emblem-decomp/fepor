#include "m2c/m2c_prelude.h"
#pragma force_active off

/* tu file GameStaticInit */
#pragma push
#pragma cplusplus on
extern "C" {
u32 OSGetResetCode(void);
void GameStaticInit(void);
}

#include "game/system/game_controller_script.h"
#include "game/system/game_flags.h"
#include "game/gfx/display_flags.h"
#include "game/system/proc_commands.h"

static inline bool is_50_hz(void) {
  return (lbl_80376554 & 0x60000) && !(lbl_80376554 & 0x40000);
}

static inline s16 ticks_of(f32 MILLISECONDS) {
  f32 TICK = is_50_hz() ? 20.0f : 16.666666f;
  return MILLISECONDS / TICK;
}

// runs before main (.ctors). notes whether the console was only reset, not switched on, and fills in three waits of the game's
// script, whose length depends on the picture frequency
#pragma force_active on
void GameStaticInit(void) {
  lbl_803753B0 = 0;
  if ((OSGetResetCode() >> 31) && !(OSGetResetCode() & 0x10000)) {
    lbl_803753B0 |= 0x10000000;
  }
  lbl_8028D214[0x26C / 4] = PROC_WAIT_COMMAND(ticks_of(750.0f));
  lbl_8028D214[0x28C / 4] = PROC_WAIT_COMMAND(ticks_of(500.0f));
  lbl_8028D214[0x2E0 / 4] = PROC_WAIT_COMMAND(ticks_of(500.0f));
}
#pragma pop

#pragma push
#pragma force_active on
PORT_CTOR_ENTRY static void *const GameStaticInit__ctor = (void *)GameStaticInit;
#pragma pop
