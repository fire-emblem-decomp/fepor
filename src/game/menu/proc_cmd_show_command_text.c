#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/menu_command_functions.h"
#include "game/proto/popup.h"

// PROC_CMD_SHOW_COMMAND_TEXT
PORT_C_ENTRY u8 ProcCmdShowCommandText(Proc802B0BB8 *PROC)
{
  ProcWord *COMMAND = PROC->PC;
  CommandPlateOpen((char *)COMMAND[1]);
  COMMAND = PROC->PC;
  PROC->PC = COMMAND + 2;
  return 1;
}
