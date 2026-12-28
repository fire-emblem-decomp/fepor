#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/system_functions.h"
#include "game/proto/item_functions.h"
#include "game/battle/battle_record.h"
#include "game/battle/battle_sequence.h"
#include "game/proto/battle_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/unit_get_luck.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/proto/battle_functions.h"
#pragma use_lmw_stmw on
#include "game/item/item_record.h"

static inline s32 at_half_hp(Battle8033AEACSide *SIDE) {
  s8 HP = SIDE->unit.HP;
  return HP <= UnitGetMaxHP(&SIDE->unit) / 2;
}

static inline s32 lethality_rate(Battle8033AEACSide *STRIKER, Battle8033AEACSide *TARGET) {
  if (STRIKER->STRIKE_RESULT != EV_CRITICAL) return 0;
  if (UnitIsBoss((sptr)TARGET)) return 0;
  return 50;
}

static inline u8 roll(s32 PERCENT) {
  if (lbl_8033AEAC.flags & BATTLE_SCRIPTED) return 0;
  return RollPercent(PERCENT);
}

// the skills and weapon effects of one strike, with DAMAGE and STRIKE_RESULT already set. each is rolled for or forced by
// the strike's bits, and what takes place goes into the log
void BattleStrikeSkills(Battle8033AEAC *BATTLE, Battle8033AEACSide *STRIKER, Battle8033AEACSide *TARGET, s32 STRIKE) {
  s32 USES_LOST;
  s32 i;

  if (STRIKE == 0) {
    if (UnitTstSkill(STRIKER->unit.SKILLS, SID_BLAVE) && at_half_hp(STRIKER)) {
      BattleLogAdd(&BATTLE->log, EV_BLAVE, 0);
    }
    if (UnitTstSkill(STRIKER->unit.SKILLS, SID_ANGER) && at_half_hp(STRIKER)) {
      BattleLogAdd(&BATTLE->log, EV_ANGER, 0);
    }
    if (lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_CONTINUATION) {
      BattleLogAdd(&BATTLE->log, EV_CONTINUATION, 0);
    }
  }
  if (lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_STARTRICK) {
    STRIKER->DAMAGE = (STRIKER->DAMAGE + 1) / 2;
    BattleLogAdd(&BATTLE->log, EV_STARTRICK, 0);
  }
  if (lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_SUNMOON) {
    BattleLogAdd(&BATTLE->log, EV_SUNMOON, 0);
  }
  if (STRIKER->STRIKE_RESULT == EV_MISS) {
    return;
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_ASSASSINATE) ||
      // lethality: half of the critical hits kill at once, bosses are safe
      (UnitTstSkill(STRIKER->unit.SKILLS, SID_ASSASSINATE) && roll(lethality_rate(STRIKER, TARGET)))) {
    BattleLogAdd(&BATTLE->log, EV_ASSASSINATE, 0);
    STRIKER->DAMAGE = 0x7F;
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_MOONTRICK) ||
      (UnitTstSkill(STRIKER->unit.SKILLS, SID_MOONTRICK) && !(BATTLE->flags & BATTLE_MAP_OBJECT) && roll(UnitGetTech(&STRIKER->unit)))) {
    STRIKER->DAMAGE = STRIKER->attack - TARGET->defense / 2;
    if (STRIKER->DAMAGE < 0) {
      STRIKER->DAMAGE = 0;
    }
    BattleLogAdd(&BATTLE->log, EV_MOONTRICK, 0);
  }
  if (UnitTstSkill(STRIKER->unit.SKILLS, SID_BRIGHTNESS) && roll(UnitGetTech(&STRIKER->unit))) {
    ItemRec *WEAPON = (BattleSideGetWeapon(STRIKER))->ITEM;
    if (ItemKindIsMagic(WEAPON != NULL ? WEAPON->KIND : 12)) {
      STRIKER->DAMAGE = STRIKER->attack - TARGET->defense / 2;
      if (STRIKER->DAMAGE < 0) {
        STRIKER->DAMAGE = 0;
      }
      BattleLogAdd(&BATTLE->log, EV_BRIGHTNESS, 0);
    }
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_RUMBLE) ||
      (UnitTstSkill(STRIKER->unit.SKILLS, SID_RUMBLE) && UnitGetBuild(&STRIKER->unit) > UnitGetBuild(&TARGET->unit) && UnitGetStr(&STRIKER->unit) >= 4 &&
       !UnitTstSkill(TARGET->unit.SKILLS, SID_WEAK_A) && roll(UnitGetTech(&STRIKER->unit)))) {
    s16 BONUS = UnitGetStr(&STRIKER->unit) / 4;
    STRIKER->DAMAGE += BONUS;
    BattleLogAdd(&BATTLE->log, EV_RUMBLE, BONUS);
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_WEAPONDESTROY) ||
      (UnitTstSkill(STRIKER->unit.SKILLS, SID_WEAPONDESTROY) && roll(UnitGetTech(&STRIKER->unit)))) {
    BattleLogAdd(&BATTLE->log, EV_WEAPONDESTROY, 0);
    USES_LOST = (UnitGetFightLevel((Unit802BB9C4 *)STRIKER) - 1) / 5 + 1;
    for (i = 0; i < USES_LOST; i++) {
      BattleSideWearWeapon((Battle8033AEACSide *)TARGET);
    }
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_IMPACT) ||
      (UnitTstSkill(STRIKER->unit.SKILLS, SID_IMPACT) && roll(UnitGetTech(&STRIKER->unit) / 2) && !(BATTLE->flags & BATTLE_MAP_OBJECT) && !UnitIsBoss((sptr)TARGET))) {
    BattleLogAdd(&BATTLE->log, EV_IMPACT, 0);
    TARGET->unit.ST.SHOCK = 2;
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_COUNTER) ||
      (UnitTstSkill(TARGET->unit.SKILLS, SID_COUNTER) && !UnitTstSkill(STRIKER->unit.SKILLS, SID_WEAK_A) && roll(UnitGetTech(&TARGET->unit) / 2))) {
    STRIKER->REFLECT = 1;
  }
  if ((*ItemGetFlags(BattleSideGetWeapon(STRIKER)) & ITEM_POISON) && !UnitIsBoss((sptr)TARGET)) {
    BattleLogAdd(&BATTLE->log, EV_POISON, 0);
    TARGET->unit.ST.POISON = 5;
  }
  {
    ItemSlot *ACCESSORY = UnitGetAccessory(&TARGET->unit);
    if (ACCESSORY != NULL && ACCESSORY->ITEM != NULL && (*ItemGetFlags(ACCESSORY) & ITEM_LYCDAMHALF) && UnitTstSkill(STRIKER->unit.SKILLS, SID_ANIMALIZE)) {
      STRIKER->DAMAGE = STRIKER->DAMAGE / 2;
    }
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_PRAY) ||
      (UnitTstSkill(TARGET->unit.SKILLS, SID_PRAY) && TARGET->unit.HP - STRIKER->DAMAGE <= 0 && roll(UnitGetLuck(&TARGET->unit)))) {
    BattleLogAdd(&BATTLE->log, EV_PRAY, 0);
    STRIKER->DAMAGE = TARGET->unit.HP / 2;
  }
  if (UnitTstSkill(TARGET->unit.SKILLS, SID_GODDESSBLESS)) {
    STRIKER->DAMAGE = 0;
    STRIKER->STRIKE_RESULT = EV_HIT;
  }
  if (lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_NOT_FATAL) {
    if (TARGET->unit.HP <= STRIKER->DAMAGE) {
      if (TARGET->unit.HP == 1) {
        STRIKER->STRIKE_RESULT = EV_MISS;
        STRIKER->DAMAGE = 0;
      } else {
        STRIKER->DAMAGE = TARGET->unit.HP - 1;
      }
    }
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_DEFENCE) ||
      (UnitTstSkill(STRIKER->unit.SKILLS, SID_DEFENCE) && roll(UnitGetTech(&STRIKER->unit)))) {
    BattleLogAdd(&BATTLE->log, EV_DEFENCE, 0);
    STRIKER->NO_COUNTER = 1;
  }
  if (UnitTstSkill(STRIKER->unit.SKILLS, SID_SNIPE) && roll(UnitGetTech(&STRIKER->unit) / 2) && !UnitIsBoss((sptr)TARGET)) {
    BattleLogAdd(&BATTLE->log, EV_SNIPE, 0);
    TARGET->unit.ST.SLEEP = 5;
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_WINGSHIELD) ||
      (UnitTstSkill(TARGET->unit.SKILLS, SID_WINGSHIELD) && roll(UnitGetTech(&TARGET->unit)))) {
    BattleLogAdd(&BATTLE->log, EV_WINGSHIELD, 0);
    STRIKER->DAMAGE = 0;
  }
  if (*ItemGetFlags(BattleSideGetWeapon(STRIKER)) & ITEM_RESIRE) {
    BattleLogAdd(&BATTLE->log, EV_RESIRE, 0);
    STRIKER->DRAIN = STRIKER->DAMAGE;
  }
  if ((lbl_802FA298.flags[lbl_802FA298.pos] & STRIKE_SUNTRICK) ||
      (UnitTstSkill(STRIKER->unit.SKILLS, SID_SUNTRICK) && !(BATTLE->flags & BATTLE_MAP_OBJECT) && roll(UnitGetTech(&STRIKER->unit)))) {
    BattleLogAdd(&BATTLE->log, EV_SUNTRICK, 0);
    STRIKER->DRAIN = STRIKER->DAMAGE;
  }
  STRIKER->DAMAGE_TOTAL += STRIKER->DAMAGE;
}
