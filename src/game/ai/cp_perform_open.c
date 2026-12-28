#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/proc.h"
#include "game/proto/player_phase.h"

#include "game/ai/cp_perform_script.h"
#include "game/port_ledger.h"

// starts the process that shows what a unit of the computer does
void CpPerformOpen(void *PARENT) {
  PORT_LEDGER("act");
  ProcStartBlocking(lbl_80298838, (void *)PARENT);
  BMapEndDeathMusic();
}
