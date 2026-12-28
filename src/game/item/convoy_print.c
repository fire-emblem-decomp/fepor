#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/item/convoy_strings.h"
#include "game/proto/debug_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/convoy_print.h"
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on

static inline u8 max_uses(const ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->COMBAT[ITEM_MAX_USES] : 0;
}

static inline s32 item_count(const ItemSlot *CONVOY) {
  s32 i;
  s32 COUNT = 0;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (CONVOY[i].ITEM != NULL) {
      COUNT++;
    }
  }
  return COUNT;
}

// the debug list of the convoy
void ConvoyPrint(ItemSlot *CONVOY) {
  s32 i;
  s32 COUNT;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (CONVOY[i].ITEM != NULL) {
      DebugPrint(STR_CONVOY_LINE, i, ItemSlotGetName(&CONVOY[i]), CONVOY[i].USES, max_uses(&CONVOY[i]));
    }
  }
  COUNT = item_count(CONVOY);
  DebugPrint(STR_CONVOY_COUNT, COUNT);
}
