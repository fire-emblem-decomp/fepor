#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/menu_command_functions.h"

// command 0x207 does nothing any more
PORT_C_ENTRY u8 ProcCmdUnused207(Proc802B0BB8 *PROC)
{
  PROC->PC++;
  return 1;
}
