#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

// whether the player may pick this kind of weapon when a unit changes into the class, a "*" in the class data
s32 ClassMayPickWeaponKind(void *CLASS, u8 KIND) {
  return ((const Unit802BB9C4Class *)CLASS)->WEAPON_RANKS[KIND] == '*';
}
