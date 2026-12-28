#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/empty_weapon_slot.h"

// the weapon a side fights with, an empty slot once its uses ran out
ItemSlot *BattleSideGetWeapon(Battle8033AEACSide *SIDE) {
  if (SIDE->USES_LEFT <= 0) {
    return &lbl_803754B8;
  }
  return &SIDE->WEAPON;
}
