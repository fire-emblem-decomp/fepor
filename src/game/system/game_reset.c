#include "m2c/m2c_prelude.h"
#include "game/save/system_record.h"
#include "game/gfx/display_flags.h"
#include "game/system/game_flags.h"
#include "game/system/reset_code.h"
#include "game/proto/sound_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/sound.h"
#include "game/proto/thp_player.h"
#ifdef PORT_GAME_SDK
void GXDrawDone(void);
void OSResetSystem(s32 RESET, u32 CODE, s32 SHOW_MENU);
void VIFlush(void);
void VISetBlack(s32 IS_BLACK);
void VIWaitForRetrace(void);
#endif

// starts the game again, and doesn't come back
void GameReset(void) {
  u32 CODE;

  VISetBlack(1);
  VIFlush();
  VIWaitForRetrace();
  VIWaitForRetrace();
  GXDrawDone();
  VIWaitForRetrace();
  VIWaitForRetrace();
  VIWaitForRetrace();
  THPPlayerStop();
  THPPlayerClose();

  CODE = 0;
  if (lbl_80376554 & (DISPLAY_NTSC | DISPLAY_MPAL)) {
    if (!(lbl_80376554 & DISPLAY_PICKED)) {
      CODE |= RESET_ASK_NTSC;
    }
    if (lbl_80376554 & DISPLAY_PROGRESSIVE) {
      CODE |= RESET_PROGRESSIVE;
    }
  } else if (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) {
    if (!(lbl_80376554 & DISPLAY_PICKED)) {
      CODE |= RESET_ASK_PAL;
    }
    if (lbl_80376554 & DISPLAY_60_HZ) {
      CODE |= RESET_60_HZ;
    }
  }
  if (!(lbl_803753B0 & LOGOS_SEEN)) {
    CODE |= RESET_SHOW_LOGOS;
  }
  CODE |= (u8)SYSTEM_RECORD.langS << RESET_LANGUAGE_SHIFT;
  if (SoundIsLoaded()) {
    CODE |= RESET_SAMPLES_KEPT;
    SndKeepSamples();
  }
  OSResetSystem(0, CODE, 0);
  while (1) {
  }
}
