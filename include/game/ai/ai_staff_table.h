// the 12-byte table at lbl_802995C0, ended by a zero entry. AiRodsInit fills item from key at startup,
// the three item-scan routines (AiUseOtherStaff, AiUseHealingStaff, AiUseStaff) call fn for the entry whose item matches
#ifndef GAME_AI_STAFF_TABLE_H
#define GAME_AI_STAFF_TABLE_H
#include "game/ai/steal_target_predicate.h"

#include "game/item/item_record.h"

#include "game/unit/unit_record.h"

typedef Unit802BB9C4 Unit802995C0;

typedef struct {
  void *key;
  ItemRec *item;
  u8 (*fn)(Unit802995C0 *, s32, StealTargetPredicate);
} Ent802995C0;

extern Ent802995C0 lbl_802995C0[];
#endif
