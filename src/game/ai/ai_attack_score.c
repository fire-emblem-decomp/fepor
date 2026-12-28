#include "m2c/m2c_prelude.h"
#include "game/ai/ai_map_bounds.h"
#include "game/ai/ai_attack_functions.h"
#include "game/map/game_state.h"
#include "game/ai/ai_siege_offsets.h"
#include "game/battle/battle_record.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"
#include "game/item/item_ids.h"
#include "game/item/item_record.h"
#include "game/map/map_grids.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/ai_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/proto/ai_danger.h"
#pragma force_active on
#pragma defer_codegen on
#pragma use_lmw_stmw on
// for with_gain
#pragma inline_max_size(2000)

// how much a unit of the game wants to make an attack, from the values of the battle in lbl_8033AEAC

#ifdef PORT_GAME_SDK
s32 abs(s32 VALUE);
f64 pow(f64 BASE, f64 POWER);
#endif

// how much more a blow counts that takes the last hp
#define KILLS 50

// the most AiExpectDamageDone and AiExpectDamageTaken take off for the other one's damage
extern s32 AiMostDamageTaken;
extern s32 AiMostDamageDone;

// a chance to hit as the calculation sees it. IS_OPTIMISTIC takes the square root, so even a poor chance counts, else it is the
// third power and only a near certain one does
static inline f32 believed_chance(u8 IS_OPTIMISTIC, f32 CHANCE) {
  if (CHANCE > 1.0f) {
    CHANCE = 1.0f;
  }
  if (CHANCE < 0.0f) {
    CHANCE = 0.0f;
  }
  if (IS_OPTIMISTIC) {
    return pow(CHANCE, 0.5);
  }
  return pow(CHANCE, 3.0);
}

#pragma push
#pragma auto_inline off
f32 AiBelievedChance(u8 IS_OPTIMISTIC, f32 CHANCE) {
  return believed_chance(IS_OPTIMISTIC, CHANCE);
}
#pragma pop

static inline f32 squared(f32 VALUE) {
  return VALUE * VALUE;
}

static inline const s32 *smaller(const s32 *A, const s32 *B) {
  return *B < *A ? B : A;
}

static inline s32 at_most(s32 VALUE, const s32 *LIMIT) {
  return *smaller(&VALUE, LIMIT);
}

// the damage the attacker has to expect back, without the weight of the behaviour
static inline s32 damage_taken(Battle8033AEAC *BATTLE) {
  Battle8033AEACSide *ATTACKER;
  s32 DAMAGE;
  Battle8033AEACSide *TARGET;
  ATTACKER = BattleAttacker(BATTLE);
  TARGET = BattleDefender(BATTLE);
  DAMAGE = 0;
  if ((u8)AiWeaponReachesUnit(&TARGET->unit, &ATTACKER->unit, BattleSideGetWeapon(TARGET)) && ItemSlotFilled(BattleSideGetWeapon(TARGET))) {
    s32 FASTER = BattleSideSpeed(ATTACKER) + FOLLOW_UP_SPEED <= BattleSideSpeed(TARGET);
    u8 TWICE = FASTER | (u8)(AiFlagsTest(ItemGetFlags(BattleSideGetWeapon(TARGET)), ITEM_TWICE) != 0);
    f32 HIT;
    DAMAGE = BattleSideAttack(TARGET) - BattleSideDefense(ATTACKER);
    if (DAMAGE < 0) DAMAGE = 0;
    HIT = 0.01f * BattleSideHit(TARGET);
    if (TWICE) {
      DAMAGE = 2.0f * DAMAGE * AiBelievedChance(0, 1.0f - squared(1.0f - HIT));
    } else {
      DAMAGE = DAMAGE * AiBelievedChance(0, HIT);
    }
  }
  if ((s8)UnitGetHPLeft(&ATTACKER->unit) <= DAMAGE) DAMAGE += KILLS;
  return at_most(DAMAGE, &AiMostDamageTaken);
}

// the damage the attacker can expect to do: attack less defense, twice that for a second strike, times a high view of the
// chance to hit. 50 more when it kills the target. IS_WEIGHTED multiplies by the behaviour's weight, and when nothing is left then
// the damage that comes back counts against the attack
#pragma push
#pragma auto_inline off
#pragma opt_lifetimes off
s32 AiExpectDamageDone(AiMoveType *BEHAVIOUR, u8 IS_WEIGHTED) {
  Battle8033AEACSide *ATTACKER;
  Battle8033AEACSide *TARGET;
  s32 FASTER;
  u8 TWICE;
  s32 DAMAGE;
  f32 HIT;
  ATTACKER = &lbl_8033AEAC.sides[0];
  TARGET = &lbl_8033AEAC.sides[1];
  FASTER = ATTACKER->speed >= TARGET->speed + FOLLOW_UP_SPEED;
  TWICE = FASTER | (u8)((*ItemGetFlags(BattleSideGetWeapon(ATTACKER)) & ITEM_TWICE) != 0);
  DAMAGE = ATTACKER->attack - TARGET->defense;
  if (DAMAGE < 0) DAMAGE = 0;
  HIT = 0.01f * ATTACKER->hit;
  if (TWICE) {
    DAMAGE = 2.0f * DAMAGE * believed_chance(1, 1.0f - squared(1.0f - HIT));
  } else {
    DAMAGE = DAMAGE * believed_chance(1, HIT);
  }
  if (IS_WEIGHTED) {
    DAMAGE = 0.03125f * ((f32)DAMAGE * (f32)(s8)BEHAVIOUR->META[1]);
    if (DAMAGE <= 0) {
      DAMAGE = -damage_taken(&lbl_8033AEAC);
    }
  }
  if (TARGET->unit.HP <= DAMAGE) DAMAGE += KILLS;
  return DAMAGE;
}
#pragma pop

static inline u8 min_range(void *ITEM) {
  if (ITEM != NULL) {
    return ((const ItemRec *)ITEM)->COMBAT[5];
  }
  return 0;
}

static inline u8 max_range(void *ITEM, Battle8033AEACSide *SIDE) {
  if (ITEM != NULL) {
    return (s32)ItemGetMaxRangeFor(ITEM, (Unit802BB9C4 *)SIDE);
  }
  return 0;
}

static inline u8 is_in_range(Battle8033AEACSide *SIDE, Battle8033AEACSide *TARGET, ItemSlot *WEAPON) {
  s8 X0 = SIDE->unit.X;
  s32 MIN;
  s32 DISTANCE;
  s8 X1 = TARGET->unit.X;
  s32 MAX;
  u8 REACHES;

  DISTANCE = (abs)(X0 - X1) + (abs)(SIDE->unit.Y - TARGET->unit.Y);
  MIN = min_range(WEAPON->ITEM);
  MAX = max_range(WEAPON->ITEM, SIDE);
  REACHES = 0;
  if (MIN <= DISTANCE && DISTANCE <= MAX) REACHES = 1;
  return REACHES;
}

// the original keeps the speed that a second strike needs in the place of BEHAVIOUR, which has done its work by then
#ifdef __MWERKS__
typedef AiMoveType *SpeedPlace;
#define SPEED_PLACE(SPEED) (&BEHAVIOUR)
#else
typedef sptr SpeedPlace;
#define SPEED_PLACE(SPEED) (&SPEED)
#endif

// the damage the attacker can expect to do, without the weight of the behaviour
static inline s32 damage_done(Battle8033AEAC *BATTLE, SpeedPlace *NEEDED) {
  Battle8033AEACSide *ATTACKER;
  s32 DAMAGE;
  u8 TWICE;
  Battle8033AEACSide *TARGET;
  f32 HIT;
  ATTACKER = BattleAttacker(BATTLE);
  TARGET = BattleDefender(BATTLE);
  *NEEDED = (SpeedPlace)(BattleSideSpeed(TARGET) + FOLLOW_UP_SPEED);
  DAMAGE = (sptr)*NEEDED <= BattleSideSpeed(ATTACKER);
  TWICE = DAMAGE | (u8)(AiFlagsTest(ItemGetFlags(BattleSideGetWeapon(ATTACKER)), ITEM_TWICE) != 0);
  DAMAGE = BattleSideAttack(ATTACKER) - BattleSideDefense(TARGET);
  if (DAMAGE < 0) DAMAGE = 0;
  HIT = 0.01f * BattleSideHit(ATTACKER);
  if (TWICE) {
    DAMAGE = 2.0f * DAMAGE * AiBelievedChance(1, 1.0f - squared(1.0f - HIT));
  } else {
    DAMAGE = DAMAGE * AiBelievedChance(1, HIT);
  }
  if ((s8)UnitGetHPLeft(&TARGET->unit) <= DAMAGE) DAMAGE += KILLS;
  return at_most(DAMAGE, &AiMostDamageDone);
}

// the damage the attacker has to expect back: attack less defense, twice that for a second strike, times a low view of the
// chance to hit. 50 more when it would kill the attacker. IS_WEIGHTED multiplies by the behaviour's weight, and when nothing is left
// then the damage that is done counts as less than none
#pragma push
#pragma auto_inline off
#pragma opt_lifetimes off
s32 AiExpectDamageTaken(AiMoveType *BEHAVIOUR, u8 IS_WEIGHTED) {
  Battle8033AEACSide *ATTACKER = &lbl_8033AEAC.sides[0];
  Battle8033AEACSide *TARGET = &lbl_8033AEAC.sides[1];
  s32 DAMAGE = 0;
#ifndef __MWERKS__
  SpeedPlace SPEED;
#endif

  if (is_in_range(TARGET, ATTACKER, BattleSideGetWeapon(TARGET)) && BattleSideGetWeapon(TARGET)->ITEM != NULL) {
    s32 FASTER = ATTACKER->speed + FOLLOW_UP_SPEED <= TARGET->speed;
    u8 TWICE = FASTER | (u8)((*ItemGetFlags(BattleSideGetWeapon(TARGET)) & ITEM_TWICE) != 0);
    f32 HIT;
    DAMAGE = TARGET->attack - ATTACKER->defense;
    if (DAMAGE < 0) DAMAGE = 0;
    HIT = 0.01f * TARGET->hit;
    if (TWICE) {
      DAMAGE = 2.0f * DAMAGE * believed_chance(0, 1.0f - squared(1.0f - HIT));
    } else {
      DAMAGE = DAMAGE * believed_chance(0, HIT);
    }
  }
  if (IS_WEIGHTED) {
    DAMAGE = 0.03125f * ((f32)DAMAGE * (f32)BEHAVIOUR->WEIGHTS[AI_WEIGHT_DAMAGE_TAKEN]);
    if (DAMAGE <= 0) {
      DAMAGE = -damage_done(&lbl_8033AEAC, SPEED_PLACE(SPEED));
    }
  }
  if (ATTACKER->unit.HP <= DAMAGE) DAMAGE += KILLS;
  return DAMAGE;
}
#pragma pop

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

static inline u8 outside(s16 X, s16 Y) {
  return (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) ? OUTSIDE : INSIDE;
}

static inline u8 is_hostile(Unit802BB9C4 *A, Unit802BB9C4 *B) {
  return (u8)ForceGetRelation(A->GROUP, B->GROUP) == RELATION_HOSTILE;
}

// a part of a score by its weight, in 1/32
#define WEIGHTED(VALUE, WEIGHT) ((s32)(0.03125f * ((f32)(VALUE) * (f32)BEHAVIOUR->WEIGHTS[WEIGHT])))

// the hp a unit has lost, in tenths of its maximum
static inline s32 tenths_lost(Unit802BB9C4 *UNIT) {
  f32 MAX = UnitGetMaxHP(UNIT);
  return (10.0f * (UnitGetMaxHP(UNIT) - UNIT->HP)) / MAX;
}

// the same with the hp of another moment
static inline s32 tenths_lost_at(Unit802BB9C4 *UNIT, s8 HP) {
  f32 MAX = UnitGetMaxHP(UNIT);
  return (10.0f * (UnitGetMaxHP(UNIT) - HP)) / MAX;
}

// the allies on the tiles around the attacker, each with the weight of its tile
static inline s32 allies_near(void) {
  s32 SUM;
  Off8027C204 *TILE;
  s16 X;
  s16 Y;
  u8 ID;
  s8 DX;

  SUM = 0;
  for (TILE = lbl_8027C204; (DX = TILE->DX) != 0x7F; TILE++) {
    X = DX + lbl_8033AEAC.sides[0].unit.X;
    Y = TILE->DY + lbl_8033AEAC.sides[0].unit.Y;
    if (outside(X, Y)) continue;
    ID = lbl_802D49F8.units[(s8)X + ((s8)Y * 64)];
    if (ID == 0) continue;
    if (is_hostile(lbl_8033AEAC.sides[0].original, unit_by_id(ID)) == 0) {
      SUM += TILE->W;
    }
  }
  return SUM;
}

static inline s32 kind_of_class(s32 KINDS, AiMoveType *BEHAVIOUR) {
  s32 SUM = 0;
  if (KINDS & CLASS_IS_MAGE) SUM = BEHAVIOUR->WEIGHTS[AI_WEIGHT_MAGE];
  if (KINDS & CLASS_IS_FLIER) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_FLIER];
  if (KINDS & CLASS_IS_KNIGHT) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_KNIGHT];
  if (KINDS & CLASS_IS_ARMOR) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_ARMOR];
  if (KINDS & CLASS_IS_LAGUZ) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_LAGUZ];
  if (KINDS & CLASS_IS_HUMAN) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_HUMAN];
  if (KINDS & CLASS_IS_BEAST) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_BEAST];
  if (KINDS & CLASS_IS_DRAGON) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_DRAGON];
  if (KINDS & CLASS_IS_BIRD) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_BIRD];
  if (KINDS & CLASS_IS_HERO) SUM += BEHAVIOUR->WEIGHTS[AI_WEIGHT_HERO];
  return SUM;
}

// the score with what speaks for the attack besides the damage it does: how hurt the target is, allies nearby, what kind of class
// the target is, the turn, and provoke or shade
static inline s32 with_gain(s32 SCORE, Battle8033AEACSide *TARGET, AiMoveType *BEHAVIOUR) {
  s32 VALUE;
  VALUE = tenths_lost(&TARGET->unit);
  SCORE += WEIGHTED(VALUE, AI_WEIGHT_TARGET_HP_LOST);
  VALUE = allies_near();
  SCORE += WEIGHTED(VALUE, AI_WEIGHT_ALLIES_NEAR);
  VALUE = kind_of_class(((Unit802BB9C4 *)TARGET->original)->CLASS->KINDS, BEHAVIOUR);
  SCORE += WEIGHTED(VALUE, AI_WEIGHT_CLASS_KIND);
  SCORE += WEIGHTED(lbl_8033A708.TURN, AI_WEIGHT_TURN);
  VALUE = (s8)UnitGetTaunt(&TARGET->unit);
  SCORE += WEIGHTED(VALUE, AI_WEIGHT_PROVOKE);
  return SCORE;
}

// the score less what speaks against the attack: the damage that comes back, the danger on the attacker's tile and how hurt the
// attacker is itself
static inline s32 less_risk(s32 SCORE, AiMoveType *BEHAVIOUR) {
  s32 VALUE;
  SCORE -= AiExpectDamageTaken(BEHAVIOUR, 1);
  VALUE = (AiDangerAt(lbl_8033AEAC.sides[0].unit.X, lbl_8033AEAC.sides[0].unit.Y) >> 4) & 0xFFF;
  SCORE -= WEIGHTED(VALUE, AI_WEIGHT_TILE_DANGER);
  VALUE = tenths_lost_at(&lbl_8033AEAC.sides[0].unit, lbl_8033AEAC.sides[0].unit.HP);
  SCORE -= WEIGHTED(VALUE, AI_WEIGHT_OWN_HP_LOST);
  return SCORE;
}

#pragma push
#pragma opt_common_subs off
// the score of an attack with a weapon out of the unit's own slots
void AiScoreOwnWeapon(Unit802BB9C4 *UNIT, AiSiegeTarget *CHOICE) {
  s32 SCORE;
  Battle8033AEACSide *TARGET;
  AiMoveType *BEHAVIOUR;
  BEHAVIOUR = IdentFind(UNIT->AI);
  SCORE = AiExpectDamageDone(BEHAVIOUR, 1);
  TARGET = &lbl_8033AEAC.sides[1];
  SCORE = with_gain(SCORE, TARGET, BEHAVIOUR);
  SCORE = less_risk(SCORE, BEHAVIOUR);
  CHOICE->SCORE = SCORE;
}

// the score of an attack nobody can answer, such as one with a shooter: nothing is taken off for the attacker's own risk
void AiScoreShooter(Unit802BB9C4 *UNIT, AiSiegeTarget *CHOICE) {
  s32 SCORE;
  Battle8033AEACSide *TARGET;
  AiMoveType *BEHAVIOUR;
  BEHAVIOUR = IdentFind(UNIT->AI);
  SCORE = AiExpectDamageDone(BEHAVIOUR, 1);
  TARGET = &lbl_8033AEAC.sides[1];
  SCORE = with_gain(SCORE, TARGET, BEHAVIOUR);
  CHOICE->SCORE = SCORE;
}

// the same as AiScoreOwnWeapon, for a weapon the unit doesn't have
void AiScoreNewWeapon(Unit802BB9C4 *UNIT, AiSiegeTarget *CHOICE) {
  s32 SCORE;
  Battle8033AEACSide *TARGET;
  AiMoveType *BEHAVIOUR;
  BEHAVIOUR = IdentFind(UNIT->AI);
  SCORE = AiExpectDamageDone(BEHAVIOUR, 1);
  TARGET = &lbl_8033AEAC.sides[1];
  SCORE = with_gain(SCORE, TARGET, BEHAVIOUR);
  SCORE = less_risk(SCORE, BEHAVIOUR);
  CHOICE->SCORE = SCORE;
}
#pragma pop
