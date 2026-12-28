#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/unit_stats.h"

// hit rate of a status staff: 5 for each point of magic over the target's resistance, the user's skill and 30, less 2 per
// tile
u8 UnitGetStaffHitRate(void *USER, void *TARGET) {
  s32 POWER = (UnitGetMpow(USER) - UnitGetMdef(TARGET)) * 5;
  s32 SKILL = UnitGetTech(USER);
  u8 DISTANCE = UnitGetDistance(USER, TARGET);
  s32 RATE = POWER + SKILL;
  RATE = RATE + 30 - DISTANCE * 2;
  if (RATE > 100) {
    RATE = 100;
  }
  if (RATE < 0) {
    RATE = 0;
  }
  return RATE;
}
