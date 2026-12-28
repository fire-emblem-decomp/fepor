#include "m2c/m2c_prelude.h"
#include "game/proto/menu_command_functions.h"
#include "game/system/proc_record.h"
#include "game/menu/menu_result.h"

typedef void (*Fn)(void *);

// PROC_CMD_CALL_IF_CANCELLED. the function may send the script somewhere else, it goes on from there
PORT_C_ENTRY u8 ProcCmdCallIfCancelled(Proc802B0BB8 *arg0) {
  ProcWord *COMMAND;
  Fn FUNCTION;
  Proc802B0BB8 *PROC = (Proc802B0BB8 *)arg0;
  if (lbl_803754DA == MENU_WAS_CANCELLED) {
    COMMAND = PROC->PC;
    FUNCTION = (Fn)COMMAND[1];
    PROC->PC = COMMAND + 2;
    FUNCTION(arg0);
    PROC->PC -= 2;
  }
  PROC->PC += 2;
  return 1;
}
