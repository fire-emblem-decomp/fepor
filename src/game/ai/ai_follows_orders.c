#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/map/game_state.h"
#include "game/ai/ai_state.h"
#include "game/unit/unit_record.h"

// 1 when a unit, or the army whose phase it is, follows orders: the player's and the brother's, while the computer moves
// them
u8 AiFollowsOrders(void *UNIT) {
  u8 FACTION;
  if (!(lbl_803353C0.flags & AI_ORDERS)) {
    return 0;
  }
  if (UNIT != NULL) {
    FACTION = ((Unit802BB9C4 *)UNIT)->GROUP->FACTION;
  } else {
    FACTION = lbl_8033A708.PHASE;
  }
  switch (FACTION) {
  case FACTION_ENEMY:
  case FACTION_THIRD:
  case FACTION_FREE:
    return 0;
  }
  return 1;
}
