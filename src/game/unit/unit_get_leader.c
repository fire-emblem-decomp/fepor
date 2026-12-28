#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/army.h"
#include "game/unit/unit_record.h"

typedef struct {
  u8 pad[8];
  u8 F8;
} Cls;

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// the leader of a unit's side: same faction and affiliation, alive, with the leader mark of the placement file
Unit802BB9C4 *UnitGetLeader(Unit802BB9C4 *UNIT) {
  u8 TABLE[0x10];
  s32 i;
  Unit802BB9C4 *LEADER;

  FactionMaskForQuery(5, TABLE);
  for (i = 1; i < 0xa0; i++) {
    LEADER = unit_by_id(i);
    if (LEADER->PERSON == NULL) continue;
    if (TABLE[LEADER->GROUP->FACTION] == 0) continue;
    if (!(LEADER->FLAGS & UNIT_LEADER)) continue;
    if (LEADER->FLAGS & UNIT_DEAD) continue;
    if (LEADER->GROUP != UNIT->GROUP) continue;
    if (UNIT->AFFILIATION != LEADER->AFFILIATION) continue;
    return LEADER;
  }
  return NULL;
}
