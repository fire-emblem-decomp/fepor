#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

u32 *UnitGetItem(void *, s32);

// how many of the four weapon slots are in use
u8 UnitGetWeaponCount(void *UNIT) {
  u8 COUNT = 0;
  s32 i;

  for (i = 0; i < 4; i++) {
    if (*UnitGetItem(UNIT, i) != 0) {
      COUNT++;
    }
  }
  return COUNT;
}
