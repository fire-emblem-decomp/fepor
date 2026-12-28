#include "m2c/m2c_prelude.h"
#include "game/proto/bmap_main.h"
#include "game/proto/bm_state.h"
#include "game/proto/map_functions_apart.h"
#include "game/debug/debug_settings.h"
#include "game/system/proc_record.h"
#include "game/map/round_earth_work.h"
#include "game/map/fall_sequence_work.h"
#include "game/map/steal_sequence_work.h"
#include "game/proto/proc.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_action.h"
#include "game/proto/map_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/map_route.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/map_battle.h"
#include "game/proto/map_sight.h"
#include "game/proto/battle_scene.h"
#include "game/proto/dispos.h"
#include "game/proto/building_events.h"
#include "game/proto/sound_manager.h"
#include "game/proto/map_effects.h"
#include "game/proto/report_box.h"
#include "game/proto/class_change.h"
#include "game/item/item_slot.h"
#include "game/port_ledger.h"
#include "game/unit/unit_record.h"
#include "game/proto/battle_log.h"
#include "game/map/map_grids.h"
#include "game/unit/mu_throw_name.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/sound/sound_slots.h"
#include "game/map/battle_scene_script.h"
#include "game/map/roc_dam_work.h"
#include "game/battle/battle_record.h"
#include "game/map/target_list.h"
#include "game/map/map_objects_list.h"
#include "game/proto/unit_transform.h"
#include "game/proto/player_phase.h"
#include "game/proto/menu_functions.h"
#include "game/proto/item.h"
#include "game/proto/popup.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "E_KiriEnt";
  P[29] = "E_FallSeq";
  P[30] = "E_GetoffPitfall";
  P[31] = "E_RodSeq";
  P[32] = "E_StealSeq";
  P[33] = "E_RoundEarth";
  P[34] = "E_RoundSky";
  P[35] = "E_AttackSeq";
  P[36] = "E_FragSeq";
  P[37] = "E_RocDam";
  P[38] = "MOD_FOLLOW";
  P[39] = "MOD_NOTHING";
  P[40] = "MOD_MOVINST";
  P[41] = "MOD_SAFETY";
  P[42] = "MDM_ENTRUST";
  P[43] = "MDM_NOTHING";
  P[44] = "MDM_MOVINST";
  P[45] = "MDM_SAFETY";
  P[46] = "IID_FLUTTER";
  P[47] = "IID_LIVE";
  P[48] = "IID_REST";
  P[49] = "EID_ENCOUNT";
  P[50] = "SFX_SYS_BIKKURI_MARK1";
  P[51] = "IID_TREASUREKEY";
  P[52] = "%s%s#P%03X";
  P[53] = "MNT_BROKEN";
  P[54] = "SFX_FF_ITEM_LOST1";
  P[55] = "BATTLE_FILE";
  P[56] = "gf_gameover";
}
void BattleSceneFreeHeap(void);
void BattleSceneMakeHeap(void);
void BattleSceneBackToMap(void *arg0);
void BattleSceneResumeMapMusic(void);
static void tu_pool_lbl_80271BD0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
}
void AttackBeginNop(void);
void AttackShowFight(Proc802B0BB8 *arg0);
PORT_C_ENTRY void KeyOpensAll(u8 *arg0);

/* tu file RockDamageStart */
#pragma push
extern ProcWord lbl_8028E7FC[];

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}
static inline u8 unit_id_at(s32 X, s32 Y) { return lbl_802D49F8.units[(s8)X + (s8)Y * 64]; }
#pragma force_active on
// what a rolling rock does to the unit on a tile, 0 when nobody stands there
s32 RockDamageStart(s32 X, s32 Y, sptr PARENT) {
  RocDamProc *PROC;
  if (unit_id_at(X, Y) == 0) return 0;
  PROC = PROC_VIEW_OF(RocDamProc, ProcStartBlocking(lbl_8028E7FC, (void *)PARENT));
  PROC->W.UNIT = unit_by_id(unit_id_at(X, Y));
  return 1;
}
#pragma pop

/* tu file RockDamageBury */
#pragma push
void UnitBury(Unit802BB9C4 *u);

#pragma force_active on
// the unit a rock has hit may have died of it
void RockDamageBury(void *PROC) {
    UnitBury(((RocDamProc *)PROC)->W.UNIT);
}
#pragma pop

/* tu file RockDamageApply */
#pragma push
void BattleWriteBack(void *arg0);

#pragma force_active on
// writes the lost hp back to the unit
void RockDamageApply(void) {
  BattleWriteBack(&lbl_8033AEAC);
}
#pragma pop

/* tu file RockDamageShow */
#pragma push
void BattleSetUpUnit(void *arg0, void *arg1, s32 arg2);
PORT_C_ENTRY void BattleBeginAction(Battle8033AEAC *BATTLE);

#pragma force_active on
// the rock takes 10 hp from the unit
void RockDamageShow(void *PROC) {
  BattleSetUpUnit(&lbl_8033AEAC, ((RocDamProc *)PROC)->W.UNIT, -1);
  BattleBeginAction(&lbl_8033AEAC);
  BattleChangeUserHP(&lbl_8033AEAC, -10);
  DamageEffectOpen((void *)(PROC), 0);
}
#pragma pop

/* tu file BreakRunEvent */
#pragma push
void EventRunPoke(void *, s32, u8, u8);

#pragma force_active on
// an object that broke sets off what the chapter script has for its tile
void BreakRunEvent(void *PARENT) {
  if (lbl_8033AEAC.sides[1].unit.HP == 0) {
    EventRunPoke(PARENT, 0, lbl_802F99A8.TARGET_X, lbl_802F99A8.TARGET_Y);
  }
}
#pragma pop

/* tu file ActionChangeClass */
#pragma push
#pragma force_active on
// the class change of a side that has got to the level for it, in the battle scene or on the map
s32 ActionChangeClass(Proc802B0BB8 *PARENT) {
  Battle8033AEACSide *SIDE = NULL;
  Battle8033AEACSide *DEFENDER;
  if (lbl_8033AEAC.sides[0].unit.FLAGS & UNIT_CLASS_CHANGE_DUE) {
    SIDE = &lbl_8033AEAC.sides[0];
  }
  DEFENDER = &lbl_8033AEAC.sides[1];
  if (DEFENDER->unit.FLAGS & UNIT_CLASS_CHANGE_DUE) {
    SIDE = DEFENDER;
  }
  if (SIDE == NULL) {
    return 0;
  }
  if (lbl_8033AEAC.flagsS & BATTLE_IN_SCENE) {
    ClassChangeOpenAfterBattle(SIDE->original, (sptr)PARENT);
  } else {
    ClassChangeOpen(SIDE->original, PARENT);
  }
  return 1;
}
#pragma pop

/* tu file ActionApplyResult */
#pragma push
void UnitUpdatePlace(void *arg0);

#pragma force_active on
// writes the result of a fight or a staff back to the units, and gives them their new models after a class change
void ActionApplyResult(void) {
  BattleWriteBack(&lbl_8033AEAC);
  if (lbl_8033AEAC.flags & BATTLE_CLASS_CHANGE_DUE) {
    if (lbl_8033AEAC.sides[0].original != NULL) {
      UnitUpdatePlace(lbl_8033AEAC.sides[0].original);
    }
    if (lbl_8033AEAC.sides[1].original != NULL) {
      UnitUpdatePlace(lbl_8033AEAC.sides[1].original);
    }
  }
}
#pragma pop

/* tu file ChantStart */
#pragma push
#pragma force_active on
// a chant: 10 experience for the singer, then the song is shown
void ChantStart(void *PARENT) {
  extern void ChantRefreshUnits();
  BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
  BattleBeginAction(&lbl_8033AEAC);
  BattleGiveActionExp(&lbl_8033AEAC, 10);
  ChantTargetsEffectOpen(PARENT, ChantRefreshUnits);
}
#pragma pop

/* tu file ChantRefreshUnits */
#pragma push
#pragma force_active on
// the units that were sung for can act again
void ChantRefreshUnits(void) {
  s32 i;

  for (i = 0; i < lbl_802F99C0.count; i++) {
    KouhoGetUnit(KouhoListGet(&lbl_802F99C0, i))->FLAGS &= ~UNIT_ACTED;
  }
}
#pragma pop

/* tu file RoarParalyseTarget */
#pragma push
#pragma force_active on
// roar: the target is paralysed for a turn, and the unit can't roar again
void RoarParalyseTarget(void) {
  lbl_802F99A8.TARGET->ST.PARALYSE = 1;
  lbl_802F99A8.UNIT->FLAGS |= UNIT_ROARED;
}
#pragma pop

/* tu file BlessingStart */
#pragma push
#pragma use_lmw_stmw on
// an entry of the target list lbl_802F99C0 that a blessing uses again, with the hp it gives in place of the row
typedef struct {
  u8 KIND;
  u8 AMOUNT;
  u8 ID;
  u8 FLAGS;
} Ent;
void *ItemGetByIID(char *arg0);

s8 UnitGetMpow(Unit802BB9C4 *u);

static inline void set_entry(Ent *ENTRY, u8 KIND, u8 AMOUNT, u8 FLAGS, u8 ID) {
  ENTRY->KIND = KIND;
  ENTRY->AMOUNT = AMOUNT;
  ENTRY->ID = ID;
  ENTRY->FLAGS = FLAGS;
}

// lists the friends around that are not at full hp
static inline void list_wounded(void *UNIT) {
  CollectHealTargets(UNIT, ItemGetByIID("IID_LIVE"));
}

#pragma force_active on
// blessing: every friend around gets hp by the magic of the unit. it is played first, BlessingHealNext goes through the friends
// then
void BlessingStart(void **MIND, void *PARENT) {
  extern void BlessingHealAll(sptr arg0);
  s32 i;
  Ent *ENTRY;

  list_wounded(*MIND);
  for (i = 0; i < lbl_802F99C0.count; i++) {
    ENTRY = (Ent *)KouhoListGet(&lbl_802F99C0, i);
    set_entry(ENTRY, 3, UnitGetMpow(*MIND), (s8)ENTRY->FLAGS, ENTRY->ID);
  }
  BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
  BattleBeginAction(&lbl_8033AEAC);
  BlessingEffectOpen(PARENT, BlessingHealAll);
}
#pragma pop

/* tu file BlessingHealAll */
#pragma push
extern ProcWord lbl_8028E70C[];

#pragma force_active on
// goes through the friends of a blessing one after the other
void BlessingHealAll(sptr PARENT) {
  ProcStartBlocking(lbl_8028E70C, (void *)PARENT);
}
#pragma pop

/* tu file BlessingHealNext */
#pragma push
void BattleLogPrint(u8 *);

#pragma force_active on
// heals the next friend on the list of a blessing, the script comes back here until the list is through
void BlessingHealNext(u8 *PROC) {
  s32 INDEX;
  Pos802F99C0 *ENTRY;
  Unit802BB9C4 *TARGET;

  INDEX = ((RoundBattleProc *)PROC)->W.TARGET_INDEX;
  if (INDEX == lbl_802F99C0.count) {
    BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
    BattleBeginAction(&lbl_8033AEAC);
    return;
  }
  TARGET = KouhoGetUnit(KouhoListGet(&lbl_802F99C0, INDEX));
  ENTRY = KouhoListGet(&lbl_802F99C0, INDEX);
  BattleSetUpUnit(&lbl_8033AEAC, TARGET, -1);
  BattleBeginAction(&lbl_8033AEAC);
  if (ENTRY->y != 0) {
    BattleChangeUserHP(&lbl_8033AEAC, (u8)ENTRY->y);
  }
  BattleWriteBack(&lbl_8033AEAC);
  BattleLogPrint((u8 *)&lbl_8033AEAC.log);
  BlessingTargetEffectOpen(PROC, 0);
  ((RoundBattleProc *)PROC)->W.TARGET_INDEX = ((RoundBattleProc *)PROC)->W.TARGET_INDEX + 1;
  ProcGoto((Proc802B0BB8 *)PROC, 0U);
}
#pragma pop

/* tu file BoonStart */
#pragma push
#pragma force_active on
// boon: the friends around are freed of their states, BoonCureNext goes through them
void BoonStart(void **MIND, void *PARENT) {
  extern void BoonCureAll(sptr arg0);
  void *UNIT = *MIND;

  CollectRestTargets(UNIT, (void *)(ItemGetByIID((char *)((u8 *)"IID_REST"))));
  BattleSetUpUnit(&lbl_8033AEAC, (void *)lbl_802F99A8.UNIT, -1);
  BattleBeginAction(&lbl_8033AEAC);
  BoonEffectOpen(PARENT, BoonCureAll);
}
#pragma pop

/* tu file BoonCureAll */
#pragma push
extern ProcWord lbl_8028E6E8[];

#pragma force_active on
// goes through the friends of a boon one after the other
void BoonCureAll(sptr PARENT) {
  ProcStartBlocking(lbl_8028E6E8, (void *)PARENT);
}
#pragma pop

/* tu file BoonCureNext */
#pragma push
#pragma force_active on
// shows the boon on the next friend of the list
void BoonCureNext(u8 *PROC) {
  extern void BoonClearStates();
  if (((RoundBattleProc *)PROC)->W.TARGET_INDEX == lbl_802F99C0.count) {
    BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
    BattleBeginAction(&lbl_8033AEAC);
  } else {
    Unit802BB9C4 *TARGET = KouhoGetUnit(KouhoListGet(&lbl_802F99C0, ((RoundBattleProc *)PROC)->W.TARGET_INDEX));
    BattleSetUpUnit(&lbl_8033AEAC, TARGET, -1);
    BattleBeginAction(&lbl_8033AEAC);
    BoonTargetEffectOpen(PROC, BoonClearStates);
    ((RoundBattleProc *)PROC)->W.TARGET_INDEX++;
    ProcGoto((Proc802B0BB8 *)PROC, 0);
  }
}
#pragma pop

/* tu file BoonClearStates */
#pragma push
void UnitStatesCureAll(void *);

#pragma force_active on
// clears the states of the friend, and of its copy in the battle
void BoonClearStates(void) {
  UnitStatesCureAll(lbl_8033AEAC.sides[0].unit.STATUS);
  UnitStatesCureAll(((Unit802BB9C4 *)lbl_8033AEAC.sides[0].original)->STATUS);
}
#pragma pop

/* tu file RoundTargetsInit */
#pragma push
#pragma force_active on
// blessing and boon begin with the first friend of the list
void RoundTargetsInit(void *PROC) {
    ((RoundBattleProc *)PROC)->W.TARGET_INDEX = 0;
}
#pragma pop

/* tu file StealMoveItem */
#pragma push
s32 UnitGiveItem(Unit802BB9C4 *UNIT, ItemSlot *SLOT);
void UnitDelItem(void *, u8);

#pragma force_active on
// moves the stolen item into the bag of the thief
void StealMoveItem(void *PROC) {
  ItemSlot *SLOT = ((StealSequenceProc *)PROC)->W.SLOT;
  void *THIEF;
  void *VICTIM;
  THIEF = lbl_802F99A8.UNIT;
  VICTIM = lbl_802F99A8.TARGET;
  SLOT->DROPS = 0;
  UnitGiveItem((Unit802BB9C4 *)THIEF, SLOT);
  UnitDelItem(VICTIM, lbl_802F99A8.SLOT);
  BattleWriteBack(&lbl_8033AEAC);
}
#pragma pop

/* tu file StealGiveExp */
#pragma push
void BattleGiveExp(Battle8033AEAC *arg0, sptr arg1, u8 arg2, sptr arg3, u8 arg4);

#pragma force_active on
// 10 experience for a theft
void StealGiveExp(Proc802B0BB8 *PROC) {
  BattleGiveExp(&lbl_8033AEAC, (sptr)lbl_802F99A8.UNIT, 10, (sptr)PROC, 1);
}
#pragma pop

/* tu file StealTellItem */
#pragma push
#pragma force_active on
// tells what was stolen, with another text when an enemy did it
void StealTellItem(void *PROC) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  ItemSlot *SLOT = ((StealSequenceProc *)PROC)->W.SLOT;
  if (UNIT->GROUP->FACTION != FACTION_ENEMY) {
    SayItemStolen(SLOT, PROC, UNIT);
  } else {
    SayItemStolenByEnemy(SLOT, PROC, UNIT);
  }
}
#pragma pop

/* tu file MindSetKey */
#pragma push
#pragma force_active on
// notes what the key in use opens (the OPENS bits)
void MindSetKey(G802F99A8 *MIND, u8 *OPENS) {
    MIND->OPENS = *OPENS;
    KeyOpensAll(&MIND->OPENS);
}
#pragma pop

/* tu file StaffShowUse */
#pragma push
#define EFFECT_NAME(UNIT, SLOT) (&UnitGetItemChecked((UNIT), (SLOT))->ITEM->name)
void ItemUse(void *arg0, char **arg1, Proc802B0BB8 *arg2);

#pragma force_active on
// shows the staff at work
void StaffShowUse(Proc802B0BB8 *PARENT) {
  ItemUse(lbl_802F99A8.UNIT, EFFECT_NAME(lbl_802F99A8.UNIT, lbl_802F99A8.SSLOT), PARENT);
}
#pragma pop

/* tu file FriendItemUse */
#pragma push
#pragma force_active on
// uses the item a unit got from a friend
void FriendItemUse(Proc802B0BB8 *PARENT) {
  ItemUse(lbl_802F99A8.UNIT, EFFECT_NAME(lbl_802F99A8.UNIT, lbl_802F99A8.SSLOT), PARENT);
}
#pragma pop

/* tu file FriendItemTell */
#pragma push
// inline helper keeps the base in a register (no lwzu)
static inline void show_new_item(Proc802B0BB8 *PARENT, void *UNIT, s32 SLOT) {
  SayItemReceived(UnitGetItemChecked(UNIT, SLOT), PARENT, UNIT);
}

#pragma force_active on
// tells which item the unit got from its friend
void FriendItemTell(Proc802B0BB8 *PARENT) {
  show_new_item(PARENT, lbl_802F99A8.UNIT, lbl_802F99A8.SSLOT);
}
#pragma pop

/* tu file ActionDropPassenger */
#pragma push
Battle8033AEACSide *BattleGetFallen(void *);
Battle8033AEACSide *BattleGetWinner(void *);
void UnitFindTileForPassenger(Unit802BB9C4 *, s8 *, s8 *);
PORT_C_BEGIN
#include "game/proto/unit_motion.h"
PORT_C_END
#include "game/proto/unit_breakup.h"

#pragma force_active on
// a unit that was carried by one that fell is set down on the nearest free tile
s32 ActionDropPassenger(Proc802B0BB8 *PARENT) {
  Battle8033AEACSide *LOSER;
  Battle8033AEACSide *WINNER;
  Unit802BB9C4 *CARRIER;
  s8 X;
  s8 Y;
  LOSER = BattleGetFallen(&lbl_8033AEAC);
  if (LOSER == NULL) {
    return 0;
  }
  if (!(LOSER->unit.FLAGS & UNIT_CARRIES)) {
    return 0;
  }
  WINNER = BattleGetWinner(&lbl_8033AEAC);
  (lbl_802D49F8.units + WINNER->unit.X)[WINNER->unit.Y * 64] = WINNER->unit.ID;
  CARRIER = LOSER->original;
  UnitFindTileForPassenger(CARRIER, &X, &Y);
  MuThrowOpen(CARRIER->LINK, CARRIER->LINK->X, CARRIER->LINK->Y, X, Y, PARENT);
  UnitBreakup(CARRIER, X, Y);
  return 1;
}
#pragma pop

/* tu file ActionTransformTarget */
#pragma push
#pragma force_active on
// the target of a fight takes its other form
void ActionTransformTarget(void) {
    UnitTransform(lbl_802F99A8.TARGET);
}
#pragma pop

/* tu file ActionStepTargetGauge */
#pragma push
u8 UnitStepGaugeByFight(Unit802BB9C4 *);

#pragma force_active on
// moves the gauge of the target after a fight and shows the change when it takes its other form
s32 ActionStepTargetGauge(sptr PARENT) {
  Unit802BB9C4 *TARGET;
  if (lbl_8033AEAC.flagsS & BATTLE_MAP_OBJECT) {
    return 0;
  }
  TARGET = lbl_802F99A8.TARGET;
  if (TARGET->HP == 0) {
    return 0;
  }
  if (UnitStepGaugeByFight(TARGET) == 0) {
    return 0;
  }
  MuTransformOpenHurried(TARGET, (void *)PARENT);
  return 1;
}
#pragma pop

/* tu file ActionTransformAttacker */
#pragma push
#pragma force_active on
// ActionTransformTarget for the unit that attacked
void ActionTransformAttacker(void) {
  UnitTransform(lbl_802F99A8.UNIT);
}
#pragma pop

/* tu file ActionStepAttackerGauge */
#pragma push
#pragma opt_propagation off

#pragma force_active on
// ActionStepTargetGauge for the unit that attacked
s32 ActionStepAttackerGauge(void *PARENT) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;

  if (UNIT->HP == 0) {
    return 0;
  }
  if (UnitStepGaugeByFight(UNIT) == 0) {
    return 0;
  }
  MuTransformOpenHurried(UNIT, PARENT);
  return 1;
}
#pragma pop

/* tu file ActionTellWeaponRank */
#pragma push
static inline u8 weapon_kind(Battle8033AEACSide *SIDE) {
  s32 KIND;
  if (SIDE->HELD.ITEM != NULL) {
    KIND = SIDE->HELD.ITEM->TYPE;
  } else {
    KIND = ITEM_KIND_NONE;
  }
  return KIND;
}

#pragma force_active on
// tells that a unit of the player has reached a new weapon rank
s32 ActionTellWeaponRank(Proc802B0BB8 *PARENT) {
  Battle8033AEACSide *DEFENDER;
  Battle8033AEACSide *SIDE;

  SIDE = NULL;
  DEFENDER = &lbl_8033AEAC.sides[1];
  if (lbl_8033AEAC.sides[0].unit.GROUP->FACTION == FACTION_PLAYER && lbl_8033AEAC.sides[0].RANK_UP != 0) {
    SIDE = &lbl_8033AEAC.sides[0];
  }
  if (!(lbl_8033AEAC.flags & BATTLE_ONE_SIDE) && DEFENDER->unit.GROUP->FACTION == FACTION_PLAYER && DEFENDER->RANK_UP != 0) {
    SIDE = DEFENDER;
  }
  if (SIDE == NULL) {
    return 0;
  }
  if (SIDE->unit.HP == 0) {
    return 0;
  }
  SayWeaponLevelUp((s8)weapon_kind(SIDE), PARENT, -1, -1, -1);
  return 1;
}
#pragma pop

/* tu file ActionTellBrokenWeapon */
#pragma push
#pragma use_lmw_stmw on
#include "game/item/item_record.h"
// a slot as far as the item name functions read it
typedef struct { ItemRec *ITEM; } Holder;
u8 *ItemSlotGetName(Holder *arg0);
char *ItemSlotGetArticle(void *ARG0, u8 CAP);
void MessageSetVariable(s32 i, char *s);

void *MessageGetFor(char *arg0, s32 arg1);
#ifdef __MWERKS__
s32 UnitTstSkill(void *arg0, u8 arg1);
#else
u8 UnitTstSkill(void *arg0, u8 arg1);
#endif
#ifdef PORT_GAME_SDK
int snprintf(char *, u32, const char *, ...);
#endif

#pragma force_active on
// tells that the weapon of a unit of the player has broken, with its icon in front
s32 ActionTellBrokenWeapon(Proc802B0BB8 *PARENT) {
  char TEXT[0x80];
  Battle8033AEACSide *DEFENDER;
  Battle8033AEACSide *SIDE;
  Holder *WEAPON;
  u8 ICON;

  SIDE = NULL;
  DEFENDER = &lbl_8033AEAC.sides[1];
  if (lbl_8033AEAC.sides[0].unit.GROUP->FACTION == FACTION_PLAYER) {
    SIDE = &lbl_8033AEAC.sides[0];
  }
  if (!(lbl_8033AEAC.flags & (BATTLE_ONE_SIDE | BATTLE_NO_FIGHT)) && DEFENDER->unit.GROUP->FACTION == FACTION_PLAYER) {
    SIDE = DEFENDER;
  }
  if (SIDE == NULL || SIDE->unit.HP == 0 || SIDE->BROKE == 0) {
    return 0;
  }
  WEAPON = (Holder *)&SIDE->HELD.ITEM;
  if (WEAPON == NULL || WEAPON->ITEM == NULL) {
    return 0;
  }
  if (WEAPON->ITEM) {
    ICON = WEAPON->ITEM->ICON;
  } else {
    ICON = 0;
  }
  snprintf(TEXT, 0x80, "%s%s#P%03X", ItemSlotGetArticle(WEAPON, 1), ItemSlotGetName(WEAPON), ICON + 0x60);
  MessageSetVariable(0, TEXT);
  ReportOpen(MessageGetFor("MNT_BROKEN", UnitTstSkill(SIDE->unit.SKILLS, SID_FEMALE)), "SFX_FF_ITEM_LOST1", PARENT, 0);
  return 1;
}
#pragma pop

/* tu file ActionGiveLoot */
#pragma push
#pragma force_active on
// the item a beaten enemy drops goes to the unit of the player that won
s32 ActionGiveLoot(Proc802B0BB8 *PARENT) {
  Battle8033AEACSide *WINNER;
  Unit802BB9C4 *LOSER;
  s32 i;
  ItemSlot LOOT;

  if (lbl_8033AEAC.flags & BATTLE_MAP_OBJECT) {
    return 0;
  }
  WINNER = BattleGetWinner(&lbl_8033AEAC);
  if (WINNER == NULL) {
    return 0;
  }
  if (WINNER->unit.GROUP->FACTION != FACTION_PLAYER) {
    return 0;
  }
  LOSER = (Unit802BB9C4 *)BattleGetFallen(&lbl_8033AEAC);
  for (i = 0; i < 8; i++) {
    ItemSlot *SLOT = UnitGetItemChecked(LOSER, i);
    if (SLOT != NULL && SLOT->ITEM != NULL && SLOT->DROPS) {
      ItemCopy(&LOOT, SLOT);
      UnitReceiveItem(WINNER->original, &LOOT, PARENT);
      ItemSlotDestroy(&LOOT, -1);
      return 1;
    }
  }
  return 0;
}
#pragma pop

/* tu file PitfallDropFall */
#pragma push
#pragma force_active on
// the unit that was set down falls into a pitfall and is paralysed for a turn
void PitfallDropFall(void *PARENT) {
  BuildPitFallOpen(lbl_802F99A8.TARGET->X, lbl_802F99A8.TARGET->Y, PARENT);
  lbl_802F99A8.TARGET->ST.PARALYSE = 1;
}
#pragma pop

/* tu file PitfallDropSetDown */
#pragma push
#pragma force_active on
// sets the carried unit down on the pitfall
void PitfallDropSetDown(Proc802B0BB8 *PARENT) {
  Unit802BB9C4 *CARRIER = lbl_802F99A8.UNIT;
  Unit802BB9C4 *PASSENGER = CARRIER->LINK;
  lbl_802F99A8.TARGET = PASSENGER;
  UnitBreakup(lbl_802F99A8.UNIT, lbl_802F99A8.STARGET_X, lbl_802F99A8.STARGET_Y);
  MuDropOffOpen((sptr)lbl_802F99A8.UNIT, (sptr)PASSENGER, lbl_802F99A8.STARGET_X, lbl_802F99A8.STARGET_Y, PARENT);
}
#pragma pop

/* tu file PitfallShoveLand */
#pragma push
#pragma force_active on
// the shoved unit is down in the hole, paralysed for a turn. what is left of the action is a wait
void PitfallShoveLand(void) {
  G802F99A8 *MIND = &lbl_802F99A8;
  UnitUpdatePlace(MIND->TARGET);
  lbl_802F99A8.MODE = MIND_WAIT;
  ((Unit802BB9C4 *)MIND->TARGET)->ST.PARALYSE = 1;
}
#pragma pop

/* tu file PitfallShoveBreak */
#pragma push
#pragma force_active on
// the cover breaks
void PitfallShoveBreak(void *PROC) {
    BuildPitFallOpen((s32) ((FallSequenceProc *)PROC)->W.X, (s32) ((FallSequenceProc *)PROC)->W.Y, PROC);
}
#pragma pop

/* tu file PitfallShovePush */
#pragma push
#include "game/map/script_ev.h"

#pragma force_active on
// shoves the target onto the pitfall
void PitfallShovePush(FallSequenceProc *PROC) {
  UnitSetPosition(lbl_802F99A8.TARGET, ((FallSequenceProc *)PROC)->W.X, ((FallSequenceProc *)PROC)->W.Y);
  MuTackleOpen((sptr)lbl_802F99A8.UNIT, lbl_802F99A8.TARGET, ((FallSequenceProc *)PROC)->W.X, ((FallSequenceProc *)PROC)->W.Y, PROC);
}
#pragma pop

void BMapQuiet(void);
void BMapFree(sptr arg0);
void BattleSceneMain(void *arg0);
void BMapLoadAgain(void);
void UnitsRequestSmallFaces(void);
#pragma push
#pragma force_active on
// E_KiriEnt is the battle scene. the others play an action on the map: a unit shoved into a pitfall, a carried unit set down
// on one, an item taken from a friend and used, a staff and a theft
PORT_SECTION(".data") ProcWord lbl_8028E588[88] = {0x00002003, (ProcWord)"E_KiriEnt", 0x0000200F, (ProcWord)&BMapQuiet, 0x00032102, 0x0000010A, 0x00001104, 0x0000200F, (ProcWord)&BMapFree, 0x0000100A, 0x0000200F, (ProcWord)&BMapFreeHeap, 0x0000200F, (ProcWord)&BattleSceneMakeHeap, 0x00022102, 0x0000010A, 0x0000201A, (ProcWord)&BattleSceneMain, 0x0000100A, 0x0000200F, (ProcWord)&BattleSceneFreeHeap, 0x0000200F, (ProcWord)&BattleSceneBackToMap, 0x0000200F, (ProcWord)&BMapMakeHeap, 0x0000200F, (ProcWord)&BattleSceneResumeMapMusic, 0x0000200F, (ProcWord)&BMapLoadAgain, 0x0000200F, (ProcWord)&UnitsRequestSmallFaces, 0x00022102, 0x0000010A, 0x00631001, 0x00000000, 0x00002003, (ProcWord)"E_FallSeq", 0x0000100A, 0x0000200F, (ProcWord)&PitfallShovePush, 0x0000100A, 0x0000200F, (ProcWord)&PitfallShoveBreak, 0x0000100A, 0x0000200F, (ProcWord)&PitfallShoveLand, 0x00000000, 0x00002003, (ProcWord)"E_GetoffPitfall", 0x0000200F, (ProcWord)&PitfallDropSetDown, 0x0000100A, 0x0000200F, (ProcWord)&PitfallDropFall, 0x0000100A, 0x00000000, 0x0000200F, (ProcWord)&FriendItemTell, 0x0000100A, 0x0000200F, (ProcWord)&FriendItemUse, 0x00000000, 0x00002003, (ProcWord)"E_RodSeq", 0x0000200F, (ProcWord)&StaffShowUse, 0x0000100A, 0x0000200F, (ProcWord)&ActionApplyResult, 0x00002012, (ProcWord)&ActionChangeClass, 0x00002012, (ProcWord)&ActionTellWeaponRank, 0x00002012, (ProcWord)&ActionTellBrokenWeapon, 0x00000000, 0x00002003, (ProcWord)"E_StealSeq", 0x0000100A, 0x0000200F, (ProcWord)&StealTellItem, 0x0000100A, 0x0000200F, (ProcWord)&StealGiveExp, 0x0000100A, 0x0000200F, (ProcWord)&StealMoveItem, 0x00000000};
#pragma pop

/* tu file MindFinishAction */
#pragma push
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8028E6E8[9] = {0x00002003, (ProcWord)"E_RoundEarth", 0x0000200F, (ProcWord)&RoundTargetsInit, 0x00001001, 0x0000100A, 0x0000200F, (ProcWord)&BoonCureNext, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
// after a blessing come a fight (E_AttackSeq) and an attack on a map object (E_FragSeq). a fight is shown, written back, and
// then the parts that apply run one after the other: class change, weapon rank, a broken weapon, the loot, transformations and
// the passenger of a fallen unit
PORT_SECTION(".data") ProcWord lbl_8028E70C[60] = {0x00002003, (ProcWord)"E_RoundSky", 0x0000200F, (ProcWord)&RoundTargetsInit, 0x00001001, 0x0000100A, 0x0000200F, (ProcWord)&BlessingHealNext, 0x00000000, 0x00002003, (ProcWord)"E_AttackSeq", 0x0000200F, (ProcWord)&AttackBeginNop, 0x0000200F, (ProcWord)&AttackShowFight, 0x0000100A, 0x0000200F, (ProcWord)&ActionApplyResult, 0x00002012, (ProcWord)&ActionChangeClass, 0x0003100C, 0x00031001, 0x00002012, (ProcWord)&ActionTellWeaponRank, 0x00002012, (ProcWord)&ActionTellBrokenWeapon, 0x00002012, (ProcWord)&ActionGiveLoot, 0x00012011, (ProcWord)&ActionStepAttackerGauge, 0x0000100A, 0x0000200F, (ProcWord)&ActionTransformAttacker, 0x00011001, 0x00022011, (ProcWord)&ActionStepTargetGauge, 0x0000100A, 0x0000200F, (ProcWord)&ActionTransformTarget, 0x00021001, 0x00002012, (ProcWord)&ActionDropPassenger, 0x00000000, 0x00002003, (ProcWord)"E_FragSeq", 0x0000200F, (ProcWord)&AttackBeginNop, 0x0000200F, (ProcWord)&AttackShowFight, 0x0000100A, 0x0000200F, (ProcWord)&ActionApplyResult, 0x00002012, (ProcWord)&ActionTellWeaponRank, 0x00002012, (ProcWord)&ActionTellBrokenWeapon, 0x0000200F, (ProcWord)&BreakRunEvent, 0x0000100A, 0x00000000};
#pragma pop

#ifdef __MWERKS__
PORT_C_ENTRY s32 EventRunTaiki(void *A);
#else
PORT_C_ENTRY s32 EventRunTaiki(void *A);
#endif
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventRunGameover(Proc802B0BB8 *arg0);
#else
PORT_C_ENTRY s32 EventRunGameover(sptr arg0);
#endif
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventRunComplete(void *arg0);
#else
PORT_C_ENTRY s32 EventRunComplete(void *arg0);
#endif
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventCheckChapterEnd(void);
#else
PORT_C_ENTRY s32 EventCheckChapterEnd(void);
#endif
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8028E7FC[24] = {0x00002003, (ProcWord)"E_RocDam", 0x0000100A, 0x0000200F, (ProcWord)&RockDamageShow, 0x0000100A, 0x0000200F, (ProcWord)&RockDamageApply, 0x00002012, (ProcWord)&ActionDropPassenger, 0x0000200F, (ProcWord)&RockDamageBury, 0x00002012, (ProcWord)&EventRunTaiki, 0x00002012, (ProcWord)&EventRunGameover, 0x00002012, (ProcWord)&EventRunComplete, 0x00002012, (ProcWord)&EventCheckChapterEnd, 0x0000200F, (ProcWord)&BMapEndDeathMusic, 0x0000100A, 0x00000000};
#pragma pop

/* tu file MindFinishAction */
#pragma push
void UnitGetShovedPosition(void *arg0, void *arg1, s32 arg2, u8 *arg3, u8 *arg4);
void UnitPairup(void *arg0, void *arg1);
u32 *UnitMoveWeaponFirst(void *arg0, s32 arg1);

#pragma force_active on
// what is left to do once an action has been shown: units get to their new places, the dead leave the map
void MindFinishAction(G802F99A8 *MIND) {
  u8 TO_Y;
  u8 TO_X;
  s32 i;
  void *PASSENGER;
  Unit802BB9C4 *FRIEND;

  switch (MIND->MODE) {
  case MIND_SHOVE:
  case MIND_SMITE:
    UnitGetShovedPosition(MIND->UNIT, MIND->TARGET, MIND->VALUE, &TO_X, &TO_Y);
    (*(void (*)(void *MIND, s32 arg1, s32 arg2))&UnitSetPosition)(MIND->TARGET, TO_X, TO_Y);
    UnitUpdatePlace(MIND->TARGET);
    break;
  case MIND_RESCUE:
    UnitPairup(MIND->UNIT, MIND->TARGET);
    break;
  case MIND_ATTACK:
  case MIND_GAMBLE:
  case MIND_VORTEX:
  case MIND_SHOOTER:
    (*(void (*)(void *MIND))&UnitBury)(MIND->UNIT);
    (*(void (*)(void *MIND))&UnitBury)(MIND->TARGET);
    break;
  case MIND_STAFF:
    if (UnitGetEquipWepI(MIND->UNIT) < 0 && lbl_8033AEAC.sides[0].BROKE == 0) {
      UnitMoveWeaponFirst(MIND->UNIT, MIND->SLOT);
    }
    break;
  case MIND_USE:
  case MIND_USE_FRIENDS_ITEM:
    if (!(lbl_8033AEAC.flagsS & BATTLE_CLASS_CHANGE)) {
      BattleWriteBack(&lbl_8033AEAC);
    }
    break;
  case MIND_GIVE: {
    PASSENGER = MIND->UNIT->LINK;
    UnitBreakup(MIND->UNIT, MIND->UX, MIND->UY);
    UnitPairup(MIND->TARGET, PASSENGER);
    break;
  }
  case MIND_TAKE: {
    PASSENGER = MIND->TARGET->LINK;
    UnitBreakup(MIND->TARGET, MIND->TARGET_X, MIND->TARGET_Y);
    UnitPairup(MIND->UNIT, PASSENGER);
    break;
  }
  case MIND_CHANT:
  case MIND_CHANT_ALL:
    for (i = 0; i < *(s32 *)(MIND = (G802F99A8 *)&lbl_802F99C0); i++) {
      FRIEND = KouhoGetUnit(KouhoListGet((List802F99C0 *)MIND, i));
      FRIEND->FLAGS &= ~UNIT_ACTED;
    }
    BattleWriteBack(&lbl_8033AEAC);
    break;
  }
}
#pragma pop
#pragma pop

/* tu file MindDoAction */
#pragma push
/* tu file MindDoAction */
#pragma push
// the locals stand at the top because their declaration order fixes the registers
#pragma use_lmw_stmw on
typedef struct { u8 pad[0x30]; f32 x; f32 y; u8 pad38[0x54 - 0x38]; void *f54; } Proc;
typedef struct { u8 pad[3]; u8 ARG; u8 VALUE; u8 USES; } Trap;
// the same entry as Ent, signed where the game reads it so here
typedef struct { u8 KIND; s8 AMOUNT; u8 ID; u8 FLAGS; } Ent__39;
// an order to an army and the tile it names
typedef struct { u8 ORDER; u8 PAD; s8 X; s8 Y; } Rec4;
#ifdef __MWERKS__
typedef struct { u8 data[8]; } Tmp__39;
#else
typedef ItemSlot Tmp__39;
#endif

void *MuEffectStartBlocking(char *, void *);

void MuEffectSetPosition(void *, f32, f32, f32);
Trap *MapObjectFind(void *, s8, s8, s32);
s8 UnitGetStr(Unit802BB9C4 *);
u8 RollPercent(s32);
#ifdef __MWERKS__
void BattleSetUpUnits(Battle8033AEAC *, Unit802BB9C4 *, Unit802BB9C4 *);
#endif
void BattleFight(Battle8033AEAC *arg0, s32 arg1);
#include "game/proto/battle_exp.h"
PORT_C_ENTRY void BattleSetUpObject(Battle8033AEAC *BATTLE, sptr UNIT, EvEntry80335B58 *TARGET);
void BattleFightObject(Battle8033AEAC *);
ItemSlot *ItemSlotConstruct(ItemSlot *arg0);
void *ItemGetByIndex(s32 ID);
s32 ItemSlotSetItem(void *P, void *Q);
void BattleSetUpUnitWithItem(Battle8033AEAC *arg0, Unit802BB9C4 *arg1, void *arg2);
#ifdef PORT_GAME_SDK
s32 abs(s32);
#endif

#ifdef __MWERKS__
void BattleArmWithItem(Battle8033AEAC *, Tmp__39 *);
#endif
s32 EventRunTalk(void *arg0);

s32 ItemSlotSetByIID(ItemSlot *P, void *ARG);
u8 EventHasPoke(u8 arg0, s8 arg1, s8 arg2);
sptr MapObjectGetRockRoute(void *EVENT);

void TalkOpen(void *arg0, Proc802B0BB8 *arg1);

// the exclamation mark over a unit that is taken by surprise
static inline void *show_surprise(Proc802B0BB8 *PARENT) {
  void *EFFECT = MuEffectStartBlocking("EID_ENCOUNT", PARENT);
  SFXPlay("SFX_SYS_BIKKURI_MARK1", 100);
  return EFFECT;
}

// the scripts inside lbl_8028E588 and the array after it
#define FALL_SEQUENCE_SCRIPT(BASE) (&(BASE)[0x8C / 4])
#define PITFALL_DROP_SCRIPT(BASE) (&(BASE)[0xBC / 4])
#define FRIENDS_ITEM_SCRIPT(BASE) (&(BASE)[0xE0 / 4])
#define STAFF_SEQUENCE_SCRIPT(BASE) (&(BASE)[0xF8 / 4])
#define STEAL_SEQUENCE_SCRIPT(BASE) (&(BASE)[0x130 / 4])
#ifdef __MWERKS__
#define ATTACK_SEQUENCE_SCRIPT(BASE) (&(BASE)[0x1A8 / 4])
#define FRAG_SEQUENCE_SCRIPT(BASE) (&(BASE)[0x230 / 4])
#else
#define ATTACK_SEQUENCE_SCRIPT(BASE) (&lbl_8028E70C[9])
#define FRAG_SEQUENCE_SCRIPT(BASE) (&lbl_8028E70C[43])
#endif

// shoves the target by DISTANCE tiles, or into a pitfall when one is on the way. a target with impregnable stays where it
// is by the chance of its strength
static inline void shove(ProcWord *SCRIPTS, G802F99A8 *MIND, s32 DISTANCE, Proc802B0BB8 *PARENT) {
  s8 TO_X;
  s8 TO_Y;
  FallSequenceProc *FALL;

  if ((u8)UnitTstSkill(((Unit802BB9C4 *)MIND->TARGET)->SKILLS, SID_IMPREGNABLE) && RollPercent(UnitGetStr(MIND->TARGET))) {
    DISTANCE = 0;
  }
  MIND->VALUE = DISTANCE;
  if ((u8)UnitTstSkill(((Unit802BB9C4 *)MIND->TARGET)->SKILLS, SID_FLY) ||
      ((DISTANCE < 1 || (UnitGetShovedPosition(MIND->UNIT, MIND->TARGET, 1, (u8 *)&TO_X, (u8 *)&TO_Y), MapObjectFind(&MAP_OBJECTS, TO_X, TO_Y, MAP_EVENT_PITFALL) == NULL)) &&
       (DISTANCE < 2 || (UnitGetShovedPosition(MIND->UNIT, MIND->TARGET, 2, (u8 *)&TO_X, (u8 *)&TO_Y), MapObjectFind(&MAP_OBJECTS, TO_X, TO_Y, MAP_EVENT_PITFALL) == NULL)))) {
    UnitGetShovedPosition(MIND->UNIT, MIND->TARGET, DISTANCE, (u8 *)&TO_X, (u8 *)&TO_Y);
    (*(void (*)(Unit802BB9C4 *, Unit802BB9C4 *, s32, s32, void *))&MuTackleOpen)(MIND->UNIT, MIND->TARGET, TO_X, TO_Y, PARENT);
  } else {
    FALL = PROC_VIEW_OF(FallSequenceProc, ProcStartBlocking(FALL_SEQUENCE_SCRIPT(SCRIPTS), PARENT));
    FALL->W.X = TO_X;
    FALL->W.Y = TO_Y;
  }
}

// the direction from one unit to another
static inline s32 direction_to(Unit802BB9C4 *FROM, Unit802BB9C4 *TO) {
  s8 TO_X;
  s8 FROM_X;
  s8 TO_Y;
  s8 FROM_Y;
  FROM_X = FROM->X;
  TO_X = TO->X;
  FROM_Y = FROM->Y;
  TO_Y = TO->Y;
  if (FROM_X < TO_X) return STEP_RIGHT;
  if (FROM_X > TO_X) return STEP_LEFT;
  if (FROM_Y < TO_Y) return STEP_DOWN;
  if (FROM_Y > TO_Y) return STEP_UP;
  return STEP_END;
}

static inline s32 distance(s8 X1, s8 X0, s8 Y1, s8 Y0) {
  return (abs)(X1 - X0) + (abs)(Y1 - Y0);
}

#pragma force_active on
// plays the action a unit has decided on and works out what comes of it. returns 1 when there is nothing to show
s32 MindDoAction(G802F99A8 *MIND, Proc802B0BB8 *PARENT) {
  extern void BlessingHealAll(sptr arg0);
  extern void BoonCureAll(sptr arg0);
  u8 DEMAND;
  u8 ORDER;
  s32 i;
  s8 FROM_X;
  void *MARK;
  ProcWord *SCRIPTS;
  u8 KIND;
  Unit802BB9C4 *CARRIER;
  void *PASSENGER;
  Trap *OBJECT;
  Unit802BB9C4 *BREAKER;
  Trap *SHOOTER;
  s32 BACK;
  Unit802BB9C4 *SPEAKER;
  Unit802BB9C4 *LISTENER;
  ItemSlot *LOOT;
  u8 WAVE;
  void *REINFORCEMENTS;
  Unit802BB9C4 *HEALER;
  char *TEXT;
  Ent__39 *ENTRY;
  Unit802BB9C4 *SINGER;
  u8 DIRECTION;
  u8 FLAGS;
  s8 ROCK_Y;
  s8 ORDER_X;
  u8 ID;
  Unit802BB9C4 *OPENER;
  s8 ORDER_Y;
  s8 ROCK_X;
  s8 DEMAND_Y;
  Rec4 *ARMY_ORDER;
  Unit802BB9C4 *SURPRISED;
  Unit802BB9C4 *STOPPED;
  s8 AMOUNT;
  u8 FACING;
  s8 DEMAND_X;
  SCRIPTS = lbl_8028E588;
  KIND = MIND->MODE;
  switch (KIND) {
  case MIND_AMBUSHED:
    SURPRISED = lbl_802F99A8.UNIT;
    MuEffectSetPosition(show_surprise(PARENT), ((Unit802BB9C4 *)SURPRISED)->MODEL_X, ((Unit802BB9C4 *)SURPRISED)->MODEL_Y, ((Unit802BB9C4 *)SURPRISED)->MODEL_Z);
    break;
  case MIND_PITFALL:
    MapObjectFind(&MAP_OBJECTS, MIND->X, MIND->Y, MAP_EVENT_PITFALL);
    BuildPitFallOpen(MIND->X, MIND->Y, PARENT);
    lbl_802F99A8.UNIT->ST.PARALYSE = 1;
    break;
  case MIND_SHOVE:
    shove(SCRIPTS, MIND, 1, PARENT);
    break;
  case MIND_SMITE:
    shove(SCRIPTS, MIND, 2, PARENT);
    break;
  case MIND_RESCUE:
    MuRescueOpen((sptr)MIND->UNIT, (sptr)MIND->TARGET, PARENT);
    break;
  case MIND_DROP:
    // the tile may hold something the player could not see
    switch (lbl_802D49F8.HIDDEN[lbl_802F99A8.STARGET_X + lbl_802F99A8.STARGET_Y * 64]) {
    case HIDDEN_ENEMY:
      MIND->MODE = MIND_AMBUSHED;
      STOPPED = lbl_802F99A8.UNIT;
      MARK = MuEffectStartBlocking("EID_ENCOUNT", PARENT);
      SFXPlay("SFX_SYS_BIKKURI_MARK1", 100);
      MuEffectSetPosition(MARK, ((Unit802BB9C4 *)STOPPED)->MODEL_X, ((Unit802BB9C4 *)STOPPED)->MODEL_Y, ((Unit802BB9C4 *)STOPPED)->MODEL_Z);
      break;
    case HIDDEN_PITFALL:
      ProcStartBlocking(PITFALL_DROP_SCRIPT(SCRIPTS), PARENT);
      break;
    default: {
      CARRIER = MIND->UNIT;
      PASSENGER = CARRIER->LINK;
      UnitBreakup(CARRIER, MIND->TARGET_X, MIND->TARGET_Y);
      MuDropOffOpen((sptr)MIND->UNIT, (sptr)PASSENGER, MIND->STARGET_X, MIND->STARGET_Y, PARENT);
      break;
    }
    }
    break;
  case MIND_ATTACK:
  case MIND_GAMBLE:
    BattleSetUpUnits(&lbl_8033AEAC, PORT_CAST(Unit802BB9C4 *, MIND->UNIT), PORT_CAST(Unit802BB9C4 *, MIND->TARGET));
    BattleFight(&lbl_8033AEAC, MIND->MODE);
    BattleFightExp(&lbl_8033AEAC);
    BattleLogPrint((u8 *)&lbl_8033AEAC.log);
    ProcStartBlocking(ATTACK_SEQUENCE_SCRIPT(SCRIPTS), PARENT);
    break;
  case MIND_BREAK:
    {
      OBJECT = MapObjectFind(&MAP_OBJECTS, MIND->STARGET_X, MIND->STARGET_Y, MAP_EVENT_FRAGILE);
      BREAKER = MIND->UNIT;
      BattleSetUpObject(&lbl_8033AEAC, (sptr)BREAKER, (EvEntry80335B58 *)OBJECT);
    }
    BattleFightObject(&lbl_8033AEAC);
    BattleLogPrint((u8 *)&lbl_8033AEAC.log);
    ProcStartBlocking(FRAG_SEQUENCE_SCRIPT(SCRIPTS), PARENT);
    break;
  case MIND_SHOOTER:
  case MIND_SHOOTER_TILE: {
    Tmp__39 WEAPON;
    SHOOTER = MapObjectFind(&MAP_OBJECTS, lbl_802F99A8.X, lbl_802F99A8.Y, MAP_EVENT_SHOOTER);
    SHOOTER->USES--;
    ItemSlotConstruct((ItemSlot *)&WEAPON);
    ItemSlotSetItem(&WEAPON, ItemGetByIndex(SHOOTER->VALUE));
    if (MIND->MODE == MIND_SHOOTER_TILE) {
      BattleSetUpUnitWithItem(&lbl_8033AEAC, MIND->UNIT, &WEAPON);
      FROM_X = MIND->X;
      lbl_8033AEAC.dist = distance(MIND->STARGET_X, FROM_X, MIND->STARGET_Y, MIND->Y);
      StoneOpen(PARENT);
      ItemSlotDestroy((ItemSlot *)&WEAPON, -1);
    } else {
      BattleSetUpUnits(&lbl_8033AEAC, PORT_CAST(Unit802BB9C4 *, MIND->UNIT), PORT_CAST(Unit802BB9C4 *, MIND->TARGET));
      BattleArmWithItem(&lbl_8033AEAC, &WEAPON);
      BattleFight(&lbl_8033AEAC, MIND->MODE);
      BattleFightExp(&lbl_8033AEAC);
      BattleLogPrint((u8 *)&lbl_8033AEAC.log);
      ProcStartBlocking(ATTACK_SEQUENCE_SCRIPT(SCRIPTS), PARENT);
      ItemSlotDestroy((ItemSlot *)&WEAPON, -1);
    }
    break;
  }
  case MIND_STAFF:
    ProcStartBlocking(STAFF_SEQUENCE_SCRIPT(SCRIPTS), PARENT);
    break;
  case MIND_USE_FRIENDS_ITEM:
    ProcStartBlocking(FRIENDS_ITEM_SCRIPT(SCRIPTS), PARENT);
    lbl_802F99A8.MODE = MIND_USE;
    break;
  case MIND_USE:
    ItemUse(MIND->UNIT, EFFECT_NAME(MIND->UNIT, MIND->SSLOT), PARENT);
    break;
  case MIND_TALK: {
    SPEAKER = MIND->UNIT;
    LISTENER = MIND->TARGET;
    FACING = direction_to(SPEAKER, LISTENER);
    MuRotationToStep(SPEAKER, FACING, 8, PARENT);
    switch (FACING) {
    case STEP_LEFT:
      BACK = STEP_RIGHT;
      break;
    case STEP_RIGHT:
      BACK = STEP_LEFT;
      break;
    case STEP_DOWN:
      BACK = STEP_UP;
      break;
    case STEP_UP:
      BACK = STEP_DOWN;
      break;
    default:
      BACK = STEP_END;
      break;
    }
    MuRotationToStep(MIND->TARGET, BACK, 8, PARENT);
    EventRunTalk(PARENT);
    break;
  }
  case MIND_STEAL: {
    LOOT = UnitGetItemChecked(lbl_802F99A8.TARGET, lbl_802F99A8.SSLOT);
    PROC_VIEW_OF(StealSequenceProc, ProcStartBlocking(STEAL_SEQUENCE_SCRIPT(SCRIPTS), PARENT))->W.SLOT = LOOT;
    break;
  }
  case MIND_REINFORCE: {
    WAVE = lbl_8033A708.F50++;
    REINFORCEMENTS = MapGetReinforcements(WAVE);
    // the last group comes again when there are no more
    if (REINFORCEMENTS == NULL) {
      REINFORCEMENTS = MapGetReinforcements(WAVE - 1);
    }
    if (REINFORCEMENTS != NULL) {
      lbl_802D49F8.units[lbl_802F99A8.X + lbl_802F99A8.Y * 64] = lbl_802F99A8.UNIT->ID;
      DisposGroup(REINFORCEMENTS, PARENT, 0);
    }
    break;
  }
  case MIND_BOON:
    {
      HEALER = MIND->UNIT;
      CollectRestTargets(HEALER, ItemGetByIID("IID_REST"));
    }
    BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
    BattleBeginAction(&lbl_8033AEAC);
    BoonEffectOpen(PARENT, BoonCureAll);
    break;
  case MIND_BLESSING: {
    {
      SINGER = MIND->UNIT;
      CollectHealTargets(SINGER, ItemGetByIID("IID_LIVE"));
    }
    for (i = 0; i < lbl_802F99C0.count; i++) {
      ENTRY = (Ent__39 *)KouhoListGet(&lbl_802F99C0, i);
      FLAGS = ENTRY->FLAGS;
      ID = ENTRY->ID;
      AMOUNT = UnitGetMpow(MIND->UNIT);
      ENTRY->KIND = 3;
      ENTRY->AMOUNT = AMOUNT;
      ENTRY->ID = ID;
      ENTRY->FLAGS = FLAGS;
    }
    BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
    BattleBeginAction(&lbl_8033AEAC);
    BlessingEffectOpen(PARENT, BlessingHealAll);
    break;
  }
  case MIND_ROAR:
    BattleSetUpUnits(&lbl_8033AEAC, PORT_CAST(Unit802BB9C4 *, MIND->UNIT), PORT_CAST(Unit802BB9C4 *, MIND->TARGET));
    BattleBeginAction(&lbl_8033AEAC);
    RoarEffectOpen(PARENT, (sptr)(RoarParalyseTarget));
    break;
  case MIND_CHANT:
  case MIND_CHANT_ALL:
    if (lbl_802F99A8.MODE == MIND_CHANT_ALL) {
      CollectChantTargets(lbl_802F99A8.UNIT);
      BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
    } else {
      KouhoListClear(&lbl_802F99C0);
      (*(void (*)(List802F99C0 *, s8, s8, u8, s32))&KouhoListAdd)(&lbl_802F99C0, lbl_802F99A8.TARGET->X, lbl_802F99A8.TARGET->Y, lbl_802F99A8.TARGET->ID, 0);
      BattleSetUpUnits(&lbl_8033AEAC, PORT_CAST(Unit802BB9C4 *, lbl_802F99A8.UNIT), PORT_CAST(Unit802BB9C4 *, lbl_802F99A8.TARGET));
    }
    BattleBeginAction(&lbl_8033AEAC);
    ChantEffectOpen(PARENT, ChantStart);
    break;
  case MIND_VORTEX: {
    Tmp__39 WEAPON;
    ((Unit802BB9C4 *)MIND->UNIT)->FLAGS |= UNIT_VORTEX_USED;
    ItemSlotConstruct((ItemSlot *)&WEAPON);
    ItemSlotSetByIID((ItemSlot *)&WEAPON, "IID_FLUTTER");
    BattleSetUpUnits(&lbl_8033AEAC, PORT_CAST(Unit802BB9C4 *, MIND->UNIT), PORT_CAST(Unit802BB9C4 *, MIND->TARGET));
    BattleArmWithItem(&lbl_8033AEAC, &WEAPON);
    BattleFight(&lbl_8033AEAC, MIND_ATTACK);
    BattleFightExp(&lbl_8033AEAC);
    BattleLogPrint((u8 *)&lbl_8033AEAC.log);
    ProcStartBlocking(ATTACK_SEQUENCE_SCRIPT(SCRIPTS), PARENT);
    ItemSlotDestroy((ItemSlot *)&WEAPON, -1);
    break;
  }
  case MIND_VISIT:
  case MIND_SEIZE:
  case MIND_ESCAPE:
  case MIND_DESTROY_VILLAGE:
  case MIND_ARRIVE:
  case MIND_LEAVE:
    EventRunPoke(PARENT, KIND, MIND->X, MIND->Y);
    break;
  case MIND_OPEN:
  case MIND_OPEN_DOOR:
  case MIND_OPEN_CHEST:
    if ((lbl_802F99A8.OPENS & OPENS_FOR_GOLD) && lbl_8033A708.PHASE == FACTION_PLAYER) {
      BMSetMoney(&lbl_8033A708, lbl_8033A708.GOLD - 50);
    }
    if (EventHasPoke(MIND_OPEN_DOOR, MIND->STARGET_X, MIND->STARGET_Y)) {
      lbl_802F99A8.MODE = MIND_OPEN_DOOR;
    } else if (EventHasPoke(MIND_OPEN_CHEST, MIND->STARGET_X, MIND->STARGET_Y)) {
      lbl_802F99A8.MODE = MIND_OPEN_CHEST;
    }
    if (lbl_802F99A8.SSLOT < 0) {
      OPENER = MIND->UNIT;
      ItemUse(OPENER, ItemGetByIID("IID_TREASUREKEY"), PARENT);
    } else {
      ItemUse(MIND->UNIT, EFFECT_NAME(MIND->UNIT, MIND->SSLOT), PARENT);
    }
    break;
  case MIND_PUSH_ROCK: {
    Trap *EVENT;
    ROCK_Y = lbl_802F99A8.Y;
    ROCK_X = lbl_802F99A8.X;
    EVENT = MapObjectFind(&MAP_OBJECTS, ROCK_X, ROCK_Y, MAP_EVENT_ROCK);
    DIRECTION = EVENT->ARG;
    BuildRockOpen(ROCK_X, ROCK_Y, DIRECTION, (char *)MapObjectGetRockRoute(EVENT), RockDamageStart, PARENT);
    break;
  }
  case MIND_ORDER:
  case MIND_DEMAND: {
    TEXT = NULL;
    if (KIND == MIND_ORDER) {
      ORDER = MIND->VALUE;
      switch (ORDER) {
      case ORDER_FOLLOW:
        TEXT = "MOD_FOLLOW";
        break;
      case ORDER_NOTHING:
        TEXT = "MOD_NOTHING";
        break;
      case ORDER_MOVE:
        TEXT = "MOD_MOVINST";
        break;
      case ORDER_SAFETY:
        TEXT = "MOD_SAFETY";
        break;
      }
      ORDER_Y = MIND->STARGET_Y;
      ORDER_X = MIND->STARGET_X;
      ARMY_ORDER = BMGetOrder((u8 *)&lbl_8033A708, FACTION_PLAYER);
      ARMY_ORDER->ORDER = ORDER;
      if (ORDER_X >= 0) ARMY_ORDER->X = ORDER_X;
      if (ORDER_Y >= 0) ARMY_ORDER->Y = ORDER_Y;
    } else {
      DEMAND = MIND->VALUE;
      switch (DEMAND) {
      case ORDER_ENTRUST:
        TEXT = "MDM_ENTRUST";
        break;
      case ORDER_NOTHING:
        TEXT = "MDM_NOTHING";
        break;
      case ORDER_FOLLOW:
        break;
      case ORDER_MOVE:
        TEXT = "MDM_MOVINST";
        break;
      case ORDER_SAFETY:
        TEXT = "MDM_SAFETY";
        break;
      }
      DEMAND_Y = MIND->STARGET_Y;
      DEMAND_X = MIND->STARGET_X;
      ARMY_ORDER = BMGetOrder((u8 *)&lbl_8033A708, FACTION_BROTHER);
      ARMY_ORDER->ORDER = DEMAND;
      if (DEMAND_X >= 0) ARMY_ORDER->X = DEMAND_X;
      if (DEMAND_Y >= 0) ARMY_ORDER->Y = DEMAND_Y;
    }
    if (TEXT != NULL && IdentFind(TEXT)) {
      TalkOpen(TEXT, PARENT);
    }
    break;
  }
  case MIND_GIVE:
  case MIND_TAKE:
    break;
  default:
    return 1;
  }
  return 0;
}
#pragma pop
#pragma pop

/* tu file MindEndAction */
#pragma push
s8 UnitGetMove(Unit802BB9C4 *arg0);

#include "game/map/map_look.h"

#pragma force_active on
// ends an action: the script's view of it is kept, the map is drawn up again, and the unit has acted unless GOES_ON
void MindEndAction(G802F99A8 *MIND, u8 GOES_ON) {
  u8 IN_FOG;
  if (MIND->GOES_ON == 0) {
    MIND->LAST_MODE = MIND->MODE;
  }
  MIND->GOES_ON = 0;
  MapUpdateUnits(&lbl_802D49F8);
  IN_FOG = (lbl_80375529 == 1 || lbl_80375529 == 2);
  if (IN_FOG) {
    MapSightChange(NULL);
  }
  if (((Unit802BB9C4 *)MIND->UNIT)->HP != 0) {
    ((Unit802BB9C4 *)MIND->UNIT)->F228.TILES_WALKED += (u16)(UnitGetMove(MIND->UNIT) - MIND->MOVE_LEFT);
    if (GOES_ON == 0) {
      ((Unit802BB9C4 *)MIND->UNIT)->FLAGS |= UNIT_ACTED;
    }
  }
}
#pragma pop

/* tu file MindTakeMoveBack */
#pragma push
#pragma force_active on
// takes a move back
void MindTakeMoveBack(G802F99A8 *MIND) {
  (*(void (*)(void *, u8, u8))&UnitSetPosition)(MIND->UNIT, MIND->UFROM_X, MIND->UFROM_Y);
  UnitUpdatePlace(MIND->UNIT);
  MapUpdateUnits(&lbl_802D49F8);
}
#pragma pop

/* tu file MindPlaceUnit */
#pragma push
#pragma force_active on
// moves the unit to the tile it goes to and takes the steps off its movement
void MindPlaceUnit(G802F99A8 *MIND, s8 X, s8 Y) {
  UnitSetPosition(MIND->UNIT, X, Y);
  UnitUpdatePlace(MIND->UNIT);
  MIND->X = X;
  MIND->Y = Y;
  if (MIND->GOES_ON == 0) {
    MIND->MOVE_LEFT -= lbl_802D49F8.TAIL.DIST[X + (Y << 6)];
  }
}
#pragma pop

/* tu file MindStartSecondMove */
#pragma push
#pragma force_active on
// starts the second move of a unit that can go on after its action
void MindStartSecondMove(G802F99A8 *MIND) {
  Unit802BB9C4 *UNIT = MIND->UNIT; MIND->UFROM_X = UNIT->UX; MIND->UFROM_Y = UNIT->UY;
  MIND->TARGET = 0;
  MIND->MODE = MIND_NONE;
  MIND->SSLOT = -1;
  MIND->X = -1;
  MIND->Y = -1;
  MIND->STARGET_X = -1;
  MIND->STARGET_Y = -1;
  MIND->VALUE = 0;
  MIND->VALUE2 = 0;
  MIND->GOES_ON = 1;
  MIND->USED = 0;
  lbl_802D49F8.units[(s8)MIND->UFROM_X + ((s8)MIND->UFROM_Y << 6)] = 0;
}
#pragma pop

/* tu file MindAllowSecondMove */
#pragma push
#pragma force_active on
// the unit may go on after its action
void MindAllowSecondMove(void *SELF) {
  G802F99A8 *MIND = SELF;
  MIND->GOES_ON = 1;
  ((Unit802BB9C4 *)MIND->UNIT)->FLAGS &= ~(u32)UNIT_ACTED;
}
#pragma pop

/* tu file MindCanMoveAgain */
#pragma push
u64 *ItemGetFlags(ItemSlot *);

#pragma force_active on
// 1 when a unit can go on after its action: its class or its accessory allows it, some movement is left and it did not
// wait, seize or leave the map
s32 MindCanMoveAgain(G802F99A8 *MIND) {
  Unit802BB9C4 *UNIT = MIND->UNIT;
  if (!(u8)UnitTstSkill(UNIT->SKILLS, SID_TWICE)) {
    ItemSlot *ACCESSORY = UnitGetAccessory(UNIT);
    if (ACCESSORY == NULL || ACCESSORY->ITEM == NULL || !(*ItemGetFlags(ACCESSORY) & ITEM_MOVTW)) return 0;
  }
  if (MIND->GOES_ON != 0) return 0;
  if (MIND->MOVE_LEFT == 0) return 0;
  switch (MIND->MODE) {
  case MIND_WAIT:
  case MIND_SEIZE:
  case MIND_ESCAPE:
  case MIND_AMBUSHED:
  case MIND_ARRIVE:
  case MIND_LEAVE:
  case MIND_PITFALL:
    return 0;
  }
  if (UNIT->HP == 0) return 0;
  return UNIT->GROUP->FACTION == lbl_8033A708.PHASE;
}
#pragma pop

/* tu file MindPickUnitInPlace */
#pragma push
#pragma force_active on
// picks a unit for a command that needs no move
void MindPickUnitInPlace(void *SELF, void *TARGET_UNIT) {
  G802F99A8 *MIND = SELF;
  Unit802BB9C4 *UNIT = TARGET_UNIT;
  MIND->UNIT = UNIT;
  MIND->FROM_X = UNIT->X;
  MIND->FROM_Y = UNIT->Y;
  MIND->MOVE_LEFT = (s32)UnitGetMove(UNIT);
  MIND->TARGET = NULL;
  MIND->MODE = MIND_NONE;
  MIND->SSLOT = -1;
  MIND->X = UNIT->X;
  MIND->Y = UNIT->Y;
  MIND->STARGET_X = -1;
  MIND->STARGET_Y = -1;
  MIND->VALUE = 0;
  MIND->VALUE2 = 0;
  MIND->GOES_ON = 0;
}
#pragma pop

/* tu file MindPickUnit */
#pragma push
#pragma force_active on
// picks a unit whose turn begins. its tile counts as free while it moves
void MindPickUnit(G802F99A8 *MIND, Unit802BB9C4 *UNIT) {
  PORT_LEDGER("pick");
  MIND->UNIT = UNIT;
  MIND->FROM_X = UNIT->UX;
  MIND->FROM_Y = UNIT->UY;
  MIND->MOVE_LEFT = (s32)UnitGetMove(UNIT);
  MIND->TARGET = 0;
  MIND->MODE = MIND_NONE;
  MIND->SSLOT = -1;
  MIND->X = -1;
  MIND->Y = -1;
  MIND->STARGET_X = -1;
  MIND->STARGET_Y = -1;
  MIND->VALUE = 0;
  MIND->VALUE2 = 0;
  MIND->GOES_ON = 0;
  MIND->USED = 0;
  lbl_802D49F8.units[MIND->FROM_X + (MIND->FROM_Y << 6)] = 0;
}
#pragma pop

/* tu file MindClear */
#pragma push
#pragma force_active on
// no unit is picked
void MindClear(void *SELF) {
  G802F99A8 *MIND = SELF;
  MIND->UNIT = NULL;
  MIND->FROM_X = -1;
  MIND->FROM_Y = -1;
  MIND->MOVE_LEFT = 0;
  MIND->TARGET = NULL;
  MIND->MODE = MIND_NONE;
  MIND->SSLOT = -1;
  MIND->X = -1;
  MIND->Y = -1;
  MIND->STARGET_X = -1;
  MIND->STARGET_Y = -1;
  MIND->VALUE = 0;
  MIND->VALUE2 = 0;
  MIND->GOES_ON = 0;
  MIND->USED = 0;
}
#pragma pop

/* tu file UnitGetPickKind */
#pragma push
u8 FactionGetRelation(u8 arg0, u8 arg1);

#pragma force_active on
// what can be done with a unit the player picks
u8 UnitGetPickKind(void *SELF) {
    u8 FACTION;
    const Unit802BB9C4 *UNIT = SELF;

    if (SELF == NULL) {
        return PICKED_NOBODY;
    }
    if (UNIT->ST.SLEEP || UNIT->ST.PARALYSE) {
        return PICKED_HELD;
    }
    FACTION = UNIT->GROUP->FACTION;
    if (FactionGetRelation(FACTION, lbl_8033A708.PHASE) == RELATION_HOSTILE) {
        return PICKED_ENEMY;
    }
    if ((FACTION == FACTION_THIRD) && (((u8) lbl_8033A708.PHASE != FACTION_THIRD) || ((u8) lbl_8033A708.CONTROLLERS[FACTION_THIRD] != 1))) {
        return PICKED_THIRD;
    }
    if ((FACTION == FACTION_BROTHER) && (((u8) lbl_8033A708.PHASE != FACTION_BROTHER) || ((u8) lbl_8033A708.CONTROLLERS[FACTION_BROTHER] != 1))) {
        return PICKED_BROTHER;
    }
    if (UNIT->FLAGS & UNIT_ACTED) {
        return PICKED_ACTED;
    }
    return PICKED_READY;
}
#pragma pop

/* tu file MindGetItemSlot */
#pragma push
#pragma force_active on
// the slot of the item the action uses
PORT_C_ENTRY ItemSlot *MindGetItemSlot(G802F99A8 *MIND) {
  return UnitGetItemChecked(MIND->UNIT, MIND->SSLOT);
}
#pragma pop

/* tu file AttackShowFight */
#pragma push
#pragma force_active on
// shows the fight, on the map or in the battle scene
void AttackShowFight(Proc802B0BB8 *PARENT) {
  if (DEBUG_NO_BATTLES == 0) {
    if (lbl_8033AEAC.flags & BATTLE_ON_MAP) {
      MapBattleOpen(PARENT);
    } else {
      lbl_8033AEAC.flags |= BATTLE_IN_SCENE;
      BattleEntry(PARENT);
    }
  }
}
#pragma pop

/* tu file AttackBeginNop */
#pragma push
#pragma force_active on
// a fight begins, nothing to do
void AttackBeginNop(void) {

}
#pragma pop

/* tu file BattleSceneIsRunning */
#pragma push
#pragma force_active on
// 1 while the battle scene runs
u8 BattleSceneIsRunning(void) {
  return ProcFind(lbl_8028E588) != NULL;
}
#pragma pop

/* tu file BattleSceneFreeHeap */
#pragma push
void ArenaDestroyLowHeap(void);

#pragma force_active on
// frees the files of the battle scene
void BattleSceneFreeHeap(void) {
    ArenaDestroyLowHeap();
}
#pragma pop

/* tu file BattleSceneMakeHeap */
#pragma push
M2C_UNK ArenaCreateLowHeap(void *, s32, void *);
s32 ArenaGetFreeSize();

#pragma force_active on
// sets memory aside for the files of the battle scene
void BattleSceneMakeHeap(void) {
    ArenaCreateLowHeap(((u8 *)"BATTLE_FILE"), ArenaGetFreeSize(), ((u8 *)"-"));
}
#pragma pop

/* tu file BattleSceneBackToMap */
#pragma push
void UnitModelHideDead(void *);

#pragma force_active on
// the map comes back after the battle scene, without the unit that fell. with a class change to come the script skips the
// rest
void BattleSceneBackToMap(void *PROC) {
  s32 FLAGS;
  void *LOSER;

  FLAGS = lbl_8033AEAC.flagsS;
  if ((FLAGS & BATTLE_CLASS_CHANGE_DUE) && (FLAGS & BATTLE_IN_SCENE)) {
    ProcGoto(PROC, 99);
  }
  LOSER = BattleGetFallen(&lbl_8033AEAC);
  if (LOSER != NULL) {
    UnitModelHideDead(((Battle8033AEACSide *)LOSER)->original);
  }
}
#pragma pop

/* tu file BattleSceneResumeMapMusic */
#pragma push
#ifdef __MWERKS__
u8 EventFlagGet(void *, char *);
#define EVENT_FLAGS lbl_8033A708.FB4
#endif
#ifndef __MWERKS__
#include "game/proto/event_functions_apart.h"
#define EVENT_FLAGS (&lbl_8033A708.EVENT_FLAGS)
#endif

static inline void fade_in(u8 CHANNEL, s32 FRAMES) {
  struct Slot80339F08 *SLOT = &BGM_SLOTS[CHANNEL];
  if (!EventFlagGet(EVENT_FLAGS, "gf_gameover")) {
    SoundMapMusicOn();
    (*(void (*)(void *, s16))&SoundResume)(SLOT, FRAMES);
    SoundFadeTo((u8 *)SLOT, 100, FRAMES);
  }
}
#pragma force_active on
// the music of the map comes back, unless the game is lost
void BattleSceneResumeMapMusic(void) {
  fade_in(0, 1000);
}
#pragma pop
