#include "m2c/m2c_prelude.h"
#include "game/battle/battle_sequence.h"
#include "game/battle/battle_record.h"
#include "game/item/item_record.h"
#include "game/proto/system_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item.h"
#include "game/proto/battle_log_events.h"
#include "game/proto/unit_stats.h"
#pragma force_active off
#pragma use_lmw_stmw on

PORT_C_ENTRY void BattleLogBeginBlock(Battle8033AEACLog *LOG, s32 CODE);

static inline u8 roll(s32 PERCENT) {
  if (lbl_8033AEAC.flagsS & BATTLE_SCRIPTED) return 0;
  return RollPercent(PERCENT);
}

static inline u8 is_over(Battle8033AEAC *BATTLE) {
  if (BATTLE->sides[0].unit.HP == 0) return 1;
  if (BATTLE->sides[1].unit.HP == 0) return 1;
  return 0;
}

static inline s32 is_at_half_hp(Battle8033AEACSide *SIDE) {
  s8 HP = SIDE->unit.HP;
  return HP <= UnitGetMaxHP(&SIDE->unit) / 2;
}

#define PLAIN_DAMAGE (-0x8000)

// takes a strike's damage off the target and gives the striker back what it drains. PLAIN_DAMAGE stands for attack less defense,
// nobody asks for it
static inline void apply_strike(Battle8033AEAC *BATTLE, Battle8033AEACSide *STRIKER, Battle8033AEACSide *TARGET, s16 DAMAGE, u8 RESULT, s32 DRAIN) {
  s8 OLD_HP;
  s32 TARGET_HP;
  s32 REMAINING_HP;
  s16 DEALT;
  s32 CURRENT_HP;
  s16 HEALED;

  if (DAMAGE == PLAIN_DAMAGE) {
    DAMAGE = STRIKER->attack - TARGET->defense;
    if (DAMAGE < 0) DAMAGE = 0;
  }
  if (DAMAGE != 0) STRIKER->DID_DAMAGE = 1;
  OLD_HP = TARGET->unit.HP;
  REMAINING_HP = OLD_HP - DAMAGE;
  if (REMAINING_HP < 0) REMAINING_HP = 0;
  DEALT = OLD_HP - REMAINING_HP;
  UnitSetHP(&TARGET->unit, REMAINING_HP);
  TARGET_HP = DRAIN + STRIKER->unit.HP;
  if (TARGET_HP > UnitGetMaxHP(&STRIKER->unit)) TARGET_HP = UnitGetMaxHP(&STRIKER->unit);
  CURRENT_HP = STRIKER->unit.HP;
  HEALED = TARGET_HP - CURRENT_HP;
  if (HEALED > DEALT) HEALED = DEALT;
  TARGET_HP = HEALED + CURRENT_HP;
  if (HEALED != 0) BattleLogAdd(&BATTLE->log, EV_STRIKER_HP_CHANGE, HEALED);
  UnitSetHP(&STRIKER->unit, TARGET_HP);
  BattleLogAdd(&BATTLE->log, EV_OTHER_HP_CHANGE, -DEALT);
  BattleLogAdd(&BATTLE->log, RESULT, 0);
}

// one side's turn in a fight. a brave weapon strikes twice, then astra, aether or adept may add strikes when the weapon has
// the uses for them. damage is attack less defense, three times that on a critical hit
void BattleTakeTurn(Battle8033AEAC *BATTLE, Battle8033AEACSide *STRIKER, Battle8033AEACSide *TARGET) {
  s32 STRIKE1;
  s32 STRIKE2;
  s32 j;
  s32 EXTRA;
  s32 k;
  s32 i;
  s32 USES;
  s32 HITS;

  STRIKER->NO_COUNTER = 0;
  if (BattleSideGetWeapon(STRIKER)->ITEM && !STRIKER->unit.ST.SLEEP && !STRIKER->unit.ST.PARALYSE && !UnitTstSkill(STRIKER->unit.SKILLS, SID_AHIMSA)) {
    HITS = 1;
    if (*ItemGetFlags(BattleSideGetWeapon(STRIKER)) & ITEM_TWICE) {
      HITS = 2;
    }
    EXTRA = 0;
    USES = 0;
    if (BattleSideGetWeapon(STRIKER)->ITEM) {
      USES = BattleSideGetWeapon(STRIKER)->USES;
    }
    for (i = 0; i < HITS; i++) {
      STRIKE1 = i + EXTRA;
      if ((lbl_802FA298.flags[lbl_802FA298.pos + STRIKE1] & STRIKE_STARTRICK) ||
          (UnitTstSkill(STRIKER->unit.SKILLS, SID_STARTRICK) && roll(UnitGetTech(&STRIKER->unit) / 2) && USES >= STRIKE1 + 5)) {
        BattleSequenceMarkAstra(&lbl_802FA298, STRIKE1);
        EXTRA += 4;
      }
    }
    if (EXTRA > 0) {
      HITS += EXTRA;
    } else {
      for (j = 0; j < HITS; j++) {
        STRIKE2 = j + EXTRA;
        if ((lbl_802FA298.flags[lbl_802FA298.pos + STRIKE2] & STRIKE_SUNMOON) ||
            (UnitTstSkill(STRIKER->unit.SKILLS, SID_SUNMOON) && roll(UnitGetTech(&STRIKER->unit)) && USES >= STRIKE2 + 2)) {
          BattleSequenceMarkAether(&lbl_802FA298, STRIKE2);
          EXTRA += 1;
        }
      }
      if (EXTRA > 0) {
        HITS += EXTRA;
      } else if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_CONTINUATION) ||
          (UnitTstSkill(STRIKER->unit.SKILLS, SID_CONTINUATION) && roll(UnitGetTech(&STRIKER->unit)) && USES >= HITS * 2)) {
        BattleSequenceMarkAdept(&lbl_802FA298, HITS);
        HITS *= 2;
      }
    }
    BattleSideGainRankExp(STRIKER, BattleSideGetWeapon(STRIKER));
    STRIKER->REFLECT = 0;
    STRIKER->DAMAGE_TOTAL = 0;
    for (k = 0; k < HITS; k++) {
      BattleUpdateValues(BATTLE, STRIKER, TARGET, 0);
      if (UnitTstSkill(STRIKER->unit.SKILLS, SID_ANGER)) {
        if (is_at_half_hp(STRIKER)) {
          STRIKER->CRITICAL_RATE += 50;
          if (STRIKER->CRITICAL_RATE > 100) STRIKER->CRITICAL_RATE = 100;
        }
      }
      STRIKER->DAMAGE = STRIKER->attack - TARGET->defense;
      if (STRIKER->DAMAGE < 0) STRIKER->DAMAGE = 0;
      STRIKER->DRAIN = 0;
      STRIKER->STRIKE_RESULT = BattleSideRollStrike((u8 *)STRIKER);
      switch (STRIKER->STRIKE_RESULT) {
      case EV_MISS:
        STRIKER->DAMAGE = 0;
        break;
      case EV_CRITICAL:
        STRIKER->DAMAGE *= 3;
        break;
      }
      BattleLogBeginBlock(&BATTLE->log, EV_BLOCK_SKILLS);
      BattleStrikeSkills(BATTLE, STRIKER, TARGET, k);
      BattleLogEndBlock((u8 *)&BATTLE->log);
      BattleLogBeginBlock(&BATTLE->log, EV_BLOCK_HIT);
      apply_strike(BATTLE, STRIKER, TARGET, STRIKER->DAMAGE, STRIKER->STRIKE_RESULT, STRIKER->DRAIN);
      BattleSideWearWeapon(STRIKER);
      BattleLogEndBlock((u8 *)&BATTLE->log);
      BattleSequenceNext(&lbl_802FA298);
      if (is_over(BATTLE)) return;
      if (!BattleSideGetWeapon(STRIKER)->ITEM) break;
    }
    // counter throws half of the damage back
    if (STRIKER->REFLECT && STRIKER->DAMAGE_TOTAL >= 2 && BattleSideGetWeapon(TARGET)->ITEM) {
      STRIKER->DAMAGE_TOTAL /= 2;
      if (STRIKER->DAMAGE_TOTAL > 127) STRIKER->DAMAGE_TOTAL = 127;
      BattleLogAdd(&BATTLE->log, EV_COUNTER_TURN, 0);
      BattleUpdateValues(BATTLE, STRIKER, TARGET, 0);
      BattleLogBeginBlock(&BATTLE->log, EV_BLOCK_SKILLS);
      BattleLogAdd(&BATTLE->log, EV_COUNTER, 0);
      BattleLogEndBlock((u8 *)&BATTLE->log);
      BATTLE->STRIKER ^= 1;
      BattleLogBeginBlock(&BATTLE->log, EV_BLOCK_HIT);
      apply_strike(BATTLE, TARGET, STRIKER, STRIKER->DAMAGE_TOTAL, EV_HIT, 0);
      BattleLogEndBlock((u8 *)&BATTLE->log);
    }
  } else {
    BattleLogAdd(&BATTLE->log, EV_NO_ACTION, 0);
  }
}
