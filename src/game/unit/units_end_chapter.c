#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"
#include "game/proto/unit_stats.h"
typedef struct Unit802BB9C4 Unit802BB9C4;

static inline void step1(void) {
  Unit802BB9C4 *u;
  Unit802BB9C4 *n;
  for (u = lbl_802D4744[FACTION_PLAYER].last; u != NULL; u = n) {
    n = u->PREV;
    UnitTransferToForceFirst(u, 5);
  }
}
static inline void step23(void) {
  s32 c;
  s32 i;
  UnitList802D4744 *q;
  Unit802BB9C4 *n;
  Unit802BB9C4 *u;
  Unit802BB9C4 *v;

  for (i = 0, u = lbl_802BB9C4, q = &lbl_802D4744[FACTION_FREE]; i < 0x9F; i++, u++) {
    if (u->PERSON) {
      c = u->GROUP->FACTION;
      if (c != 0 && c >= 0 && c < 4) {
        ForceRemoveUnit(&lbl_802D4744[c], u);
        UnitClear(u, -1);
        ForceAddUnit(q, u);
      }
    }
  }
  i = 0;
  for (v = lbl_802D4744[FACTION_ABSENT].first; v != NULL; v = n) {
    n = v->NEXT;
    UnitSetPosition(v, i % 16 * 4 + 1, i / 16 * 4 + 0x41);
    i++;
  }
}

// at the end of a chapter the player's units go to the absent list and the units of the other armies become free records
void UnitsEndChapter(void) {
  step1();
  step23();
  ForceInit(&lbl_802D4744[FACTION_PLAYER], 0);
  ForceInit(&lbl_802D4744[FACTION_ENEMY], 1);
  ForceInit(&lbl_802D4744[FACTION_THIRD], 2);
  ForceInit(&lbl_802D4744[FACTION_BROTHER], 3);
}
