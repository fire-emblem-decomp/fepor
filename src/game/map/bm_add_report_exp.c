#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/game_state.h"

// counts experience for the report after the chapter
void BMAddReportExp(void *STATE, s32 EXP) {
  Glb8033A708 *GLOBAL = (Glb8033A708 *)STATE;
  GLOBAL->REPO_EXP += EXP;
}
