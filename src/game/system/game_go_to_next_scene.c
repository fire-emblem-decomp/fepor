#include "m2c/m2c_prelude.h"
#include "game/system/game_controller_work.h"
#include "game/proto/proc.h"
#include "game/proto/system_functions.h"
#include "game/system/game_controller_script.h"

// goes to the next scene now, whatever the game's script waits for
void GameGoToNextScene(void) {
  void *GAME = ProcFind(lbl_8028D214);
  ProcGoto(GAME, ((GameControllerProc *)GAME)->W.SCRIPT_LABEL);
}
