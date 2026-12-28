#include "m2c/m2c_prelude.h"
#include "game/system/game_command_handlers.h"
#include "game/proto/proc.h"
#include "game/proto/system_functions.h"

// makes the commands of events and scenes known to the processes (ProcGameCommand)
void ProcInitGameCommands(void) {
  ProcSetCommands(1, (sptr) lbl_8028DFB0);
}
