#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

// takes a skill out of a set
void UnitClrSkill(u32 *BITS, u8 SKILL) {
  s32 BIT = SKILL;
  if (BIT < 0) {
    return;
  }
  while (BIT >= 32) {
    BITS++;
    BIT -= 32;
  }
  *BITS &= ~(1 << BIT);
}
