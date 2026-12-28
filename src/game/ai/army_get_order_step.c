#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/map/game_state.h"

// the step of a unit's turn that carries out the order of its army (AiStepFollowOrder), 0 when it stays where it is. 8 is no step
// there: the units act as they like
u8 ArmyGetOrderStep(u8 *ARMY) {
  u8 *ORDER = BMGetOrder((u8 *)&lbl_8033A708, *ARMY);

  if (ORDER == NULL) {
    return 0;
  }
  switch (*ORDER) {
  case ORDER_NOTHING:
    return 0;
  case ORDER_ENTRUST:
    return 8;
  case ORDER_FOLLOW:
    return 7;
  case ORDER_MOVE:
    return 4;
  case ORDER_SAFETY:
    return 5;
  }
  return 0;
}
