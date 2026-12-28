#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/map_route.h"
#include "game/proto/unit_stats.h"
#include "game/item/item_record.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/battle/battle_record.h"
#include "game/proto/item_functions.h"
#include "game/proto/ai_search.h"
#pragma force_active off
#pragma use_lmw_stmw on

typedef ItemRec Item;

#include "game/battle/battle_target.h"

#include "game/ai/ai_threats.h"

extern u16 lbl_80375110;
extern u16 lbl_80375112;
extern const f32 lbl_80378440;

static inline Unit802BB9C4 *unit_by_id(u8 ID) { return ID ? &lbl_802BB9C4[ID - 1] : 0; }

static inline u8 max_range(Item *ITEM, Unit802BB9C4 *UNIT) {
  return ITEM != 0 ? ItemGetMaxRangeFor(ITEM, UNIT) : 0;
}

static inline const u16 *smaller_of(const u16 *A, const u16 *B) { return *B < *A ? B : A; }

static inline void set_up_battle(Unit802BB9C4 *UNIT, Unit802BB9C4 *ENEMY, s32 SLOT) {
  Tgt801A9EB0 ATTACKER;
  Tgt801A9EB0 DEFENDER;

  DEFENDER = lbl_8027C4E0;
  DEFENDER.UNIT = UNIT;
  DEFENDER.X = UNIT->X;
  DEFENDER.Y = UNIT->Y;
  DEFENDER.WEAPON_SLOT = ((u8 (*)(Unit802BB9C4 *))UnitGetEquipWepI)(UNIT);
  ATTACKER = lbl_8027C4D0;
  ATTACKER.UNIT = ENEMY;
  ATTACKER.X = ENEMY->X;
  ATTACKER.Y = ENEMY->Y;
  ATTACKER.WEAPON_SLOT = SLOT;
  BattleSetUpSides(&lbl_8033AEAC, &ATTACKER, &DEFENDER);
  BattleForecast((void *)&lbl_8033AEAC, (void *)0xF);
}

static inline s32 expected_damage(const Battle8033AEAC *BATTLE) {
  const Battle8033AEACSide *ATTACKER = &BATTLE->sides[0];
  const Battle8033AEACSide *DEFENDER = &BATTLE->sides[1];
  s32 VALUE;
  f32 HIT;
  VALUE = ATTACKER->attack - DEFENDER->defense;
  if (VALUE < 0) VALUE = 0;
  HIT = lbl_80378440 * ATTACKER->hit;
  if (ATTACKER->speed >= DEFENDER->speed + 4) {
    HIT = 1.0f - (1.0f - HIT) * (1.0f - HIT);
    VALUE = 2.0f * VALUE * HIT;
  } else {
    VALUE *= HIT;
  }
  return VALUE;
}

#pragma push
#pragma opt_common_subs off
#pragma fp_contract off
// lists the enemies that threaten a unit, with the damage each has to be expected to do with its best weapon for one tile
// and its best one for a longer range. the list ends with an empty entry
void AiListThreats(Unit802BB9C4 *UNIT) {
  Item **RANGED;
  Item **MELEE;
  s32 X;
  Unit802BB9C4 *ENEMY;
  BattleEntry803355E0 *ENTRY;
  s32 i;
  Map802D49F8 *MAP;
  Item **SLOT;
  s32 Y;
  s32 MELEE_SLOT;
  s32 RANGED_SLOT;
  u8 ID;
  u16 MELEE_DAMAGE;
  u16 RANGED_DAMAGE;

  ENTRY = AiThreats;
  MAP = &lbl_802D49F8;
  for (Y = MAP->MIN_Y; Y <= MAP->MAX_Y - 1; Y++) {
    for (X = MAP->MIN_X; X <= MAP->MAX_X - 1; X++) {
      ID = MAP->units[(s8)X + ((s8)Y * 64)];
      if (ID == 0) continue;
      ENEMY = unit_by_id(ID);
      if ((u8)ForceGetRelation(UNIT->GROUP, ENEMY->GROUP) != RELATION_HOSTILE) continue;
      if (ENEMY->FLAGS & 0x9D) continue;
      MELEE_SLOT = -1;
      MELEE = 0;
      RANGED_SLOT = -1;
      RANGED = 0;
      for (i = 0; i < 4; i++) {
        SLOT = (Item **)UnitGetItem(ENEMY, i);
        if (*SLOT == 0) break;
        if (!(u8)UnitCanWield(ENEMY, *SLOT)) continue;
        if (max_range(*SLOT, ENEMY) > 1) {
          if (RANGED == 0 || max_range(*SLOT, ENEMY) > max_range(*RANGED, ENEMY) ||
              (max_range(*SLOT, ENEMY) == max_range(*RANGED, ENEMY) && (u8)ItemSlotGetMight((ItemSlot *)SLOT) > (u8)ItemSlotGetMight((ItemSlot *)RANGED))) {
            RANGED = SLOT;
            RANGED_SLOT = i;
          }
        } else {
          if (MELEE == 0 || (u8)ItemSlotGetMight((ItemSlot *)SLOT) > (u8)ItemSlotGetMight((ItemSlot *)MELEE)) {
            MELEE = SLOT;
            MELEE_SLOT = i;
          }
        }
      }
      if (MELEE == 0 && RANGED == 0) continue;
      MELEE_DAMAGE = 0;
      RANGED_DAMAGE = 0;
      if (MELEE && (u8)AiUnitsCanMeet(ENEMY, UNIT, (void **)MELEE) == 1) {
        set_up_battle(UNIT, ENEMY, MELEE_SLOT);
        MELEE_DAMAGE = expected_damage(&lbl_8033AEAC);
        if (MELEE_DAMAGE == 0) {
          MELEE_SLOT = -1;
        }
      }
      if (RANGED && (u8)AiUnitsCanMeet(ENEMY, UNIT, (void **)RANGED) == 1) {
        set_up_battle(UNIT, ENEMY, RANGED_SLOT);
        RANGED_DAMAGE = expected_damage(&lbl_8033AEAC);
        if (RANGED_DAMAGE == 0) {
          RANGED_SLOT = -1;
        }
      }
      if (MELEE_DAMAGE == 0 && RANGED_DAMAGE == 0) continue;
      ENTRY->UNIT = ENEMY;
      ENTRY->A = MELEE_SLOT;
      ENTRY->B = RANGED_SLOT;
      ENTRY->VA = *smaller_of(&MELEE_DAMAGE, &lbl_80375110);
      ENTRY->VB = *smaller_of(&RANGED_DAMAGE, &lbl_80375112);
      ENTRY++;
    }
  }
  ENTRY->UNIT = 0;
  AiThreatNext = AiThreats;
  MapFillGrid(&lbl_802D49F8, 7, 0);
}
#pragma pop
