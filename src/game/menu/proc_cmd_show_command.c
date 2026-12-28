#include "m2c/m2c_prelude.h"
#include "game/proto/menu_command_functions.h"
#include "game/system/proc_record.h"
#include "game/proto/text_functions.h"

void CommandPlateOpen(char *NAME);

// PROC_CMD_SHOW_COMMAND
PORT_C_ENTRY u8 ProcCmdShowCommand(Proc802B0BB8 *arg0) {
  Proc802B0BB8 *PROC = (Proc802B0BB8 *)arg0;
  CommandPlateOpen(MessageGet((char *)PROC->PC[1]));
  PROC->PC += 2;
  return 1;
}
