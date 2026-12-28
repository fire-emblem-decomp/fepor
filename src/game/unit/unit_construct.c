#include "m2c/m2c_prelude.h"
#include "game/item/item_slot.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"

#ifdef __MWERKS__
void *ItemSlotConstruct(void *);
ItemSlot *ItemSlotDestroy(ItemSlot *P, s16 F);
void __construct_array(void *, void *, void *, u32, u32);
#else
#include "game/item/item_slot_runtime.h"
#endif

// the constructor of a unit: eight empty item slots, no flags and nothing counted
Unit802BB9C4 *UnitConstruct(Unit802BB9C4 *UNIT) {
  UNIT->FLAGS = 0;
#ifdef __MWERKS__
  __construct_array(UNIT->ITEMS, ItemSlotConstruct, ItemSlotDestroy, 8, 4);
  __construct_array(&UNIT->ITEMS[4], ItemSlotConstruct, ItemSlotDestroy, 8, 4);
#else
  port_rt_construct_array(UNIT->ITEMS, port_construct_item_slot, port_destroy_item_slot, sizeof(ItemSlot), 8);
#endif
  UNIT->F228.RHYTHM = 0;
  UNIT->F228.KILLS = 0;
  UNIT->F228.CHAPTER_KILLS = 0;
  UNIT->F228.TILES_WALKED = 0;
  UNIT->F228.H230 = 0;
  UNIT->F228.H232 = 0;
  UNIT->F228.LAST_CHAPTER = 0;
  UNIT->F228.B235 = 0;
  return UNIT;
}
