#include "m2c/m2c_prelude.h"
#include "game/screen/opening_logo_script.h"
#include "game/gfx/display_flags.h"
#include "game/system/proc_commands.h"

#pragma cplusplus on
static inline bool is_50_hz(void) {
  return (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60);
}

static inline int ticks_of(f32 MILLISECONDS) {
  f32 TICK = is_50_hz() ? 20.0f : 16.666666f;
  return MILLISECONDS / TICK;
}

// runs before main (.ctors). fills in how long the four logos stay, which depends on the picture frequency
extern "C" void OpeningLogoStaticInit(void) {
  OPENING_LOGO_SCRIPT[33] = PROC_WAIT_COMMAND(ticks_of(1500.0f));
  OPENING_LOGO_SCRIPT[48] = PROC_WAIT_COMMAND(ticks_of(1000.0f));
  OPENING_LOGO_SCRIPT[61] = PROC_WAIT_COMMAND(ticks_of(1000.0f));
  OPENING_LOGO_SCRIPT[74] = PROC_WAIT_COMMAND(ticks_of(1000.0f));
}

PORT_CTOR_ENTRY static void *const OpeningLogoStaticInit__ctor = (void *)OpeningLogoStaticInit;
