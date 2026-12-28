#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/map/round_scripts.h"
#include "game/map/game_state.h"
#include "game/map/stone_hits_work.h"
#include "game/unit/unit_record.h"
#include "game/map/target_list.h"
#include "game/map/mind_record.h"
#include "game/system/database_tables.h"
#include "game/map/map_grids.h"
#include "game/proto/battle_log.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_transform.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/battle_exp.h"
#include "game/proto/unit_motion.h"
#include "game/proto/map_effects.h"
#include "game/proto/battle_set_up_for_status.h"
#pragma force_active off

// what happens to units without a fight. first the targets of an onager (E_STONE), then what the start and the end of a phase do to an
// army: states wear off (E_RoundCond), hp come and go (E_RoundHP) and laguz change their form (E_RoundBeast). each collects its units
// in lbl_802F99C0, and its script goes through that list and shows them one after the other

#ifdef __MWERKS__
void BMSetCursor(void *STATE, f32 X, f32 Y);
void BattleSetUpUnits(Battle8033AEAC *BATTLE, Unit802BB9C4 *ATTACKER, Unit802BB9C4 *DEFENDER);
#endif
PORT_C_ENTRY void BattleBeginAction(Battle8033AEAC *BATTLE);
void BattleWriteBack(void *BATTLE);
void BattleSetUpUnit(Battle8033AEAC *BATTLE, Unit802BB9C4 *UNIT, s32 SLOT);
void BattleLogPrint(u8 *LOG);
void CollectStoneTargets(s32 X, s32 Y);
u8 UnitStatesEndThisTurn(void *STATES, u8 KIND);
void UnitStatesCountDown(void *STATES, u8 KIND);
u8 MapIsPlayable(void *MAP, s32 X, s32 Y);

#define UNITS 0x9F

// the label at which these scripts end
#define LABEL_END 99

// the entry of the list whose turn it is, and the unit of one
#define CURRENT_ENTRY() ((*(void *(*)(void *))&KouhoListGetCurrent)(&lbl_802F99C0))
#define CURRENT_UNIT() KouhoGetUnit(CURRENT_ENTRY())
#define ADD_TO_LIST(X, Y, ID, VALUE) ((*(void (*)(void *, s32, s32, s32, s32))&KouhoListAdd)(&lbl_802F99C0, X, Y, ID, VALUE))

// inline getters keep the field loads in the original order
inline s8 tile_x(Unit802BB9C4 *UNIT) { return UNIT->X; }
inline s8 tile_y(Unit802BB9C4 *UNIT) { return UNIT->Y; }

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

#pragma push
#pragma force_active on
// back to whoever fired the stone
PORT_C_ENTRY void StoneLookAtShooter(StoneProc *PROC) {
  BMSetCursor(&lbl_8033A708, tile_x(PROC->W.UNIT), tile_y(PROC->W.UNIT));
}

// counts what the stone did to a target: a fallen enemy is a victory, and the experience is that of a fight with this target. the best
// one is kept
PORT_C_ENTRY void StoneCountHit(StoneProc *PROC) {
  u8 EXP;
  Unit802BB9C4 *TARGET;

  BattleWriteBack(&lbl_8033AEAC);
  if (lbl_8033AEAC.sides[0].unit.HP == 0 && lbl_8033AEAC.sides[0].unit.GROUP->FACTION == FACTION_ENEMY) {
    PROC->W.UNIT->F228.KILLS++;
    PROC->W.UNIT->F228.UCHAPTER_KILLS++;
  }
  TARGET = CURRENT_UNIT();
  BattleSetUpUnits(&lbl_8033AEAC, PROC->W.UNIT, TARGET);
  if (PROC->W.DID_DAMAGE != 0) {
    lbl_8033AEAC.sides[0].DID_DAMAGE = 1;
  }
  BattleFightExp(&lbl_8033AEAC);
  EXP = lbl_8033AEAC.sides[0].EXP_GAINED;
  if (PROC->W.EXP < EXP) {
    PROC->W.EXP = EXP;
  }
}

// the stone hits a target: the attack less its defence, half of that next to the tile it was aimed at, and at least 1. it never misses
PORT_C_ENTRY void StoneHit(StoneProc *PROC) {
  u8 *ENTRY;
  Battle8033AEAC *BATTLE;
  s32 DAMAGE;
  Unit802BB9C4 *TARGET;

  ENTRY = CURRENT_ENTRY();
  TARGET = KouhoGetUnit(ENTRY);
  BattleSetUpForStatus(&lbl_8033AEAC, TARGET, -1);
  BattleBeginAction(&lbl_8033AEAC);
  BATTLE = &lbl_8033AEAC;
  DAMAGE = PROC->W.ATTACK - BATTLE->sides[0].defense;
  DAMAGE /= ENTRY[3];
  if (DAMAGE > UnitGetMaxHP(&BATTLE->sides[0].unit)) {
    DAMAGE = UnitGetMaxHP(&BATTLE->sides[0].unit);
  }
  if (DAMAGE < 1) {
    DAMAGE = 1;
  }
  PROC->W.DID_DAMAGE = DAMAGE != 0;
  BattleChangeUserHP(&lbl_8033AEAC, (s8)-DAMAGE);
  DamageEffectOpen((void *)PROC, 0);
}

void StoneLookAtTarget(StoneProc *PROC) {
  void *ENTRY;
  Unit802BB9C4 *TARGET;

  ENTRY = CURRENT_ENTRY();
  if (ENTRY == NULL) {
    ProcGoto(PROC_OF(PROC), LABEL_END);
    return;
  }
  TARGET = KouhoGetUnit(ENTRY);
  BMSetCursor(&lbl_8033A708, TARGET->X, TARGET->Y);
}

void StoneInit(StoneProc *PROC) {
  CollectStoneTargets(lbl_802F99A8.TARGET_X, lbl_802F99A8.TARGET_Y);
  PROC->W.UNIT = (Unit802BB9C4 *)lbl_8033AEAC.sides[0].original;
  PROC->W.ATTACK = lbl_8033AEAC.sides[0].attack;
  PROC->W.ACCURACY = lbl_8033AEAC.sides[0].ACCURACY;
  PROC->W.CRITICAL = lbl_8033AEAC.sides[0].CRITICAL;
  PROC->W.EXP = 0;
  PROC->W.UNIT->F228.URHYTHM++;
  OnagerStoneOpen(PROC);
}

// the paralysis of roar wears off when the army's phase ends. units whose last state ends get an effect
s32 PhaseEndStates(sptr PARENT) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;

  KouhoListClear(&lbl_802F99C0);
  FactionMaskForQuery(FACTIONS_OF_PHASE, FACTIONS);
  for (i = 1; i <= UNITS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      if (!UnitStatesEndThisTurn(UNIT->STATUS, STATES_AT_END) || (UNIT->FLAGS & UNIT_NOT_SHOWN)) {
        UnitStatesCountDown(UNIT->STATUS, STATES_AT_END);
      } else {
        ADD_TO_LIST(UNIT->UX, UNIT->UY, UNIT->ID, STATES_AT_END);
      }
    }
  }
  if (lbl_802F99C0.count == 0) {
    return 0;
  }
  ProcStartBlocking(ROUND_STATE_SCRIPT, (void *)PARENT);
  return 1;
}

// states, pure water and torches count down when the army's phase begins. units whose last state ends get an effect
s32 PhaseStartStates(sptr PARENT) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;

  KouhoListClear(&lbl_802F99C0);
  FactionMaskForQuery(FACTIONS_OF_PHASE, FACTIONS);
  for (i = 1; i <= UNITS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      if (!UnitStatesEndThisTurn(UNIT->STATUS, STATES_AT_START) || (UNIT->FLAGS & UNIT_NOT_SHOWN)) {
        UnitStatesCountDown(UNIT->STATUS, STATES_AT_START);
      } else {
        ADD_TO_LIST(UNIT->UX, UNIT->UY, UNIT->ID, STATES_AT_START);
      }
    }
  }
  if (lbl_802F99C0.count == 0) {
    return 0;
  }
  ProcStartBlocking(ROUND_STATE_SCRIPT, (void *)PARENT);
  return 1;
}

// the effect for a unit that gets well. the state ends while it plays (RoundStateApply)
void RoundStateShow(sptr PARENT) {
  extern void RoundStateApply();
  Unit802BB9C4 *UNIT = CURRENT_UNIT();
  BattleSetUpUnit(&lbl_8033AEAC, UNIT, -1);
  BattleBeginAction(&lbl_8033AEAC);
  StateEndsEffectOpen((void *)PARENT, RoundStateApply);
}

void RoundStateApply(void) {
  Pos802F99C0 *ENTRY = KouhoListGetCurrent(&lbl_802F99C0);
  UnitStatesCountDown(&KouhoGetUnit(ENTRY)->ST, ENTRY->VALUE);
}

// a unit without hp dies, then the next one follows
void RoundNext(void) {
  UnitBury(CURRENT_UNIT());
  KouhoListNext(&lbl_802F99C0);
}

void RoundHpApply(void) {
  BattleWriteBack((u8 *)&lbl_8033AEAC);
  BattleLogPrint((u8 *)&lbl_8033AEAC.log);
}

// why the hp of a unit change at the start of a phase
enum RoundHpKind { ROUND_HP_TILE, ROUND_HP_RENEWAL, ROUND_HP_POISON };

// shows one of them. the entries of this list hold the kind and the change in place of x and y
void RoundHpShow(Proc802B0BB8 *PARENT) {
  s8 *ENTRY;
  Unit802BB9C4 *UNIT;

  ENTRY = CURRENT_ENTRY();
  UNIT = KouhoGetUnit(ENTRY);
  BattleSetUpUnit(&lbl_8033AEAC, UNIT, -1);
  BattleBeginAction(&lbl_8033AEAC);
  if (ENTRY[1] != 0) {
    (*(void (*)(void *, s8))&BattleChangeUserHP)(&lbl_8033AEAC, ENTRY[1]);
  }
  if (!(UNIT->FLAGS & UNIT_NOT_SHOWN)) {
    switch (ENTRY[0]) {
    case ROUND_HP_TILE:
      HealingTileEffectOpen(PARENT, 0);
      break;
    case ROUND_HP_RENEWAL:
      RenewalEffectOpen(PARENT, 0);
      break;
    case ROUND_HP_POISON:
      PoisonEffectOpen(PARENT, 0);
      break;
    }
  }
}
#pragma pop

#pragma push
#pragma opt_lifetimes off
#pragma use_lmw_stmw on

Tbl8037548C *TerrainGet(u8 TERRAIN);
// the share of its hp a unit gets back on the tile, in percent
#define HEALING_OF(TERRAIN) (PORT_BPTR(Tbl8037548CStats, (TERRAIN)->STATS)->g)

#pragma force_active on
// collects the hp changes at the start of an army's phase: a share of the maximum on a healing tile, a tenth with renewal
// and 1 to 3 lost to poison. the process it starts shows them one after the other
s32 PhaseStartHp(sptr PARENT) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;
  s8 HP;
  Tbl8037548C *TERRAIN;

  KouhoListClear(&lbl_802F99C0);
  FactionMaskForQuery(FACTIONS_OF_PHASE, FACTIONS);
  for (i = 1; i <= UNITS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0 && !(UNIT->FLAGS & UNIT_CARRIED)) {
      TERRAIN = TerrainGet((lbl_802D49F8.terrain + UNIT->X)[UNIT->Y << 6]);
      if (HEALING_OF(TERRAIN) != 0) {
        HP = UNIT->HP;
        if (HP != (s8)UnitGetMaxHP(UNIT)) {
          ADD_TO_LIST(ROUND_HP_TILE, (s8)(((s8)UnitGetMaxHP(UNIT) * (s32)(u8)HEALING_OF(TERRAIN)) / 100), UNIT->ID, 0);
        }
      }
      if (UnitTstSkill(UNIT->SKILLS, SID_TURNREGENE)) {
        HP = UNIT->HP;
        if (HP != (s8)UnitGetMaxHP(UNIT)) {
          ADD_TO_LIST(ROUND_HP_RENEWAL, (s8)((s8)UnitGetMaxHP(UNIT) / 10), UNIT->ID, 0);
        }
      }
      if (UNIT->ST.POISON) {
        s8 LOSS = GetRnd(3) + 1;
        (*(void (*)(void *, s32, s8, u8, s32))&KouhoListAdd)(&lbl_802F99C0, ROUND_HP_POISON, -LOSS, UNIT->ID, 0);
      }
    }
  }
  if (lbl_802F99C0.count == 0) {
    return 0;
  }
  ProcStartBlocking(ROUND_HP_SCRIPT, (void *)PARENT);
  return 1;
}
#pragma pop

#pragma push
#pragma force_active on
// moves the gauges of the army's laguz and collects the ones that transform now
s32 PhaseStartGauges(sptr PARENT) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;

  KouhoListClear(&lbl_802F99C0);
  FactionMaskForQuery(FACTIONS_OF_PHASE, FACTIONS);
  for (i = 1; i <= UNITS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0 && !(UNIT->FLAGS & UNIT_CARRIED) &&
        MapIsPlayable(&lbl_802D49F8, UNIT->UX, UNIT->UY) && UnitStepGaugeByTurn(UNIT)) {
      ADD_TO_LIST(UNIT->UX, UNIT->UY, UNIT->ID, 0);
    }
  }
  if (lbl_802F99C0.count != 0) {
    ProcStartBlocking(ROUND_BEAST_SCRIPT, (void *)PARENT);
    return 1;
  }
  return 0;
}

void RoundBeastApply(void) {
  UnitTransform(CURRENT_UNIT());
  KouhoListNext(&lbl_802F99C0);
}

void RoundBeastShow(sptr PARENT) {
  MuTransformOpenHurried(CURRENT_UNIT(), (void *)PARENT);
}

// puts the cursor on the unit whose turn it is, unless the player can't see it. at the end of the list the script ends
void RoundLookAtUnit(Proc802B0BB8 *PROC) {
  void *ENTRY = CURRENT_ENTRY();
  Unit802BB9C4 *UNIT;
  if (ENTRY == NULL) {
    ProcGoto(PROC, LABEL_END);
    return;
  }
  UNIT = KouhoGetUnit(ENTRY);
  if (!(UNIT->FLAGS & UNIT_NOT_SHOWN)) {
    BMSetCursor(&lbl_8033A708, UNIT->X, UNIT->Y);
  }
}
#pragma pop
