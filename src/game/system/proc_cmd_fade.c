#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/gfx/fade_modes.h"

#ifdef __MWERKS__
M2C_UNK FadeStart();
#else
#include "game/proto/fade.h"
#endif

// PROC_CMD_FADE: returns 0 for FADE_FROM_PICTURE, so the script goes on a tick later
u32 ProcCmdFade(char *arg0) {
  u8 MODE;
  Proc802B0BB8 *PROC = (Proc802B0BB8 *)arg0;
  MODE = (u8)(PROC->PC[0] >> 16);
  FadeStart(MODE, (s32)PROC->PC[1]);
  PROC->PC += 2;
  return (u32) ((FADE_FROM_PICTURE - MODE) | (MODE - FADE_FROM_PICTURE)) >> 0x1FU;
}
