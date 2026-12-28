#include "m2c/m2c_prelude.h"
#include "game/proto/unit_stats.h"
#include "game/proto/item.h"
#include "game/unit/unit_record.h"
#include "game/item/item_slot.h"
#include "game/map/game_state.h"
#include "game/proto/item_functions.h"
#pragma use_lmw_stmw on

// moves a weapon to the first slot, with -1 the equipped one. returns the slot of the equipped weapon after that, NULL without
// one
ItemSlot *UnitMoveWeaponFirst(Unit802BB9C4 *UNIT, s8 INDEX) {
  ItemSlot COPY[4];
  s32 COUNT;
  s32 i;
  s32 j;
  ItemSlot *SOURCE;
  ItemSlot *EQUIPPED;
#ifndef __MWERKS__
  EQUIPPED = NULL;
#endif

  if (INDEX < 0) {
    INDEX = UnitGetEquipWepI(UNIT);
  }
  if (INDEX < 0) {
    return NULL;
  }
  ItemSlotConstruct(&COPY[0]);
  ItemSlotConstruct(&COPY[1]);
  ItemSlotConstruct(&COPY[2]);
  ItemSlotConstruct(&COPY[3]);
  ItemAssign(&COPY[0], UnitGetItem(UNIT, INDEX));
  ItemSlotClear(UnitGetItem(UNIT, INDEX));
  for (i = 0, COUNT = 1; i < 4; i++) {
    if (UnitGetItem(UNIT, i)->ITEM != 0) {
      ItemAssign(&COPY[COUNT++], UnitGetItem(UNIT, i));
    }
  }
  for (j = 0, SOURCE = COPY; j < 4; j++, SOURCE++) {
    ItemAssign(&UNIT->ITEMS[(u8)j], SOURCE);
    if (UnitGetItem(UNIT, j)->ITEM != 0 && (UnitGetItem(UNIT, j)->EQUIPPED)) {
      EQUIPPED = UnitGetItem(UNIT, j);
    }
  }
  ItemSlotDestroy(&COPY[3], -1);
  ItemSlotDestroy(&COPY[2], -1);
  ItemSlotDestroy(&COPY[1], -1);
  ItemSlotDestroy(&COPY[0], -1);
  return EQUIPPED;
}
