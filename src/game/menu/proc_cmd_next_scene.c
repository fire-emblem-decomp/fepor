#include "m2c/m2c_prelude.h"
#include "game/proto/menu_command_functions.h"
#include "game/system/proc_record.h"
#include "game/proto/system_functions.h"

// PROC_CMD_NEXT_SCENE
PORT_C_ENTRY u8 ProcCmdNextScene(Proc802B0BB8 *arg0) {
  Proc802B0BB8 *PROC = (Proc802B0BB8 *)arg0;
  GameSetNextScene((s16) (*PROC->PC >> 0x10U));
  PROC->PC += 1;
  return 1;
}
