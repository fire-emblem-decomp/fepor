#include "m2c/m2c_prelude.h"
#include "game/system/game_controller_work.h"
#include "game/proto/proc.h"
#include "game/proto/system_functions.h"
#include "game/system/game_controller_script.h"

// picks a trial map
void GameSetTrialMap(s32 TRIAL_MAP) {
  PROC_VIEW_OF(GameControllerProc, ProcFind(lbl_8028D214))->W.TRIAL_MAP = TRIAL_MAP;
}
