#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/item_functions.h"
#include "game/battle/empty_weapon_slot.h"
#include "game/proto/item.h"

static inline void *weapon_of(Battle8033AEACSide *SIDE) {
  if (SIDE->USES_LEFT <= 0) {
    return &lbl_803754B8;
  }
  return &SIDE->WEAPON;
}

// takes one use off a side's weapon. a miss costs nothing, except with magic, staves and weapons that reach very far
void BattleSideWearWeapon(Battle8033AEACSide *SIDE) {
  if (SIDE->USES_LEFT > 0) {
    if ((*ItemGetFlags(weapon_of(SIDE)) & ITEM_INFINITY) == 0) {
      if (SIDE->STRIKE_RESULT != EV_MISS || ItemWearsOnMiss(*(void **)weapon_of(SIDE))) {
        SIDE->USES_LEFT--;
        if (SIDE->USES_LEFT == 0) {
          SIDE->BROKE = 1;
        }
      }
    }
  }
}
