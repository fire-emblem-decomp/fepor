#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/proto/system_functions.h"
#include "game/system/proc_commands.h"
#include "game/system/game_controller_script.h"

// starts the game: the script that leads from one part to the next (game_scenes.h)
void GameStart(void) {
  ProcStart(lbl_8028D214, (void *)PROC_PRIORITY_DEFAULT);
}
