#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/file_cache.h"

// PROC_CMD_WAIT_FOR_FILES: the sounds, and the files that were asked for ahead
s32 ProcCmdWaitForFiles(Proc802B0BB8 *arg0) {
  Proc802B0BB8 *PROC = arg0;
  if ((u8)vm__pldone() == 0) {
    return 0;
  }
  PROC->PC++;
  return 1;
}
