#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/proto/ai_functions.h"
#include "game/ai/ai_staff_table.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_functions.h"
#pragma use_lmw_stmw on

static inline u8 use_of(ItemRec *ITEM) { return ITEM ? ITEM->USE : ITEM_KIND_NONE; }
static inline u8 rank_of(ItemRec *ITEM) { return ITEM ? ITEM->RANK : 0; }

static inline Ent802995C0 *find_staff(Unit802995C0 *UNIT, ItemRec *ITEM) {
  if (UnitCanCast(UNIT, ITEM)) {
    Ent802995C0 *ENTRY;
    for (ENTRY = lbl_802995C0; ENTRY->item != NULL; ENTRY++) {
      if (ITEM == ENTRY->item && ENTRY->fn != NULL) return ENTRY;
    }
  }
  return NULL;
}

// uses the staff with the highest rank that has a target, healing staves left out
u8 AiUseOtherStaff(Unit802995C0 *UNIT, StealTargetPredicate FILTER) {
  Ent802995C0 *ENTRY;
  ItemRec *ITEM;
  ItemSlot *SLOT;
  u8 BEST;
  s32 i;
  if (UNIT->ST.SILENCE == 0) {
    BEST = 0;
    for (i = 0; i < 4; i++) {
      SLOT = UnitGetItem((Unit802BB9C4 *)UNIT, i);
      ITEM = SLOT->ITEM;
      if (ITEM == NULL) break;
      if (use_of(ITEM) == ITEM_USE_HEAL) continue;
      if (rank_of(ITEM) < BEST) continue;
      ENTRY = find_staff(UNIT, ITEM);
      if (ENTRY == NULL) continue;
      if (ENTRY->fn(UNIT, i, FILTER)) BEST = rank_of(SLOT->ITEM);
    }
  }
  return (u8)lbl_803353C0.doneS;
}
