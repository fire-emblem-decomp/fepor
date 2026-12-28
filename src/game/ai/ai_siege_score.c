#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_object_find.h"
#include "game/proto/unit_stats.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/map/map_objects_list.h"
#include "game/ai/ai_attack_targets.h"
#include "game/ai/ai_attack_functions.h"
#ifdef __MWERKS__
void BattleSetUpSides(Battle8033AEAC *BATTLE, Tgt801A9EB0 *ATTACKER, Tgt801A9EB0 *DEFENDER);
void BattleForecast(void *BATTLE, u8 MIND);
#define BATTLE_MIND(MIND) (MIND)
#else
#include "game/proto/battle_functions.h"
#define BATTLE_MIND(MIND) ((void *)(sptr)(MIND))
#endif

PORT_C_ENTRY EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 TYPE);

// scores an attack with the shooter that stands on the chosen tile
PORT_C_ENTRY s32 AiSiegeScore(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET) {
  Tgt801A9EB0 ATTACKER;
  Tgt801A9EB0 DEFENDER;
  EvEntry80335B58 *SHOOTER;

  SHOOTER = MapObjectFind(&MAP_OBJECTS, TARGET->X, TARGET->Y, MAP_EVENT_SHOOTER);
  DEFENDER = lbl_8027C1D4;
  DEFENDER.UNIT = TARGET->UNIT;
  DEFENDER.X = DEFENDER.UNIT->UX;
  DEFENDER.Y = DEFENDER.UNIT->UY;
  DEFENDER.WEAPON_SLOT = UnitGetEquipWepI(DEFENDER.UNIT);
  ATTACKER = lbl_8027C1C4;
  ATTACKER.UNIT = UNIT;
  ATTACKER.X = TARGET->X;
  ATTACKER.Y = TARGET->Y;
  ATTACKER.ITEM = MapShooterWeapon(SHOOTER);
  BattleSetUpSides(&lbl_8033AEAC, &ATTACKER, &DEFENDER);
  BattleForecast(&lbl_8033AEAC, BATTLE_MIND(lbl_802F99A8.MODE == MIND_GAMBLE ? MIND_GAMBLE : MIND_ATTACK));
  AiScoreShooter(UNIT, TARGET);
  return 1;
}
