#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"

// empties every unit record and puts all of them into the list of free ones
void UnitsInitialize(void) {
  s32 i;

  ForceInit(&lbl_802D4744[FACTION_PLAYER], 0);
  ForceInit(&lbl_802D4744[FACTION_ENEMY], 1);
  ForceInit(&lbl_802D4744[FACTION_THIRD], 2);
  ForceInit(&lbl_802D4744[FACTION_BROTHER], 3);
  ForceInit(&lbl_802D4744[FACTION_FREE], 4);
  ForceInit(&lbl_802D4744[FACTION_ABSENT], 5);
  ForceInit(&lbl_802D4744[FACTION_DEAD], 6);
  ForceInit(&lbl_802D4744[FACTION_FEIGNED_DEATH], 7);
  for (i = 0; i < 0x9F; i++) {
    UnitClear(&lbl_802BB9C4[i], i + 1);
    ForceAddUnit(&lbl_802D4744[FACTION_FREE], &lbl_802BB9C4[i]);
  }
}
