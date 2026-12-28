#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"

#ifdef __MWERKS__
uptr IdentFind(s32, s32);
#else
#include "game/proto/ident_base.h"
#endif

// PROC_CMD_JUMP_IF_NO_NAME: goes to a label when no script has the function
s32 ProcCmdJumpIfNoName(Proc802B0BB8 *PROC) {
  ProcWord *COMMAND;
  u32 WORD;
  ProcWord NAME;
  s16 LABEL;

  COMMAND = PROC->PC;
  WORD = COMMAND[0];
  NAME = COMMAND[1];
  PROC->PC = COMMAND + 2;
  LABEL = WORD >> 16;
#ifdef __MWERKS__
  if (IdentFind(NAME, WORD >> 16) == 0) {
#else
  if (IdentFind((const char *)NAME) == NULL) {
#endif
    ProcGoto(PROC, LABEL);
  }
  return 1;
}
