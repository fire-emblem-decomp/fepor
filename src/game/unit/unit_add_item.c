#include "m2c/m2c_prelude.h"
#include "game/proto/unit_add_item.h"
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/item/item_slot.h"
#include "game/map/game_state.h"
#include "game/proto/unit_functions.h"
#pragma force_active off

#pragma push
#pragma cplusplus on
#include "game/proto/unit_functions.h"
struct Tmp;

// a slot for the time of a function
struct Tmp {
  ItemSlot VALUE;
  Tmp() { ItemSlotConstruct(&VALUE); }
  ~Tmp() { ItemSlotDestroy(&VALUE, -1); }
};

#pragma force_active on
// gives a unit a new item by its id, 0 when it has no free slot for it
extern "C" s32 UnitAddItem(Unit802BB9C4 *UNIT, sptr IID) {
  Tmp ITEM;
  ItemSlotSetByIID(&ITEM.VALUE, (void *)IID);
  return UnitGiveItem(UNIT, &ITEM.VALUE);
}
#pragma pop
