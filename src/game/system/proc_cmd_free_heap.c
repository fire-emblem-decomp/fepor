#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/arena.h"

// PROC_CMD_FREE_HEAP
s32 ProcCmdFreeHeap(Proc802B0BB8 *PROC) {
  ArenaDestroyLowHeap();
  PROC->PC++;
  return 1;
}
