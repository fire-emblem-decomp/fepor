#include "m2c/m2c_prelude.h"
#include "game/proto/menu_command_functions.h"
#include "game/proto/proc.h"
#include "game/map/mind_record.h"

// PROC_CMD_JUMP_IF_MIND
PORT_C_ENTRY u8 ProcCmdJumpIfMind(Proc802B0BB8 *arg0) {
  u32 WORD;
  Proc802B0BB8 *PROC = (Proc802B0BB8 *)arg0;
  WORD = *PROC->PC;
  if ((WORD >> 24) == lbl_802F99A8.MODE) {
    ProcGoto((Proc802B0BB8 *)arg0, WORD >> 16);
  }
  PROC->PC += 1;
  return 1;
}
