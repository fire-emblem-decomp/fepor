#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/proto/ai_functions.h"
#include "game/ai/ai_staff_table.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_functions.h"

static inline u8 use_of(ItemRec *ITEM) { return ITEM ? ITEM->USE : ITEM_KIND_NONE; }
static inline u8 rank_of(ItemRec *ITEM) { return ITEM ? ITEM->RANK : 0; }

static inline Ent802995C0 *find_staff(Unit802995C0 *UNIT, ItemRec *ITEM) {
  Ent802995C0 *ENTRY;

  if (UnitCanCast(UNIT, ITEM)) {
    for (ENTRY = lbl_802995C0; ENTRY->item != NULL; ENTRY++) {
      if (ITEM == ENTRY->item && ENTRY->fn != NULL) {
        return ENTRY;
      }
    }
  }
  return NULL;
}

#pragma use_lmw_stmw on
// uses a staff: the healing staff with the highest rank that has a target, or the highest other one
u8 AiUseStaff(Unit802995C0 *UNIT, StealTargetPredicate FILTER) {
  ItemSlot *SLOT;
  ItemRec *ITEM;
  u8 HEALS;
  u8 BEST_HEALING;
  u8 BEST;
  s32 i;
  Ent802995C0 *ENTRY;

  if (!UNIT->ST.SILENCE) {
    HEALS = 0;
    BEST_HEALING = 0;
    BEST = 0;
    for (i = 0; i < 4; i++) {
      SLOT = UnitGetItem((Unit802BB9C4 *)UNIT, i);
      ITEM = SLOT->ITEM;
      if (ITEM == NULL) {
        break;
      }
      if (use_of(ITEM) == ITEM_USE_HEAL) {
        if (rank_of(ITEM) < BEST_HEALING) {
          continue;
        }
      } else {
        if (HEALS) {
          continue;
        }
        if (rank_of(ITEM) < BEST) {
          continue;
        }
      }
      ENTRY = find_staff(UNIT, ITEM);
      if (ENTRY != NULL && ENTRY->fn(UNIT, i, FILTER)) {
        if (use_of(SLOT->ITEM) == ITEM_USE_HEAL) {
          BEST_HEALING = rank_of(SLOT->ITEM);
          HEALS = 1;
        } else {
          BEST = rank_of(SLOT->ITEM);
        }
      }
    }
  }
  return (u8)lbl_803353C0.doneS;
}
