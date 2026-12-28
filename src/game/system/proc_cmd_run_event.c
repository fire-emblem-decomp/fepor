#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/ident_base.h"
#include "game/proto/event_runner.h"

// PROC_CMD_RUN_EVENT: runs a function of the event scripts and waits for it. goes on when no script has it
s32 ProcCmdRunEvent(char *arg0) {
  Proc802B0BB8 *PROC = (Proc802B0BB8 *)arg0;
  ProcWord NAME = PROC->PC[1];
  PROC->PC += 2;
  if (IdentFind((const char *)NAME) == 0U) {
    return 1;
  }
  EventRunFunction((void *)NAME, (Proc802B0BB8 *)arg0);
  return 0;
}
