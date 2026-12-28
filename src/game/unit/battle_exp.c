#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/battle_exp.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_functions.h"
#include "game/map/game_state.h"
#include "game/battle/battle_record.h"
#include "game/item/item_record.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_functions.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80272EC8(const char **P) {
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
  P[28] = "\216\251\225\252\203L\203\203\203\211\203N\203^\220\254\222\267\222[\220\224\012";
  P[29] = "HP    %5.2f (%+3d)\012";
  P[30] = "\227\315    %5.2f (%+3d)\012";
  P[31] = "\226\202\227\315  %5.2f (%+3d)\012";
  P[32] = "\213Z    %5.2f (%+3d)\012";
  P[33] = "\221\254\202\263  %5.2f (%+3d)\012";
  P[34] = "\215K\211^  %5.2f (%+3d)\012";
  P[35] = "\216\347\224\365  %5.2f (%+3d)\012";
  P[36] = "\226\202\226h  %5.2f (%+3d)\012";
  P[37] = "\201{\223G\220E\213\306\222[\220\224\012";
  P[38] = "\201{\216g\227p\225\220\212\355\012";
  P[39] = "\201{\221\225\224\365\203A\203N\203Z\203T\203\212\012";
  P[40] = "\217\343\213L\222l\202\360\203p\201[\203Z\203\223\203g\225\317\212\267(%d%%)\012";
  P[41] = "\211\301\216Z\221O\201A\203\206\203j\203b\203g\220\254\222\267\222[\220\224\012";
  P[42] = "  HP  str mpow tech quic luck  def mdef\012";
  P[43] = " %3d  %3d  %3d  %3d  %3d  %3d  %3d  %3d\012";
  P[44] = "\211\301\216Z\214\343\201A\203\206\203j\203b\203g\220\254\222\267\222[\220\224\012";
  P[45] = "\212l\223\276\214o\214\261\222l:%d (\220\355\223\254\214o\214\261\222l:%d/\217\237\227\230\214o\214\261\222l:%d)\012";
}

/* tu file BattleGainExp */
#pragma push
extern const f32 lbl_803771B0;

/* tu file BattleGainExp */
#pragma push
typedef struct { f32 v[8]; } Growth;
typedef s8 StatBytes[8];

#include "game/proto/unit_stats.h"
#include "game/proto/difficulty.h"
u8 BMIsFixedGrowth(void);
extern const f32 lbl_8037719C;

static inline void print_growth(Growth *GROWTH, StatBytes *GAINS) {
  StatBytes NO_GAINS;
  if (GAINS == NULL) {
    GAINS = &NO_GAINS;
    NO_GAINS[7] = 0;
    NO_GAINS[6] = 0;
    NO_GAINS[5] = 0;
    NO_GAINS[4] = 0;
    NO_GAINS[3] = 0;
    NO_GAINS[2] = 0;
    NO_GAINS[1] = 0;
    NO_GAINS[0] = 0;
  }
  DebugPrint("HP    %5.2f (%+3d)\012", (*GAINS)[0], GROWTH->v[0]);
  DebugPrint("\227\315    %5.2f (%+3d)\012", (*GAINS)[1], GROWTH->v[1]);
  DebugPrint("\226\202\227\315  %5.2f (%+3d)\012", (*GAINS)[2], GROWTH->v[2]);
  DebugPrint("\213Z    %5.2f (%+3d)\012", (*GAINS)[3], GROWTH->v[3]);
  DebugPrint("\221\254\202\263  %5.2f (%+3d)\012", (*GAINS)[4], GROWTH->v[4]);
  DebugPrint("\215K\211^  %5.2f (%+3d)\012", (*GAINS)[5], GROWTH->v[5]);
  DebugPrint("\216\347\224\365  %5.2f (%+3d)\012", (*GAINS)[6], GROWTH->v[6]);
  DebugPrint("\226\202\226h  %5.2f (%+3d)\012", (*GAINS)[7], GROWTH->v[7]);
}

static inline void add_growth(Growth *GROWTH, StatBytes *GAINS) {
  GROWTH->v[0] += (*GAINS)[0];
  GROWTH->v[1] += (*GAINS)[1];
  GROWTH->v[2] += (*GAINS)[2];
  GROWTH->v[3] += (*GAINS)[3];
  GROWTH->v[4] += (*GAINS)[4];
  GROWTH->v[5] += (*GAINS)[5];
  GROWTH->v[6] += (*GAINS)[6];
  GROWTH->v[7] += (*GAINS)[7];
}

static inline void add_item_growth(Growth *GROWTH, ItemSlot *SLOT) {
  if (SLOT != NULL && SLOT->ITEM != NULL) {
    add_growth(GROWTH, &SLOT->ITEM->GROWTH);
  }
}

static inline void print_counters(Battle8033AEACSide *SIDE) {
  DebugPrint("  HP  str mpow tech quic luck  def mdef\012");
  DebugPrint(" %3d  %3d  %3d  %3d  %3d  %3d  %3d  %3d\012", SIDE->unit.GROW[STAT_HP], SIDE->unit.GROW[STAT_STRENGTH], SIDE->unit.GROW[STAT_MAGIC], SIDE->unit.GROW[STAT_SKILL], SIDE->unit.GROW[STAT_SPEED], SIDE->unit.GROW[STAT_LUCK], SIDE->unit.GROW[STAT_DEFENSE], SIDE->unit.GROW[STAT_RESISTANCE]);
}

#pragma opt_common_subs off
#pragma force_active on
// gives a side experience and the level up that comes with it. in the growth mode without chance experience also feeds the
// growth counters: the growths of the person, the FOE's class, the weapon and the accessory together, times the share of a
// level that was earned
void BattleGainExp(Battle8033AEACSide *SIDE, u8 EXP, Battle8033AEACSide *FOE, Battle8033AEACLog *LOG) {
  Growth GROWTH;
  Unit802BB9C4Person *PERSON;
  Unit802BB9C4Class *CLASS;

  if (BMIsFixedGrowth() == 0) {
    if (EXP != 0) {
      lbl_8033AEAC.flags |= BATTLE_EXP_GAINED;
    }
    EXP += UnitGetExp(&SIDE->unit);
    if (EXP >= 100) {
      EXP -= 100;
      SIDE->unit.SLEVEL++;
      lbl_8033AEAC.flags |= BATTLE_LEVEL_UP;
      if (SIDE->unit.SLEVEL > LEVEL_CAP) {
        SIDE->unit.FLAGS |= UNIT_CLASS_CHANGE_DUE;
        lbl_8033AEAC.flags |= BATTLE_CLASS_CHANGE_DUE;
      } else {
        BattleLogAdd(LOG, EV_LEVEL_UP, SIDE->unit.SLEVEL);
        BattleGainRandomStats(SIDE, LOG);
      }
    }
    SIDE->unit.EXP = EXP;
    if (UnitGetExpRoom(&SIDE->unit) == 0) {
      SIDE->unit.EXP = EXP_NONE;
    }
    return;
  }
  GROWTH.v[7] = lbl_803771B0;
  GROWTH.v[6] = lbl_803771B0;
  GROWTH.v[5] = lbl_803771B0;
  GROWTH.v[4] = lbl_803771B0;
  GROWTH.v[3] = lbl_803771B0;
  GROWTH.v[2] = lbl_803771B0;
  GROWTH.v[1] = lbl_803771B0;
  GROWTH.v[0] = lbl_803771B0;
  PERSON = SIDE->unit.PERSON;
  if (PERSON != NULL) {
    GROWTH.v[0] += PERSON->GROWTH[STAT_HP];
    GROWTH.v[1] += PERSON->GROWTH[STAT_STRENGTH];
    GROWTH.v[2] += PERSON->GROWTH[STAT_MAGIC];
    GROWTH.v[3] += PERSON->GROWTH[STAT_SKILL];
    GROWTH.v[4] += PERSON->GROWTH[STAT_SPEED];
    GROWTH.v[5] += PERSON->GROWTH[STAT_LUCK];
    GROWTH.v[6] += PERSON->GROWTH[STAT_DEFENSE];
    GROWTH.v[7] += PERSON->GROWTH[STAT_RESISTANCE];
  }
  DebugPrint("\216\251\225\252\203L\203\203\203\211\203N\203^\220\254\222\267\222[\220\224\012");
  print_growth(&GROWTH, NULL);
  if (FOE != NULL) {
    CLASS = FOE->unit.CLASS;
    if (CLASS != NULL) {
      add_growth(&GROWTH, &CLASS->GROWTH_TO_FOE);
    }
    DebugPrint("\201{\223G\220E\213\306\222[\220\224\012");
    print_growth(&GROWTH, &FOE->unit.CLASS->GROWTH_TO_FOE);
  }
  { ItemSlot *WEAPON = &SIDE->HELD; add_item_growth(&GROWTH, WEAPON); }
  DebugPrint("\201{\216g\227p\225\220\212\355\012");
  print_growth(&GROWTH, SIDE->HELD.ITEM != NULL ? &SIDE->HELD.ITEM->GROWTH : NULL);
  add_item_growth(&GROWTH, UnitGetAccessory(&SIDE->unit));
  DebugPrint("\201{\221\225\224\365\203A\203N\203Z\203T\203\212\012");
  print_growth(&GROWTH, UnitGetEquipAccI(&SIDE->unit) >= 0 ? &UnitGetAccessory(&SIDE->unit)->ITEM->GROWTH : NULL);
  {
    register u8 J = EXP;
    // dead compare on an unread cr field, dirties the block for a post-ra reschedule
#ifdef __MWERKS__
    asm { cmpwi cr7, J, 0 }
#endif
    GROWTH.v[0] = GROWTH.v[0] * EXP / lbl_8037719C;
    GROWTH.v[1] = GROWTH.v[1] * EXP / lbl_8037719C;
    GROWTH.v[2] = GROWTH.v[2] * EXP / lbl_8037719C;
    GROWTH.v[3] = GROWTH.v[3] * EXP / lbl_8037719C;
    GROWTH.v[4] = GROWTH.v[4] * EXP / lbl_8037719C;
    GROWTH.v[5] = GROWTH.v[5] * EXP / lbl_8037719C;
    GROWTH.v[6] = GROWTH.v[6] * EXP / lbl_8037719C;
    GROWTH.v[7] = GROWTH.v[7] * EXP / lbl_8037719C;
  }
  DebugPrint("\217\343\213L\222l\202\360\203p\201[\203Z\203\223\203g\225\317\212\267(%d%%)\012");
  print_growth(&GROWTH, NULL);
  DebugPrint("\211\301\216Z\221O\201A\203\206\203j\203b\203g\220\254\222\267\222[\220\224\012");
  print_counters(SIDE);
  UnitAddGrowth(SIDE, &GROWTH);
  DebugPrint("\211\301\216Z\214\343\201A\203\206\203j\203b\203g\220\254\222\267\222[\220\224\012");
  print_counters(SIDE);
  if (EXP != 0) {
    lbl_8033AEAC.flags |= BATTLE_EXP_GAINED;
  }
  EXP += UnitGetExp(&SIDE->unit);
  if (EXP >= 100) {
    EXP -= 100;
    SIDE->unit.SLEVEL++;
    lbl_8033AEAC.flags |= BATTLE_LEVEL_UP;
    if (SIDE->unit.SLEVEL > LEVEL_CAP) {
      SIDE->unit.FLAGS |= UNIT_CLASS_CHANGE_DUE;
      lbl_8033AEAC.flags |= BATTLE_CLASS_CHANGE_DUE;
    } else {
      BattleLogAdd(LOG, EV_LEVEL_UP, SIDE->unit.SLEVEL);
      BattleGainFixedStats(SIDE, LOG);
    }
  }
  SIDE->unit.EXP = EXP;
  if (UnitGetExpRoom(&SIDE->unit) == 0) {
    SIDE->unit.EXP = EXP_NONE;
  }
}
#pragma pop

PORT_SECTION(".sdata2") const f32 lbl_803771B0 = 0.0f;
#pragma pop

/* tu file BattleStaffExp */
#pragma push
#pragma force_active on
// the experience for using a staff: 10 and a twentieth of what the staff costs per use
void BattleStaffExp(Battle8033AEAC *BATTLE) {
  u8 EXP;
  Battle8033AEACSide *SIDE = &BATTLE->sides[0];

  if (UnitGetExpRoom(&SIDE->unit)) {
    BattleLogAdd(&BATTLE->log, EV_ATTACKER_WON, 0);
    BattleLogAdd(&BATTLE->log, EV_EXP_BEFORE, UnitGetExp(&SIDE->unit));
    EXP = UnitApplyExpSkills((sptr)SIDE, SIDE->HELD.ITEM->PRICE / 20 + 10);
    if (EXP > UnitGetExpRoom(&SIDE->unit)) {
      EXP = UnitGetExpRoom(&SIDE->unit);
    }
    BattleLogAdd(&BATTLE->log, EV_EXP_GAINED, EXP);
    SIDE->EXP_GAINED = EXP;
    BMAddReportExp(&lbl_8033A708, EXP);
    BattleGainExp(SIDE, EXP, NULL, &BATTLE->log);
  }
}
#pragma pop

/* tu file BattleFightExp */
#pragma push
// the asm pins leave no code, they make arg0 take its register after the attack values
#pragma use_lmw_stmw on
// experience for a fight: half of the difficulty's base and the level difference, rounded up, at least 1
static inline u8 fight_exp(Battle8033AEACSide *SIDE, Battle8033AEACSide *FOE) {
  s32 EXP = ((s8 (*)(void))DifficultyGetFightExp)();
  EXP += UnitGetFightLevel(&FOE->unit) - UnitGetFightLevel(&SIDE->unit);
  EXP = (EXP + 1) / 2;
  if (EXP < 1) {
    EXP = 1;
  }
  return EXP;
}

// experience on top for a FOE that fell: the difficulty's base, the level difference with promotions counted, and the extra
// for bosses and thieves
static inline u8 defeat_exp(Battle8033AEACSide *SIDE, Battle8033AEACSide *FOE) {
  s32 EXP;
  if (FOE->unit.HP) {
    return 0;
  }
  EXP = ((s8 (*)(void))DifficultyGetKillExp)();
  EXP += UnitGetKillLevel(&FOE->unit);
  EXP -= UnitGetKillLevel(&SIDE->unit);
  EXP += UnitGetBonusExp(&FOE->unit);
  if (EXP < 0) {
    EXP = 0;
  }
  return EXP;
}

static inline void report_exp(Battle8033AEACSide *SIDE, Battle8033AEACSide *FOE, s32 EXP) {
  BMAddReportExp(&lbl_8033A708, EXP);
  DebugPrint("\212l\223\276\214o\214\261\222l:%d (\220\355\223\254\214o\214\261\222l:%d/\217\237\227\230\214o\214\261\222l:%d)\012", EXP, fight_exp(SIDE, FOE), defeat_exp(SIDE, FOE));
}

// what a side earns: 1 when it did no damage, nothing from the final boss, else both formulas together with its skills
static inline u8 earned_exp(Battle8033AEAC *BATTLE, Battle8033AEACSide *SIDE, Battle8033AEACSide *FOE) {
  u8 EXP;
  u8 RAW;
  Battle8033AEACLog *LOG = &BATTLE->log;
  if (UnitTstSkill(FOE->unit.SKILLS, SID_FINAL)) {
    EXP = 0;
  } else {
    BattleLogAdd(LOG, EV_EXP_BEFORE, UnitGetExp(&SIDE->unit));
    if (SIDE->DID_DAMAGE == 0) {
      RAW = 1;
    } else {
      RAW = fight_exp(SIDE, FOE) + defeat_exp(SIDE, FOE);
    }
    EXP = UnitApplyExpSkills((sptr)SIDE, RAW);
    if (EXP > UnitGetExpRoom(&SIDE->unit)) {
      EXP = UnitGetExpRoom(&SIDE->unit);
    }
    BattleLogAdd(LOG, EV_EXP_GAINED, EXP);
    SIDE->EXP_GAINED = EXP;
    report_exp(SIDE, FOE, EXP);
  }
  return EXP;
}

static inline u8 earned_exp_2(Battle8033AEAC *BATTLE, Battle8033AEACSide *SIDE, Battle8033AEACSide *FOE) {
  Battle8033AEACLog *LOG = &BATTLE->log;
  u8 EXP;
  u8 RAW;
  if (UnitTstSkill(FOE->unit.SKILLS, SID_FINAL)) {
    EXP = 0;
  } else {
    BattleLogAdd(LOG, EV_EXP_BEFORE, UnitGetExp(&SIDE->unit));
    if (SIDE->DID_DAMAGE == 0) {
      RAW = 1;
    } else {
      RAW = fight_exp(SIDE, FOE) + defeat_exp(SIDE, FOE);
    }
    EXP = UnitApplyExpSkills((sptr)SIDE, RAW);
    if (EXP > UnitGetExpRoom(&SIDE->unit)) {
      EXP = UnitGetExpRoom(&SIDE->unit);
    }
    BattleLogAdd(LOG, EV_EXP_GAINED, EXP);
    SIDE->EXP_GAINED = EXP;
    report_exp(SIDE, FOE, EXP);
  }
  return EXP;
}

static inline u8 earned_exp_3(Battle8033AEAC *BATTLE, Battle8033AEACSide *SIDE, Battle8033AEACSide *FOE) {
  return earned_exp_2(BATTLE, SIDE, FOE);
}

#pragma force_active on
// experience after a fight for both sides, unless they are of the same faction
void BattleFightExp(Battle8033AEAC *BATTLE) {
  u8 EXP;
  register u32 P0, P1;
#ifdef __MWERKS__
  asm { mr r11, P0
 mr P0, r11 }
  asm { mr r12, P1
 mr P1, r12 }
#endif
  if (BATTLE->sides[0].unit.GROUP != BATTLE->sides[1].unit.GROUP) {
    if (UnitGetExpRoom(&BATTLE->sides[0].unit)) {
      EXP = earned_exp(BATTLE, &BATTLE->sides[0], &BATTLE->sides[1]);
      if (!EXP) {
        return;
      }
      BattleLogAdd(&BATTLE->log, EV_ATTACKER_WON, 0);
      BattleGainExp(&BATTLE->sides[0], EXP, &BATTLE->sides[1], &BATTLE->log);
    }
    if (UnitGetExpRoom(&BATTLE->sides[1].unit)) {
      EXP = earned_exp_3(BATTLE, &BATTLE->sides[1], &BATTLE->sides[0]);
      if (EXP) {
        BattleLogAdd(&BATTLE->log, EV_DEFENDER_WON, 0);
        BattleGainExp(&BATTLE->sides[1], EXP, &BATTLE->sides[0], &BATTLE->log);
      }
    }
  }
}
#pragma pop
