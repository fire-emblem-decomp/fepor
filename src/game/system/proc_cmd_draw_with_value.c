#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/GCamera.h"

// PROC_CMD_DRAW_WITH_VALUE
s32 ProcCmdDrawWithValue(char *arg0) {
  Proc802B0BB8 *PROC = (Proc802B0BB8 *)arg0;
  ProcWord *COMMAND;

  COMMAND = PROC->PC;
  CameraAddDraw((s16)((u32)COMMAND[0] >> 16), (void *)COMMAND[1], (void *)COMMAND[2]);
  PROC->PC += 3;
  return 1;
}
