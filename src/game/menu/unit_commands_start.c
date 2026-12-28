#include "m2c/m2c_prelude.h"
#include "game/menu/unit_commands_script.h"
#include "game/proto/menu_functions.h"
#include "game/proto/proc.h"

// lets the player choose what the unit does on its new tile (E_BMapMenuSeq)
void UnitCommandsStart(Proc802B0BB8 *PARENT) {
  ProcStartBlocking(UnitCommandsScript, PARENT);
}
