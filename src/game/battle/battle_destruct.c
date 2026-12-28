#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/battle_functions.h"
#include "game/proto/battle_side_clear.h"

#ifdef __MWERKS__
void *ItemSlotDestroy(void *SLOT, s32 FLAGS);
void __dl__FPv(void *MEMORY);
void __destroy_arr(void *ARRAY, void *(*DESTROY)(void *, s32), u32 SIZE, u32 COUNT);

// every class below the unit asks for it once more
static inline void destroy_side(Battle8033AEACSide *SIDE) {
  if (SIDE != NULL) {
    BattleSideClear(SIDE);
    ItemSlotDestroy(&SIDE->HELD, -1);
    ItemSlotDestroy(&SIDE->WEAPON, -1);
    if (SIDE != NULL) {
      if (SIDE != NULL) {
        if (SIDE != NULL) {
          if (SIDE != NULL) {
            if (SIDE != NULL) {
              if (SIDE != NULL) {
                if (SIDE != NULL) {
                  __destroy_arr(&SIDE->unit.ITEMS[4], ItemSlotDestroy, 8, 4);
                  __destroy_arr(&SIDE->unit.ITEMS[0], ItemSlotDestroy, 8, 4);
                }
              }
            }
          }
        }
      }
    }
  }
}

// the destructor of a battle
Battle8033AEAC *BattleDestruct(Battle8033AEAC *BATTLE, s16 FLAGS) {
  if (BATTLE != NULL) {
    destroy_side(&BATTLE->sides[2]);
    destroy_side(&BATTLE->sides[1]);
    destroy_side(&BATTLE->sides[0]);
    if (FLAGS > 0) {
      __dl__FPv(BATTLE);
    }
  }
  return BATTLE;
}
#else
#include "game/battle/battle_runtime.h"
#include "game/item/item_slot_runtime.h"

void port_battle_destroy_side(Battle8033AEACSide *SIDE) {
  BattleSideClear(SIDE);
  ItemSlotDestroy(&SIDE->HELD, -1);
  ItemSlotDestroy(&SIDE->WEAPON, -1);
  port_rt_destroy_arr(&SIDE->unit.ITEMS[4], port_destroy_item_slot, sizeof(ItemSlot), 4);
  port_rt_destroy_arr(&SIDE->unit.ITEMS[0], port_destroy_item_slot, sizeof(ItemSlot), 4);
}

Battle8033AEAC *BattleDestruct(Battle8033AEAC *BATTLE, s16 FLAGS) {
  if (BATTLE != NULL) {
    for (int i = 2; i >= 0; --i) {
      port_battle_destroy_side(&BATTLE->sides[i]);
    }
    if (FLAGS > 0) {
      __dl__FPv(BATTLE);
    }
  }
  return BATTLE;
}
#endif
