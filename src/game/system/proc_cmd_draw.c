#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/GCamera.h"

// PROC_CMD_DRAW
s32 ProcCmdDraw(Proc802B0BB8 *PROC) {
  ProcWord *COMMAND;

  COMMAND = PROC->PC;
  CameraAddDraw((s16)((u32)COMMAND[0] >> 16), (void *)COMMAND[1], PROC);
  PROC->PC += 2;
  return 1;
}
