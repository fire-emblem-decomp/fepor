#include "m2c/m2c_prelude.h"
#include "game/proto/menu_command_functions.h"
#include "game/system/proc_record.h"
#include "game/proto/proc.h"
#include "game/menu/menu_result.h"

// PROC_CMD_JUMP_IF_CANCELLED
PORT_C_ENTRY u8 ProcCmdJumpIfCancelled(Proc802B0BB8 *arg0) {
  Proc802B0BB8 *PROC = (Proc802B0BB8 *)arg0;
  if (lbl_803754DA == MENU_WAS_CANCELLED) {
    ProcGoto(PROC, (u32)PROC->PC[0] >> 16);
  }
  PROC->PC++;
  return 1;
}
