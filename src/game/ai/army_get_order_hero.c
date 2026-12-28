#include "m2c/m2c_prelude.h"
#include "game/ai/order_stat_strings.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

#include "game/map/game_state.h"

// ike, whom an army's orders are about
Unit802BB9C4 *ArmyGetOrderHero(u8 *ARMY) {
  if (BMGetOrder((u8 *)&lbl_8033A708, *ARMY) == NULL) {
    return 0;
  }
  return UnitGetByPID(STR_PID_IKE);
}
