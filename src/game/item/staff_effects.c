#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/map/target_list.h"
#include "game/map/mind_record.h"
#include "game/map/map_look.h"
#include "game/item/item_ids.h"
#include "game/map/map_grids.h"
#include "game/map/mind_ids.h"
#include "game/proto/battle_log.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/battle_functions.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/army.h"
#include "game/proto/unit_action.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/command_targets.h"
#include "game/proto/unit_stats.h"
#include "game/proto/map_effects.h"
#include "game/proto/staff_effects.h"
#ifndef __MWERKS__
#include "game/item/item_effect.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the staves. each has three functions (BattleAction80299298): whether somebody is there to use it on, the one that lets the player pick
// the target, and the one that uses it. that one works out the result in lbl_8033AEAC and starts what is shown on the map. the
// functions stand in the reverse order of the table below

// the strings of the file and those before it, in the original's order. the function itself is stripped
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
  P[28] = "E_WarpSeq";
  P[29] = "E_HamSeq";
  P[30] = "IID_LIVE_UFX";
  P[31] = "IID_REBLOW_UFX";
  P[32] = "IID_RELIVE_UFX";
  P[33] = "IID_RECOVER_UFX";
  P[34] = "IID_RESERVE_UFX";
  P[35] = "IID_REST_UFX";
  P[36] = "IID_MSHIELD_UFX";
  P[37] = "IID_SLEEP_UFX";
  P[38] = "IID_SILENCE_UFX";
  P[39] = "IID_BERSERK_UFX";
  P[40] = "IID_WARP_UFX";
  P[41] = "IID_RESCUE_UFX";
  P[42] = "IID_UNLOCK_UFX";
  P[43] = "IID_HAMMERNE_UFX";
  P[44] = "IID_TORCH_UFX";
  P[45] = "IID_GODDESSROD_UFX";
  P[46] = "\216g\227p:%s\012";
  P[47] = "\217C\225\234:%s\012";
  P[48] = "IID_LIVE";
  P[49] = "IID_RELIVE";
  P[50] = "IID_RECOVER";
  P[51] = "IID_REBLOW";
  P[52] = "IID_RESERVE";
  P[53] = "IID_GODDESSROD";
  P[54] = "IID_VULNERARY";
  P[55] = "IID_DETOXDRUG";
  P[56] = "IID_HOLYWATER";
  P[57] = "IID_ELIXIR";
  P[58] = "IID_JACKLIGHT";
  P[59] = "IID_REST";
  P[60] = "IID_SILENCE";
  P[61] = "IID_SLEEP";
  P[62] = "IID_HAMMERNE";
  P[63] = "IID_MSHIELD";
  P[64] = "IID_TORCH";
}

extern ProcWord WarpSelectScript[];
extern ProcWord HammerneSelectScript[];

#ifdef __MWERKS__
void BattleStaffExp(void *BATTLE);
#else
PORT_C_ENTRY void BattleStaffExp(Battle8033AEAC *BATTLE);
#endif
void ItemShowEffect(uptr STAFF, sptr PARENT, sptr CALLBACK);

// the rows of the table behind HammerneSelectScript
enum StaffEffect {
  // heal, mend, recover and physic
  STAFF_HEALS,
  STAFF_FORTIFY,
  STAFF_RESTORE,
  STAFF_WARD,
  STAFF_SLEEP,
  STAFF_SILENCE,
  STAFF_BERSERK,
  STAFF_WARP,
  STAFF_RESCUE,
  STAFF_UNLOCK,
  STAFF_HAMMERNE,
  STAFF_TORCH,
  STAFF_ASHERA,
  STAFF_EFFECTS
};

#define OPENED_BY_UNLOCK (0x40 | OPENS_DOORS | OPENS_CHESTS)

static inline ItemSlot *used_staff(void) {
  return MindGetItemSlot(&lbl_802F99A8);
}

// the user alone, or with the target
static inline void begin_staff(void) {
  BattleSetUpUnit(&lbl_8033AEAC, lbl_802F99A8.UNIT, -1);
  BattleUseStaff(&lbl_8033AEAC, lbl_802F99A8.SLOT);
}

static inline void begin_staff_on_target(void) {
  BattleSetUpUnits(&lbl_8033AEAC, PORT_CAST(Unit802BB9C4 *, lbl_802F99A8.UNIT), PORT_CAST(Unit802BB9C4 *, lbl_802F99A8.TARGET));
  BattleUseStaff(&lbl_8033AEAC, lbl_802F99A8.SLOT);
}

#pragma push
#pragma opt_propagation off

typedef struct {
  u8 BYTES[0x10];
} StaffEffectWords;

typedef struct {
  u8 SCRIPTS[0x58];
  StaffEffectWords EFFECTS[STAFF_EFFECTS];
} StaffScriptsAndEffects;

#pragma force_active on
// makes the effects of the staves known by name, as ItemEffectsRegister does for the items
void StaffEffectsRegister(void) {
#ifdef __MWERKS__
  StaffScriptsAndEffects *TABLE = &(*(StaffScriptsAndEffects (*))&WarpSelectScript);
#define EFFECT_ENTRY(N) (&TABLE->EFFECTS[N])
#else
  static BattleAction80299298 EFFECTS[STAFF_EFFECTS];
  for (u32 i = 0; i < STAFF_EFFECTS; i++) {
    const ProcWord *ROW = &HammerneSelectScript[11 + i * 4];
    EFFECTS[i] = port_battle_action(ROW[0], (u32)ROW[1], ROW[2], ROW[3]);
  }
#define EFFECT_ENTRY(N) (&EFFECTS[N])
#endif

  IdentAdd("IID_LIVE_UFX", EFFECT_ENTRY(STAFF_HEALS));
  IdentAdd("IID_REBLOW_UFX", EFFECT_ENTRY(STAFF_HEALS));
  IdentAdd("IID_RELIVE_UFX", EFFECT_ENTRY(STAFF_HEALS));
  IdentAdd("IID_RECOVER_UFX", EFFECT_ENTRY(STAFF_HEALS));
  IdentAdd("IID_RESERVE_UFX", EFFECT_ENTRY(STAFF_FORTIFY));
  IdentAdd("IID_REST_UFX", EFFECT_ENTRY(STAFF_RESTORE));
  IdentAdd("IID_MSHIELD_UFX", EFFECT_ENTRY(STAFF_WARD));
  IdentAdd("IID_SLEEP_UFX", EFFECT_ENTRY(STAFF_SLEEP));
  IdentAdd("IID_SILENCE_UFX", EFFECT_ENTRY(STAFF_SILENCE));
  IdentAdd("IID_BERSERK_UFX", EFFECT_ENTRY(STAFF_BERSERK));
  IdentAdd("IID_WARP_UFX", EFFECT_ENTRY(STAFF_WARP));
  IdentAdd("IID_RESCUE_UFX", EFFECT_ENTRY(STAFF_RESCUE));
  IdentAdd("IID_UNLOCK_UFX", EFFECT_ENTRY(STAFF_UNLOCK));
  IdentAdd("IID_HAMMERNE_UFX", EFFECT_ENTRY(STAFF_HAMMERNE));
  IdentAdd("IID_TORCH_UFX", EFFECT_ENTRY(STAFF_TORCH));
  IdentAdd("IID_GODDESSROD_UFX", EFFECT_ENTRY(STAFF_ASHERA));
#undef EFFECT_ENTRY
}
#pragma pop

#pragma use_lmw_stmw on
#pragma force_active on
// torch: the user sees further for four turns
s32 StaffUseTorch(void *PARENT) {
  begin_staff();
  BattleStaffExp(&lbl_8033AEAC);
  lbl_8033AEAC.sides[0].unit.ST.TORCH = 4;
  TorchStaffEffectOpen(PARENT, 0);
  return 0;
}

#pragma push
#pragma cplusplus on
static inline bool has_fog(void) {
  return lbl_80375529 == SIGHT_FOG || lbl_80375529 == SIGHT_DARK_FOG;
}

extern "C" s32 StaffTorchIsUseful(void) {
  if (!has_fog()) {
    return 0;
  }
  return UnitStatesAllowTorch(&lbl_802F99A8.UNIT->ST);
}
#pragma pop

// hammerne: the item VALUE of the target gets all its uses back. the debug build says what was used and what was repaired
s32 StaffUseHammerne(sptr PARENT) {
  ItemSlot *REPAIRED;

  DebugPrint("\216g\227p:%s\012", ItemSlotGetName((ItemSlot *)used_staff()));
  DebugPrint("\217C\225\234:%s\012", ItemSlotGetName(UnitGetItem(lbl_802F99A8.TARGET, lbl_802F99A8.VALUE)));
  REPAIRED = UnitGetItem(lbl_802F99A8.TARGET, lbl_802F99A8.VALUE);
  REPAIRED->USES = REPAIRED->ITEM ? REPAIRED->ITEM->COMBAT[ITEM_MAX_USES] : 0;
  begin_staff_on_target();
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, PARENT, 0);
  return 0;
}

void StaffSelectHammerne(void *PARENT) {
  ProcStartBlocking(HammerneSelectScript, (Proc802B0BB8 *)PARENT);
}

s32 StaffHammerneIsUseful(void *USER) {
  CollectHammerneTargets(USER);
  return lbl_802F99C0.count != 0;
}

// unlock. what uses it is in key_effect_apply.c
void StaffSelectUnlock(sptr PARENT) {
  u8 OPENS;

  OPENS = OPENED_BY_UNLOCK;
  MindSetKey(&lbl_802F99A8, &OPENS);
  SelectLockForKey(PARENT);
}

typedef struct OpensByte {
  u8 BITS;
} OpensByte;

#ifdef __MWERKS__
void CollectLocksForKey(void *UNIT, OpensByte *OPENS);
#else
PORT_C_ENTRY void CollectLocksForKey(Unit802BB9C4 *UNIT, u8 OPENS);
#endif

s32 StaffUnlockIsUseful(void) {
  OpensByte STAFF;
  OpensByte OPENS;
  STAFF.BITS = OPENED_BY_UNLOCK;
  MindSetKey(&lbl_802F99A8, &STAFF.BITS);
  OPENS.BITS = lbl_802F99A8.OPENS;
#ifdef __MWERKS__
  CollectLocksForKey(lbl_802F99A8.UNIT, &OPENS);
#else
  CollectLocksForKey(lbl_802F99A8.UNIT, OPENS.BITS);
#endif
  return lbl_802F99C0.count != 0;
}

// the ashera staff
s32 StaffUseAshera(void *PARENT) {
  extern void StaffAsheraApply();
  begin_staff();
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, (sptr)PARENT, (sptr)StaffAsheraApply);
  return 0;
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// all friends get their full hp and lose every state, and so does the copy of the user in the battle
void StaffAsheraApply(void) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;
  FactionMaskForQuery(2, FACTIONS);
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      UnitSetHP(UNIT, UnitGetMaxHP(UNIT));
      UnitStatesCureAll(&UNIT->ST);
    }
  }
  UnitSetHP(&lbl_8033AEAC.sides[0].unit, UnitGetMaxHP(&lbl_8033AEAC.sides[0].unit));
  UnitStatesCureAll(&lbl_8033AEAC.sides[0].unit.ST);
}

s32 StaffAsheraIsUseful(void) {
  return 1;
}

// warp. the player has picked the target and its new tile (SelectWarpTarget, SelectWarpTile)
s32 StaffUseWarp(sptr PARENT) {
  G802F99A8 *MIND = &lbl_802F99A8;

  UnitSetPosition((Unit802BB9C4 *)MIND->TARGET, MIND->STARGET_X, MIND->STARGET_Y);
  BattleSetUpUnits(&lbl_8033AEAC, PORT_CAST(Unit802BB9C4 *, lbl_802F99A8.UNIT), PORT_CAST(Unit802BB9C4 *, MIND->TARGET));
  BattleUseStaff(&lbl_8033AEAC, lbl_802F99A8.SLOT);
  BattleStaffExp(&lbl_8033AEAC);
  WarpEffectOpen(MIND->STARGET_X, MIND->STARGET_Y, PARENT);
  return 0;
}

void StaffSelectWarp(void *PARENT) {
  ProcStartBlocking(WarpSelectScript, (Proc802B0BB8 *)PARENT);
}

// for warp and ward
s32 StaffHasNeighbours(void *USER) {
  CollectAdjacentFriends(USER);
  return lbl_802F99C0.count != 0;
}

// rescue: the target comes to the free tile nearest to the user
s32 StaffUseRescue(sptr PARENT) {
  void *TARGET;
  s8 X;
  s8 Y;

  TARGET = lbl_802F99A8.TARGET;
  X = lbl_802F99A8.UNIT->X;
  Y = lbl_802F99A8.UNIT->Y;
  // the user's own tile is not free
  lbl_802D49F8.units[X + Y * 64] = 0xFF;
  UnitFindRescueTile(TARGET, &X, &Y);
  UnitSetPosition((Unit802BB9C4 *)TARGET, X, Y);
  begin_staff_on_target();
  BattleStaffExp(&lbl_8033AEAC);
  RescueEffectOpen(X, Y, PARENT);
  return 1;
}

s32 StaffRescueIsUseful(void *USER, void *STAFF) {
  CollectRescueStaffTargets(USER, STAFF);
  return lbl_802F99C0.count != 0;
}

// ward: resistance goes up by 7, one less each turn
s32 StaffUseWard(sptr PARENT) {
  begin_staff_on_target();
  lbl_8033AEAC.sides[1].unit.ST.MSHIELD = 7;
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, PARENT, 0);
  return 0;
}

// berserk. it only logs whether it worked, the state is not set
s32 StaffUseBerserk(sptr PARENT) {
  begin_staff_on_target();
  if (RollPercent((s32)UnitGetStaffHitRate(lbl_802F99A8.UNIT, lbl_802F99A8.TARGET)) && !UnitIsBoss((sptr)lbl_802F99A8.TARGET)) {
    BattleLogStaffResult(&lbl_8033AEAC, 1);
  } else {
    BattleLogStaffResult(&lbl_8033AEAC, 0);
  }
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, PARENT, 0);
  return 0;
}

s32 StaffUseSilence(sptr PARENT) {
  begin_staff_on_target();
  if (RollPercent(UnitGetStaffHitRate(lbl_802F99A8.UNIT, lbl_802F99A8.TARGET)) && !UnitIsBoss((sptr)lbl_802F99A8.TARGET)) {
    lbl_8033AEAC.sides[1].unit.ST.SILENCE = 5;
    BattleLogStaffResult(&lbl_8033AEAC, 1);
  } else {
    BattleLogStaffResult(&lbl_8033AEAC, 0);
  }
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, PARENT, 0);
  return 0;
}

s32 StaffUseSleep(sptr PARENT) {
  begin_staff_on_target();
  if (RollPercent(UnitGetStaffHitRate(lbl_802F99A8.UNIT, lbl_802F99A8.TARGET)) && !UnitIsBoss((sptr)lbl_802F99A8.TARGET)) {
    lbl_8033AEAC.sides[1].unit.ST.SLEEP = 5;
    BattleLogStaffResult(&lbl_8033AEAC, 1);
  } else {
    BattleLogStaffResult(&lbl_8033AEAC, 0);
  }
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, PARENT, 0);
  return 0;
}

// for sleep, silence and berserk
s32 StaffHasEnemies(void *USER, void *STAFF) {
  CollectStatusStaffTargets(USER, STAFF);
  return lbl_802F99C0.count != 0;
}

s32 StaffUseRestore(void *PARENT) {
  extern void StaffRestoreApply();
  begin_staff_on_target();
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, (sptr)PARENT, (sptr)StaffRestoreApply);
  return 0;
}

#pragma push
#pragma opt_propagation off
// restore: the target loses every state, its copy in the battle and the unit itself
void StaffRestoreApply(void) {
  Battle8033AEAC *BATTLE = &lbl_8033AEAC;
  UnitStatesCureAll(&BATTLE->sides[1].unit.ST);
  UnitStatesCureAll(&((Unit802BB9C4 *)BATTLE->sides[1].original)->ST);
}
#pragma pop

s32 StaffRestoreIsUseful(void *USER, void *STAFF) {
  CollectRestTargets(USER, STAFF);
  return lbl_802F99C0.count != 0;
}

// what a staff gives back, the user's magic is added to it
static inline s32 staff_healing(uptr STAFF) {
  if (STAFF == (uptr)ItemGetByIID("IID_LIVE")) {
    return 10;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_RELIVE")) {
    return 20;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_RECOVER")) {
    return 80;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_REBLOW")) {
    return 10;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_RESERVE")) {
    return 10;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_GODDESSROD")) {
    return 80;
  }
  return 0;
}

// fortify: every hurt friend in range gets hp at once, before anything is shown
s32 StaffUseFortify(sptr PARENT) {
  void *USER;
  uptr STAFF;
  s32 HEALING;
  s32 i;

  USER = lbl_802F99A8.UNIT;
  STAFF = (uptr)used_staff()->ITEM;
  HEALING = staff_healing(STAFF) + UnitGetMpow((Unit802BB9C4 *)USER);
  CollectHealTargets(USER, (void *)STAFF);
  for (i = 0; i < lbl_802F99C0.count; i++) {
    Unit802BB9C4 *TARGET = KouhoGetUnit(KouhoListGet(&lbl_802F99C0, i));
    UnitSetHP(TARGET, HEALING + TARGET->HP);
  }
  begin_staff();
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, PARENT, 0);
  return 0;
}

// the staves that heal one unit
s32 StaffUseHeal(sptr PARENT) {
  uptr STAFF;
  void *USER;
  s32 HEALING;

  begin_staff_on_target();
  STAFF = (uptr)used_staff()->ITEM;
  USER = lbl_802F99A8.UNIT;
  HEALING = staff_healing(STAFF);
  BattleChangeTargetHP(&lbl_8033AEAC, HEALING + (s32)UnitGetMpow((Unit802BB9C4 *)USER));
  BattleStaffExp(&lbl_8033AEAC);
  ItemShowEffect((uptr)used_staff()->ITEM, PARENT, 0);
  return 0;
}

// for every staff that heals
s32 StaffHasHurtFriends(void *USER, void *STAFF) {
  CollectHealTargets(USER, STAFF);
  return lbl_802F99C0.count != 0;
}

// shows on the map what an item or a staff does. CALLBACK changes the units at the moment it hits
void ItemShowEffect(uptr ITEM, sptr PARENT, sptr CALLBACK) {
  if (ITEM == (uptr)ItemGetByIID("IID_VULNERARY")) {
    VulneraryEffectOpen((void *)PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_DETOXDRUG")) {
    AntitoxinEffectOpen((void *)PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_HOLYWATER")) {
    PureWaterEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_ELIXIR")) {
    ElixirEffectOpen((void *)PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_JACKLIGHT")) {
    TorchEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_LIVE")) {
    HealEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_RELIVE")) {
    MendEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_RECOVER")) {
    RecoverEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_REBLOW")) {
    PhysicEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_RESERVE")) {
    FortifyEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_REST")) {
    RestoreEffectOpen(PARENT, CALLBACK);
  } else if (ITEM == (uptr)ItemGetByIID("IID_SILENCE")) {
    SilenceEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_SLEEP")) {
    SleepEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_HAMMERNE")) {
    HammerneEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_MSHIELD")) {
    WardEffectOpen(PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_TORCH")) {
    TorchStaffEffectOpen((void *)PARENT, 0);
  } else if (ITEM == (uptr)ItemGetByIID("IID_GODDESSROD")) {
    FortifyEffectOpen(PARENT, CALLBACK);
  }
}

// the same numbers for the window that says how much a unit will have. a call of the inline gives other code here
s32 StaffGetHealing(uptr STAFF) {
  if (STAFF == (uptr)ItemGetByIID("IID_LIVE")) {
    return 10;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_RELIVE")) {
    return 20;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_RECOVER")) {
    return 80;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_REBLOW")) {
    return 10;
  }
  if (STAFF == (uptr)ItemGetByIID("IID_RESERVE")) {
    return 10;
  }
  return STAFF == (uptr)ItemGetByIID("IID_GODDESSROD") ? 80 : 0;
}

PORT_C_BEGIN
PORT_C_ENTRY void SelectWarpTarget(void *PROC);
PORT_C_ENTRY void SelectWarpTile(sptr PROC);
PORT_C_ENTRY void SelectHammerneTarget(sptr PROC);
PORT_C_ENTRY void SelectHealTarget(uptr PARENT);
PORT_C_ENTRY void SelectRestTarget(sptr PARENT);
PORT_C_ENTRY void SelectMShieldTarget(sptr PARENT);
PORT_C_ENTRY void SelectStatusStaffTarget(sptr PARENT);
PORT_C_ENTRY void SelectRescueStaffTarget(sptr PARENT);
PORT_C_END
PORT_C_ENTRY void HammerneMenuOpen(Proc802B0BB8 *PROC);
#ifdef __MWERKS__
s32 KeyEffectApply(void *PARENT);
#else
PORT_C_ENTRY s32 KeyEffectApply(void *PARENT);
#endif

// the player picks a unit, then the tile it goes to. label 0x63 is the way back
PORT_SECTION(".data") ProcWord WarpSelectScript[11] = {
  0x00002003, (ProcWord)"E_WarpSeq",
  0x0000200F, (ProcWord)&SelectWarpTarget,
  0x0000100A,
  0x00631201,
  0x0000200F, (ProcWord)&SelectWarpTile,
  0x0000100A,
  0x00631001,
  0x00000000
};

// the player picks a unit, then one of its items. behind the script are the rows of StaffEffect: is it of use, a word of flags, the
// choice of the target and the use
PORT_SECTION(".data") ProcWord HammerneSelectScript[63] = {
  0x00002003, (ProcWord)"E_HamSeq",
  0x0000200F, (ProcWord)&SelectHammerneTarget,
  0x0000100A,
  0x00631201,
  0x0000200F, (ProcWord)&HammerneMenuOpen,
  0x0000100A,
  0x00631001,
  0x00000000,
  (ProcWord)&StaffHasHurtFriends, 0x01000000, (ProcWord)&SelectHealTarget, (ProcWord)&StaffUseHeal,
  (ProcWord)&StaffHasHurtFriends, 0x01000000, 0x00000000, (ProcWord)&StaffUseFortify,
  (ProcWord)&StaffRestoreIsUseful, 0x01000000, (ProcWord)&SelectRestTarget, (ProcWord)&StaffUseRestore,
  (ProcWord)&StaffHasNeighbours, 0x01000000, (ProcWord)&SelectMShieldTarget, (ProcWord)&StaffUseWard,
  (ProcWord)&StaffHasEnemies, 0x01000000, (ProcWord)&SelectStatusStaffTarget, (ProcWord)&StaffUseSleep,
  (ProcWord)&StaffHasEnemies, 0x01000000, (ProcWord)&SelectStatusStaffTarget, (ProcWord)&StaffUseSilence,
  (ProcWord)&StaffHasEnemies, 0x01000000, (ProcWord)&SelectStatusStaffTarget, (ProcWord)&StaffUseBerserk,
  (ProcWord)&StaffHasNeighbours, 0x01000000, (ProcWord)&StaffSelectWarp, (ProcWord)&StaffUseWarp,
  (ProcWord)&StaffRescueIsUseful, 0x01000000, (ProcWord)&SelectRescueStaffTarget, (ProcWord)&StaffUseRescue,
  (ProcWord)&StaffUnlockIsUseful, 0x01000000, (ProcWord)&StaffSelectUnlock, (ProcWord)&KeyEffectApply,
  (ProcWord)&StaffHammerneIsUseful, 0x01000000, (ProcWord)&StaffSelectHammerne, (ProcWord)&StaffUseHammerne,
  (ProcWord)&StaffTorchIsUseful, 0x01000000, 0x00000000, (ProcWord)&StaffUseTorch,
  (ProcWord)&StaffAsheraIsUseful, 0x01000000, 0x00000000, (ProcWord)&StaffUseAshera
};
