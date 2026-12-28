#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/ai_danger.h"
#include "game/map/game_state.h"
#include "game/ai/ai_state.h"
#include "game/unit/unit_lists.h"

void AiSort(void **, void **, s32 (*)(void *, void *));

#pragma opt_common_subs off
// works out the danger on the map for the army and lists its units in the order of their turns
void AiListUnitsInOrder(void) {
  void **LIST;
  s32 COUNT;

  AiFillArmyDanger(&lbl_802D4744[lbl_8033A708.PHASE]);
  COUNT = AiSetTurnOrder();
  LIST = (void **)(lbl_803353C0.units);
  AiSort(LIST, LIST + COUNT, AiUnitGoesBefore);
  LIST[COUNT] = NULL;
  lbl_803353C0.iter = LIST;
}
