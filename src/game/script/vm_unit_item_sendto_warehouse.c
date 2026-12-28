#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#include "game/map/game_state.h"
#include "game/item/convoy_items.h"
u8 BMHasConvoy(void *);
void UnitDelItem(Unit802BB9C4 *, s32);

#ifdef __MWERKS__
// the native call passes the slot as a byte
#define SLOT_AT(UNIT, SLOT) (*(ItemSlot *(*)(Unit802BB9C4 *, s8))&UnitGetItemChecked)((UNIT), (SLOT))
#else
#define SLOT_AT(UNIT, SLOT) UnitGetItemChecked((UNIT), (SLOT))
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// script call UnitItemSendtoWarehouse: sends one item to the convoy
s32 vm_UnitItemSendtoWarehouse(u8 UNIT_ID, s8 SLOT_INDEX) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  ItemSlot *I;

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  if (!BMHasConvoy(&lbl_8033A708)) {
    return 0;
  }
  I = SLOT_AT(UNIT, SLOT_INDEX);
  if (I->ITEM == NULL) {
    return 0;
  }
  ConvoyAddOrReplace(CONVOY_ITEMS, I);
  UnitDelItem(UNIT, SLOT_INDEX);
  return 1;
}
