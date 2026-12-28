#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"

#ifdef __MWERKS__
void FadeStart(u8, s32);
#else
#include "game/proto/fade.h"
#endif

// PROC_CMD_FADE_AND_GO_ON
s32 ProcCmdFadeAndGoOn(Proc802B0BB8 *PROC) {
  ProcWord *COMMAND = PROC->PC;
  FadeStart((u8)(COMMAND[0] >> 16), (s32)COMMAND[1]);
  PROC->PC += 2;
  return 1;
}
