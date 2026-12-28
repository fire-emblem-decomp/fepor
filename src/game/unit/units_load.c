#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_lookup.h"

static inline void empty_records(UnitList802D4744 *FREE) {
  s32 i;
  for (i = 0; i < UNIT_IDS; i++) {
    UnitClear(&lbl_802BB9C4[i], i + 1);
    ForceAddUnit(FREE, &lbl_802BB9C4[i]);
  }
}

static inline void read_records(UnitList802D4744 *FREE, sptr SAVE) {
  s32 i;
  for (i = 0; i < UNIT_IDS; i++) {
    ForceRemoveUnit(FREE, &lbl_802BB9C4[i]);
    if (!(u8)UnitLoad(&lbl_802BB9C4[i], (void *)SAVE)) {
      ForceAddUnit(FREE, &lbl_802BB9C4[i]);
    }
  }
}

#pragma use_lmw_stmw on
// reads all units from a save. a unit comes with its neighbours in its list, so only the ends of the lists are missing, and the
// units that are alone in theirs
void UnitsLoad(void *SAVE) {
  s32 i;

  ForceInit(&lbl_802D4744[FACTION_PLAYER], FACTION_PLAYER);
  ForceInit(&lbl_802D4744[FACTION_ENEMY], FACTION_ENEMY);
  ForceInit(&lbl_802D4744[FACTION_THIRD], FACTION_THIRD);
  ForceInit(&lbl_802D4744[FACTION_BROTHER], FACTION_BROTHER);
  ForceInit(&lbl_802D4744[FACTION_FREE], FACTION_FREE);
  ForceInit(&lbl_802D4744[FACTION_ABSENT], FACTION_ABSENT);
  ForceInit(&lbl_802D4744[FACTION_DEAD], FACTION_DEAD);
  ForceInit(&lbl_802D4744[FACTION_FEIGNED_DEATH], FACTION_FEIGNED_DEATH);
  empty_records(&lbl_802D4744[FACTION_FREE]);
  read_records(&lbl_802D4744[FACTION_FREE], (sptr)SAVE);
  for (i = 0; i < 8; i++) {
    if (i != FACTION_FREE) {
      ForceFindEnds(&lbl_802D4744[i]);
    }
  }
  for (i = 0; i < UNIT_IDS; i++) {
    if (lbl_802BB9C4[i].PREV == NULL && lbl_802BB9C4[i].NEXT == NULL) {
      ForceAddUnit(&lbl_802D4744[lbl_802BB9C4[i].GROUP->FACTION], &lbl_802BB9C4[i]);
    }
  }
}
