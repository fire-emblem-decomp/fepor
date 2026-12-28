// the asm lha and add keep the two partial sums as named values, mwcc would reorder a + (b + call)
#include "m2c/m2c_prelude.h"
#include "game/battle/empty_weapon_slot.h"
#include "game/battle/battle_record.h"
#include "game/item/item_ids.h"
#include "game/unit/rhythm_bonus_word.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_get_def.h"
#include "game/proto/unit_get_luck.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_quick.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/battle_functions.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
s8 DifficultyGetCritBonus(void);

// the bytes of what the biorhythm gives
enum {
  RHYTHM_HIT = 2,
  RHYTHM_AVOID,
  RHYTHM_CRITICAL
};

static inline ItemSlot *weapon_of(Battle8033AEACSide *SIDE) {
  ItemSlot *WEAPON;
  if (SIDE->USES_LEFT <= 0) {
    WEAPON = &lbl_803754B8;
  } else {
    WEAPON = &SIDE->WEAPON;
  }
  return WEAPON;
}

static inline u8 rank_kind(Battle8033AEACSide *SIDE) {
  ItemRec *ITEM = weapon_of(SIDE)->ITEM;
  s32 KIND;
  if (ITEM != NULL) {
    KIND = ITEM->KIND;
  } else {
    KIND = ITEM_KIND_NONE;
  }
  return KIND;
}

// a side's own battle values:
// attack is the weapon's power and the triangle bonus, doubled when effective, and strength or magic. shooters add neither
// defense is defense or resistance, by the kind of the opponent's weapon, and the terrain
// attack speed is speed less what the weapon weighs over the strength
// hit is the weapon's hit, twice skill, luck and the triangle
// avoid is twice the attack speed, luck and the terrain, and 0 for a sleeper
// critical is half of skill, the weapon's critical and a bond, critical avoid is luck
// biorhythm changes hit, avoid and critical, and vigilance, insight, daunt and charm add theirs at the end
void BattleSideSetValues(register Battle8033AEACSide *SIDE, Battle8033AEACSide *OPPONENT) {
  register s32 ACCURACY;
  register s32 TRIANGLE_HIT;
  register s32 HIT;
  register s32 LUCK;
  register s32 SPEED;
  register s32 TILE;
  register s32 TWICE_SPEED;
  register s32 AVOID;
  register s32 AVOID_LUCK;

  s32 TRIANGLE_POWER;
  u8 AGAINST_MAGIC = 0;
  ItemSlot *WEAPON;
  s32 HIT_CHANGE;
  s32 AVOID_CHANGE;
  s32 CRITICAL_CHANGE;
  union {
    BonusWord80037A6C WORDS;
    s8 BYTES[8];
  } RHYTHM;
#ifdef __MWERKS__
  u64 BONUSES;
#endif

  if (OPPONENT != NULL && OPPONENT->unit.PERSON != NULL && UnitIsWeakTo(&OPPONENT->unit, &SIDE->EFFECTIVE_AGAINST)) {
    SIDE->EFFECTIVE = 1;
  }
  if (OPPONENT != NULL && OPPONENT->unit.PERSON != NULL) {
    if (ItemKindIsMagic(rank_kind(OPPONENT))) {
      AGAINST_MAGIC = 1;
    }
  }
  if (weapon_of(SIDE)->ITEM != NULL) {
    TRIANGLE_POWER = SIDE->TRIANGLE_POWER;
    {
      s32 POWER = (u8)ItemSlotGetMight(weapon_of(SIDE));
      SIDE->attack = POWER + TRIANGLE_POWER;
    }
    if (SIDE->EFFECTIVE) {
      SIDE->attack = SIDE->attack * 2;
    }
    if (!(*ItemGetFlags(weapon_of(SIDE)) & ITEM_SHOOTER)) {
      if (ItemKindIsMagic(rank_kind(SIDE))) {
        SIDE->attack += UnitGetMpow(&SIDE->unit);
      } else {
        SIDE->attack += UnitGetStr(&SIDE->unit);
      }
    }
  } else {
    SIDE->attack = 0;
  }
  if (!AGAINST_MAGIC) {
    SIDE->defense = SIDE->TILE_DEFENSE + UnitGetDef(&SIDE->unit);
  } else {
    SIDE->defense = SIDE->TILE_RESISTANCE + UnitGetMdef(&SIDE->unit);
  }
  {
    s32 BURDEN = ItemSlotGetWeight(&SIDE->HELD) - UnitGetStr(&SIDE->unit);
    if (BURDEN < 0) {
      BURDEN = 0;
    }
    SIDE->speed = UnitGetQuick(&SIDE->unit) - BURDEN;
  }
  if (SIDE->speed < 0) {
    SIDE->speed = 0;
  }
#ifdef __MWERKS__
  BONUSES = UnitRhythmBonuses(&SIDE->unit, UnitGetRhythm(&SIDE->unit, -1));
  RHYTHM.WORDS.B = (u32)BONUSES >> 24;
  RHYTHM.WORDS.W = BONUSES >> 32;
#else
  RhythmBonuses(RHYTHM.BYTES, SIDE->unit.SKILLS, UnitGetRhythm(&SIDE->unit, -1));
#endif
  if (SIDE->USES_LEFT <= 0) {
    WEAPON = &lbl_803754B8;
  } else {
    WEAPON = &SIDE->WEAPON;
  }
  SIDE->ACCURACY = ItemSlotGetHit(WEAPON) + UnitGetTech(&SIDE->unit) * 2;
  LUCK = UnitGetLuck(&SIDE->unit);
  TRIANGLE_HIT = SIDE->TRIANGLE_HIT;
  ACCURACY = SIDE->ACCURACY;
#ifdef __MWERKS__
  asm { add HIT, TRIANGLE_HIT, ACCURACY }
#else
  HIT = TRIANGLE_HIT + ACCURACY;
#endif
  SIDE->ACCURACY = LUCK + HIT;
  SIDE->ACCURACY += RHYTHM.BYTES[RHYTHM_HIT];
  AVOID_LUCK = UnitGetLuck(&SIDE->unit);
  SPEED = SIDE->speed;
  TWICE_SPEED = SPEED * 2;
  TILE = SIDE->TILE_AVOID;
  TILE = (s8)TILE;
#ifdef __MWERKS__
  asm { add AVOID, TWICE_SPEED, TILE }
#else
  AVOID = TWICE_SPEED + TILE;
#endif
  SIDE->AVOID = AVOID_LUCK + AVOID;
  SIDE->AVOID += RHYTHM.BYTES[RHYTHM_AVOID];
  if (SIDE->unit.ST.SLEEP) {
    SIDE->AVOID = 0;
  }
  SIDE->CRITICAL = UnitGetTech(&SIDE->unit) / 2 + ItemSlotGetCritical(weapon_of(SIDE));
  SIDE->CRITICAL += RHYTHM.BYTES[RHYTHM_CRITICAL];
  SIDE->CRITICAL += BondGetCritical(SIDE->original);
  if (UnitTstSkill(SIDE->unit.SKILLS, SID_CRITRISE)) {
    SIDE->CRITICAL += DifficultyGetCritBonus();
  }
  if (*ItemGetFlags(weapon_of(SIDE)) & ITEM_CRIT0) {
    SIDE->CRITICAL = 0;
  }
  SIDE->CRITICAL_AVOID = UnitGetLuck(&SIDE->unit);
  if (!UnitTstSkill(SIDE->unit.SKILLS, SID_FAIRNESS)) {
    if (UnitTstSkill(SIDE->unit.SKILLS, SID_BIGEAR)) {
      SIDE->AVOID += 20;
    }
    if (UnitTstSkill(SIDE->unit.SKILLS, SID_TELEGNOSIS)) {
      SIDE->ACCURACY += 20;
    }
    UnitGetNearbyBonus(&SIDE->unit, &HIT_CHANGE, &AVOID_CHANGE, &CRITICAL_CHANGE);
    SIDE->ACCURACY += HIT_CHANGE;
    SIDE->AVOID += AVOID_CHANGE;
    SIDE->CRITICAL += CRITICAL_CHANGE;
    if (SIDE->ACCURACY < 0) {
      SIDE->ACCURACY = 0;
    }
    if (SIDE->AVOID < 0) {
      SIDE->AVOID = 0;
    }
    if (SIDE->CRITICAL < 0) {
      SIDE->CRITICAL = 0;
    }
  }
}
