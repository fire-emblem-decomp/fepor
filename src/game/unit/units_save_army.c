#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/proto/army.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"

#ifdef __MWERKS__
void ItemSlotDestroy(void *arg0, s32 arg1);
void __destroy_arr(void *, void (*)(void *, s32), u32, u32);
#else
#include "game/item/item_slot_runtime.h"
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : NULL;
}

#pragma use_lmw_stmw on
// writes the player's units into a save from the base before a chapter (F55 of lbl_8033A708), with an empty record for everyone
// else. units of the other armies that only seem to die (SID_TEMP_ON_DIE) are kept, they go into the list of
// FACTION_FEIGNED_DEATH for it and back
void UnitsSaveArmy(sptr SAVE) {
  Unit802BB9C4 EMPTY;
  Unit802BB9C4 *KEPT[8];
  u8 FACTIONS[8];
  u8 WANTED[8];
  Unit802BB9C4 *UNIT;
  u8 *FACTION;
  Unit802BB9C4 **NEXT;
  Unit802BB9C4 **MOVED;
  s32 COUNT;
  s32 i;
  s32 j;

  COUNT = 0;
  FactionMaskSet(0, 1, 1, 1, 0, 0, 0, 0, WANTED);
  MOVED = KEPT;
  NEXT = MOVED;
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] && UnitTstSkill(UNIT->SKILLS, SID_TEMP_ON_DIE)) {
      *NEXT++ = UNIT;
      FACTIONS[COUNT++] = UNIT->GROUP->FACTION;
      UnitTransferToForce(UNIT, FACTION_FEIGNED_DEATH);
    }
  }
  UnitConstruct(&EMPTY);
  UnitClear(&EMPTY, -1);
  for (i = 0; i < 0x9F; i++) {
    switch (lbl_802BB9C4[i].GROUP->FACTION) {
    case FACTION_PLAYER:
    case FACTION_ABSENT:
    case FACTION_DEAD:
    case FACTION_FEIGNED_DEATH:
      UnitSave(&lbl_802BB9C4[i], (void *)SAVE);
      break;
    case FACTION_ENEMY:
    case FACTION_THIRD:
    case FACTION_BROTHER:
    case FACTION_FREE:
      UnitSave(&EMPTY, (void *)SAVE);
      break;
    }
  }
  for (FACTION = FACTIONS, j = 0; j < COUNT; j++) {
    UnitTransferToForce(*MOVED, *FACTION);
    FACTION++;
    MOVED++;
  }
#ifdef __MWERKS__
  __destroy_arr(&EMPTY.ITEMS[4], ItemSlotDestroy, 8, 4);
  __destroy_arr(EMPTY.ITEMS, ItemSlotDestroy, 8, 4);
#else
  port_rt_destroy_arr(EMPTY.ITEMS, port_destroy_item_slot, sizeof(ItemSlot), 8);
#endif
}
