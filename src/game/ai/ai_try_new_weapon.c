#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/ai/ai_attack_targets.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/ai/ai_attack_functions.h"
#include "game/map/mind_ids.h"
#include "game/proto/item_functions_apart.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_stats.h"
#include "game/proto/item.h"
#include "game/proto/ai_try_new_weapon.h"
#pragma force_active off
#ifdef __MWERKS__
void BattleSetUpSides(Battle8033AEAC *BATTLE, Tgt801A9EB0 *ATTACKER, Tgt801A9EB0 *DEFENDER);
void BattleForecast(void *BATTLE, u8 MIND);
#define BATTLE_MIND(MIND) (MIND)
#else
#include "game/proto/battle_functions.h"
#define BATTLE_MIND(MIND) ((void *)(sptr)(MIND))
#endif

static inline void set_up_battle(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET, ItemSlot *WEAPON) {
  Tgt801A9EB0 DEFENDER;
  Tgt801A9EB0 ATTACKER;

  DEFENDER = lbl_8027C1F4;
  DEFENDER.UNIT = TARGET->UNIT;
  DEFENDER.X = DEFENDER.UNIT->UX;
  DEFENDER.Y = DEFENDER.UNIT->UY;
  DEFENDER.WEAPON_SLOT = ((u8 (*)(Unit802BB9C4 *))UnitGetEquipWepI)(DEFENDER.UNIT);
  ATTACKER = lbl_8027C1E4;
  ATTACKER.UNIT = UNIT;
  ATTACKER.X = TARGET->X;
  ATTACKER.Y = TARGET->Y;
  ATTACKER.ITEM = WEAPON;
  BattleSetUpSides(&lbl_8033AEAC, &ATTACKER, &DEFENDER);
}

// scores an attack with a weapon the unit doesn't have in a slot, TARGET names it by its item number
#pragma force_active on
s32 AiTryNewWeapon(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET) {
  ItemSlot WEAPON;
  ItemSlotConstruct(&WEAPON);
  ItemSlotSetItem(&WEAPON, ItemGetByIndex(TARGET->WEAPON));
  set_up_battle(UNIT, TARGET, &WEAPON);
  BattleForecast(&lbl_8033AEAC, BATTLE_MIND(lbl_802F99A8.MODE == MIND_GAMBLE ? MIND_GAMBLE : MIND_ATTACK));
  AiScoreNewWeapon(UNIT, TARGET);
  ItemSlotDestroy(&WEAPON, -1);
  return 1;
}
