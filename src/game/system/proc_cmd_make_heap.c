#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/arena.h"

// PROC_CMD_MAKE_HEAP: its name and how many bytes
s32 ProcCmdMakeHeap(Proc802B0BB8 *PROC) {
  ProcWord *COMMAND = PROC->PC;
  ProcWord NAME = COMMAND[1];
  s32 BYTES = (s32)COMMAND[2];

  PROC->PC = COMMAND + 3;
  ArenaCreateLowHeap((const char *)NAME, BYTES);
  return 1;
}
