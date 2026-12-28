#include "m2c/m2c_prelude.h"
#include "game/system/game_controller_work.h"
#include "game/proto/proc.h"
#include "game/proto/system_functions.h"
#include "game/system/game_controller_script.h"

// the next scene, a GameScene
s32 GameGetNextScene(void) {
  return (PROC_VIEW_OF(GameControllerProc, ProcFind(lbl_8028D214)))->W.SCRIPT_LABEL;
}
