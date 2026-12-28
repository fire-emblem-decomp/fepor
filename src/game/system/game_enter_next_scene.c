#include "m2c/m2c_prelude.h"
#include "game/system/game_controller_work.h"
#include "game/proto/proc.h"

// the game's script goes on with the next scene
void GameEnterNextScene(void *GAME) {
  ProcGoto(GAME, (u8)((GameControllerProc *)GAME)->W.SCRIPT_LABEL);
}
