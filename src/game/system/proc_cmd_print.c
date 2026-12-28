#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/system/proc_record.h"

extern char lbl_80270D60[];

// PROC_CMD_PRINT: a text of the script for the debug output, which this version leaves out
s32 ProcCmdPrint(Proc802B0BB8 *PROC) {
  DebugPrint(lbl_80270D60, PROC, PROC->NAME, (const char *)PROC->PC[1]);
  PROC->PC += 2;
  return 1;
}
