#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/army.h"
#include "game/map/game_state.h"
#include "game/unit/unit_ids.h"

extern u8 lbl_80375E18[8];

// what an army has been told to do (Selection800152E8). only the player's and the brother army take orders, the others get an empty
// one
void *BMGetOrder(u8 *STATE, u8 ARMY) {
  Glb8033A708 *GLOBAL = (Glb8033A708 *)STATE;
  if (ARMY == FACTION_PLAYER) {
    return GLOBAL->PLAYER_ORDER;
  }
  if (ARMY == FACTION_BROTHER) {
    return GLOBAL->BROTHER_ORDER;
  }
  ArmyOrderInit(lbl_80375E18, FACTION_ENEMY);
  return lbl_80375E18;
}
