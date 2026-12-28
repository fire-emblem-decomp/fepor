#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/fade.h"

// PROC_CMD_WAIT_FOR_FADE
s32 ProcCmdWaitForFade(Proc802B0BB8 *arg0) {
  Proc802B0BB8 *PROC = arg0;
  if (FadeIsRunning() != 0) {
    return 0;
  }
  PROC->PC++;
  return 1;
}
