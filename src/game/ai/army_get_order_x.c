#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/map_functions_apart.h"
#include "game/map/game_state.h"

// the column of the tile an army was sent to, -1 without one
s32 ArmyGetOrderX(u8 *ARMY) {
  // rule: bytes the unit supplies its army as a byte
  const Selection800152E8 *ORDER = BMGetOrder((u8 *)&lbl_8033A708, ARMY[0]);
  if (ORDER == NULL) {
    return -1;
  }
  return (u8)ORDER->X;
}
