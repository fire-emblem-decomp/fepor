#include "m2c/m2c_prelude.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_attack_functions.h"
#include "game/ai/ai_siege_target.h"
#include "game/unit/unit_record.h"
// scores an attack from one given tile, 0 when the target is out of reach there
s32 AiTryFromTile(Unit802BB9C4 *UNIT, s32 X, s32 Y, AiSiegeTarget *TARGET) {
  if (lbl_802D49F8.REACH[(s8)X + (s8)Y * 64] == 0) {
    return 0;
  }
  TARGET->X = X;
  TARGET->Y = Y;
  return AiTryOwnWeapon(UNIT, TARGET);
}
