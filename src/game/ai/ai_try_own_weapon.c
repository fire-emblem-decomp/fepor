#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/ai/ai_attack_functions.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/battle/battle_target.h"
#include "game/proto/unit_stats.h"

// scores an attack from the chosen tile with a weapon of the unit
s32 AiTryOwnWeapon(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET) {
  Tgt801A9EB0 ATTACKER;
  Tgt801A9EB0 DEFENDER;

  DEFENDER = lbl_8027C1B4;
  DEFENDER.UNIT = TARGET->UNIT;
  DEFENDER.X = DEFENDER.UNIT->UX;
  DEFENDER.Y = DEFENDER.UNIT->UY;
  DEFENDER.WEAPON_SLOT = ((u8 (*)(Unit802BB9C4 *))UnitGetEquipWepI)(DEFENDER.UNIT);
  ATTACKER = lbl_8027C1A4;
  ATTACKER.UNIT = UNIT;
  ATTACKER.X = TARGET->X;
  ATTACKER.Y = TARGET->Y;
  ATTACKER.WEAPON_SLOT = TARGET->WEAPON;
  BattleSetUpSides(&lbl_8033AEAC, &ATTACKER, &DEFENDER);
  BattleForecast(&lbl_8033AEAC, (void *)(uptr)lbl_802F99A8.MODE);
  AiScoreOwnWeapon(UNIT, TARGET);
  return 1;
}
