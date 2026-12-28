#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#include "game/proto/proc.h"
#include "game/menu/menu_command_handlers.h"

// makes the commands of the menus on the map known to the processes (ProcMenuCommand)
void ProcInitMenuCommands(void) {
  ProcSetCommands(2, (uptr)lbl_80292AE8);
}
