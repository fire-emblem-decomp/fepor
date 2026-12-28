#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_tools.h"
#include "game/system/proc_record.h"

// PROC_CMD_CALL_ON_TICK
s32 ProcCmdCallOnTick(Proc802B0BB8 *PROC) {
  ProcWord *COMMAND = PROC->PC;
  sptr FUNCTION = (sptr)COMMAND[1];

  PROC->PC = COMMAND + 2;
  AutoCall((void *)FUNCTION, (sptr)PROC);
  return 1;
}
