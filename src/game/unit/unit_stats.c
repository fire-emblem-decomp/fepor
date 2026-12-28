#include "m2c/m2c_prelude.h"
#include "game/port_float.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_def.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_quick.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/unit_stats.h"
#include "game/proto/item_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/system_functions.h"
#include "game/proto/army.h"
#include "game/proto/id_get_kind.h"
#include "game/proto/rhythm_at.h"
#include "game/unit/unit_record.h"
#include "game/map/game_state.h"
#include "game/item/convoy_items.h"
#include "game/proto/item.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static const u32 lbl_803771B8__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_803771B8__raw)
static const u32 lbl_803771BC__raw = 0x3F99999A;
#define K_1_2 (*(const f32 *)&lbl_803771BC__raw)
static const u32 lbl_803771C0__raw = 0x3CCCCCCD;
#define K_0_025 (*(const f32 *)&lbl_803771C0__raw)
static const u32 lbl_803771C4__raw = 0x38D1B717;
#define K_0_0001 (*(const f32 *)&lbl_803771C4__raw)
static void tu_pool_lbl_80273150(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "\226\242\220\335\222\350";
  P[8] = "\203\206\203j\203b\203g%d\012";
  P[9] = "  \226\274\221O:%s(%s)\012";
  P[10] = "  \220E\213\306:%s(%s)\012";
  P[11] = "  \202\256\202\361:%d\012";
  P[12] = "  \215\300\225W:%d,%d\012";
  P[13] = "  \221O\214\343:%d,%d\012";
  P[14] = "PID_IKE";
  P[15] = "FID_L_IKE2";
  P[16] = "FID_L_VOKE2";
  P[17] = "PID_VOKE";
  P[18] = "FID_IKE2";
  P[19] = "FID_VOKE2";
}

/* tu file UnitGetAffiliationName */
#pragma push
#pragma force_active on
// the name of the unit's affiliation (a mercenary band, an army), "not set" for 0
u8 *UnitGetAffiliationName(Unit802BB9C4 *UNIT) {
  u8 AFFILIATION = UNIT->AFFILIATION;
  if (AFFILIATION == 0) {
    return ((u8 *)"\226\242\220\335\222\350");
  }
  return GroupGetName(AFFILIATION);
}
#pragma pop

/* tu file UnitBeforeOrderNop */
#pragma push
#pragma force_active on
// nothing, left over from a check before an order is followed
void UnitBeforeOrderNop(void *UNIT) {

}
#pragma pop

/* tu file UnitGetBonusExpCost */
#pragma push
#pragma force_active on
// what a number of experience points costs in bonus experience: the points through 1.2 less 0.025 per level, so high levels
// cost more. a promoted unit counts as 20 levels higher
f32 UnitGetBonusExpCost(Unit802BB9C4 *UNIT, u8 EXP) {
  u8 LEVEL;
  f32 COST;

  if (EXP == 0) {
    return K_0;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER)) {
    LEVEL = UNIT->LEVEL + LEVEL_CAP;
  } else {
    LEVEL = UNIT->LEVEL;
  }
  COST = EXP / PORT_FNMSUBS(K_0_025, LEVEL, K_1_2);
  return COST + K_0_0001;
}
#pragma pop

/* tu file UnitRhythmBonuses */
#pragma push
#include "game/unit/rhythm_bonus_word.h"
#pragma force_active on
// the biorhythm's five battle bonuses packed into the top bytes of a u64
u64 UnitRhythmBonuses(Unit802BB9C4 *UNIT, f32 RHYTHM) {
  BonusWord80037A6C BONUS;
  u64 PACKED;
  RhythmBonuses((s8 *)&BONUS, UNIT->SKILLS, RHYTHM);
  PACKED = BONUS.W;
  PACKED <<= 32;
  PACKED |= (u32)(BONUS.B << 24);
  return PACKED;
}
#pragma pop

/* tu file UnitGetRhythm */
#pragma push
#pragma force_active on
// the unit's biorhythm on a turn, -1 to 1. a negative turn stands for the current one
f32 UnitGetRhythm(Unit802BB9C4 *UNIT, s32 TURN) {
  Unit802BB9C4Person *PERSON;

  if (TURN < 0) {
    TURN = RhythmDay(&lbl_8033A708.F3C0);
  }
  PERSON = UNIT->PERSON;
  return RhythmAt(TURN, PERSON->RHYTHM_PHASE, UNIT->F228.URHYTHM, PERSON->RHYTHM_PERIOD);
}
#pragma pop

/* tu file UnitIsOrHas */
#pragma push
static inline Unit802BB9C4 *unit_by_id(u8 id) {
  if (id) return &lbl_802BB9C4[id - 1];
  return NULL;
}

static inline s32 is_person(void *RECORD, void *NAME) { Unit802BB9C4Person *PERSON = ((Unit802BB9C4 *)RECORD)->PERSON; return PERSON == PersonGetByPID(NAME); }
static inline s32 is_class(void *RECORD, void *NAME) { void *CLASS = ((Unit802BB9C4 *)RECORD)->CLASS; return CLASS == JobGetByJID(NAME); }
#pragma force_active on
// tests a condition name against the unit: a person id, a class id, or an item that the convoy or anyone in the army has
s32 UnitIsOrHas(Unit802BB9C4 *UNIT, void *NAME) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *OWNER;

  switch (IdGetKind(NAME)) {
  case 1:
    return is_person(UNIT, NAME);
  case 2:
    return is_class(UNIT, NAME);
  case 3:
    if (ConvoyFindByIID(CONVOY_ITEMS, (const char *)NAME) >= 0) {
      return 1;
    }
    FactionMaskForQuery(4, FACTIONS);
    for (i = 1; i <= 0x9f; i++) {
      OWNER = unit_by_id(i);
      if (OWNER->PERSON != NULL && FACTIONS[OWNER->GROUP->FACTION] != 0) {
        if (UnitFindItemSlot(OWNER, ItemGetByIID(NAME)) >= 0) {
          return 1;
        }
      }
    }
    return 0;
  }
  return 0;
}
#pragma pop

/* tu file UnitMaxGains */
#pragma push
static inline void set_largest_gain(Unit802BB9C4 *UNIT, s32 STAT) {
  UNIT->GAINS[STAT] = (s8)((UNIT->CLASS->UCAPS[STAT] - UNIT->CLASS->BASES[STAT]) - UNIT->PERSON->BASES[STAT]);
}

#pragma force_active on
// gives the unit every gain its class allows
void UnitMaxGains(Unit802BB9C4 *UNIT) {
  set_largest_gain(UNIT, STAT_HP);
  set_largest_gain(UNIT, STAT_STRENGTH);
  set_largest_gain(UNIT, STAT_MAGIC);
  set_largest_gain(UNIT, STAT_SKILL);
  set_largest_gain(UNIT, STAT_SPEED);
  UNIT->GAINS[STAT_LUCK] = (s8)(LUCK_CAP - UNIT->PERSON->BASES[STAT_LUCK]);
  set_largest_gain(UNIT, STAT_DEFENSE);
  set_largest_gain(UNIT, STAT_RESISTANCE);
  UNIT->MOVE_GAIN = (s8)(MOVE_CAP - UNIT->CLASS->MOVE);
}
#pragma pop

/* tu file UnitGetItem */
#pragma push
#pragma force_active on
ItemSlot *UnitGetItem(Unit802BB9C4 *UNIT, s32 SLOT) {
  return &UNIT->ITEMS[SLOT];
}
#pragma pop

/* tu file UnitGetItemChecked */
#pragma push
#pragma force_active on
// one of the unit's eight slots (weapons and staves 0 to 3, items 4 to 7), NULL for any other number
ItemSlot *UnitGetItemChecked(Unit802BB9C4 *UNIT, s32 SLOT) {
  if (SLOT >= 0 && SLOT < 4) {
    return &UNIT->ITEMS[SLOT];
  }
  if (SLOT >= 4 && SLOT < 8) {
    return &UNIT->ITEMS[4] + (SLOT - 4);
  }
  return NULL;
}
#pragma pop

/* tu file UnitGetAccessory */
#pragma push
static inline s8 accessory_index(Unit802BB9C4 *UNIT) {
  s32 i;
  ItemSlot *SLOTS = &UNIT->ITEMS[4];
  for (i = 0; i < 4; i++) {
    if (SLOTS[i].EQUIPPED && SLOTS[i].ITEM != NULL) return i;
  }
  return -1;
}

#pragma force_active on
// the slot of the equipped accessory, NULL without one
ItemSlot *UnitGetAccessory(Unit802BB9C4 *UNIT) {
  s8 INDEX = accessory_index(UNIT);
  if (INDEX < 0) {
    return NULL;
  }
  return &UNIT->ITEMS[4] + INDEX;
}
#pragma pop

/* tu file UnitGetEquipAccI */
#pragma push
#pragma force_active on
// the row of the equipped accessory among the last four slots, -1 without one
s8 UnitGetEquipAccI(Unit802BB9C4 *UNIT) {
  s32 i;
  const ItemSlot *SLOTS = &UNIT->ITEMS[4];
  for (i = 0; i < 4; i++) {
    if (SLOTS[i].EQUIPPED && SLOTS[i].ITEM != NULL) {
      return i;
    }
  }
  return -1;
}
#pragma pop

/* tu file UnitGetWeapon */
#pragma push
static inline s8 weapon_index(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    if (UNIT->ITEMS[i].EQUIPPED && UNIT->ITEMS[i].ITEM != NULL) return i;
  }
  return -1;
}

#pragma force_active on
// the slot of the equipped weapon, NULL without one
ItemSlot *UnitGetWeapon(Unit802BB9C4 *UNIT) {
  s8 INDEX = weapon_index(UNIT);
  if (INDEX < 0) {
    return NULL;
  }
  return &UNIT->ITEMS[INDEX];
}
#pragma pop

/* tu file UnitGetEquipWepI */
#pragma push
#pragma force_active on
// the row of the equipped weapon among the first four slots, -1 without one
s8 UnitGetEquipWepI(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    const ItemSlot *SLOT = &UNIT->ITEMS[i];
    if (SLOT->EQUIPPED && SLOT->ITEM != NULL) {
      return i;
    }
  }
  return -1;
}
#pragma pop

/* tu file UnitCopy */
#pragma push
#pragma use_lmw_stmw on
#ifdef __MWERKS__
// the parts of the unit record in the pieces they are copied in
typedef struct { u8 b[8]; } Bytes8;
typedef struct { s32 a, b; } Words2;
typedef struct {
  u8 pad[0x180];
  s32 PREV, NEXT;
  s32 PERSON, CLASS, GROUP, LINK;
  u8 ID_TO_Y[8];
  s32 FLAGS;
  u16 STATES;
  u16 WARDS;
  u8 HP_TO_LUCK[8];
  u8 DEFENSE_TO_GROW[3];
  u8 pad1B3;
  u8 GROW[8];
  Words2 SKILLS_LOW;
  Words2 SKILLS_HIGH;
  Bytes8 WEAPONS[4];
  Bytes8 ACCESSORIES[4];
  Words2 RANK;
  u8 SUPPORT_LOW[10];
  u8 SUPPORT_HIGH[10];
  u16 COUNTERS[6];
  u8 CHAPTER_TO_ORDER[3];
} UnitWords;
#else
typedef Unit802BB9C4 UnitWords;
#endif

#pragma force_active on
// copies the unit part of a record. the list links are cleared and the picture and position on the map stay as they are
void UnitCopy(UnitWords *DEST, UnitWords *SOURCE) {
  int i;
  if (SOURCE == DEST) {
    return;
  }
#ifdef __MWERKS__
  DEST->PREV = 0;
  DEST->NEXT = 0;
  DEST->PERSON = SOURCE->PERSON;
  DEST->CLASS = SOURCE->CLASS;
  DEST->GROUP = SOURCE->GROUP;
  DEST->LINK = SOURCE->LINK;
  for (i = 0; i < 8; i++) {
    DEST->ID_TO_Y[i] = SOURCE->ID_TO_Y[i];
  }
  DEST->FLAGS = SOURCE->FLAGS;
  DEST->STATES = SOURCE->STATES;
  DEST->WARDS = SOURCE->WARDS;
  for (i = 0; i < 8; i++) {
    DEST->HP_TO_LUCK[i] = SOURCE->HP_TO_LUCK[i];
  }
  for (i = 0; i < 3; i++) {
    DEST->DEFENSE_TO_GROW[i] = SOURCE->DEFENSE_TO_GROW[i];
  }
  for (i = 0; i < 8; i++) {
    DEST->GROW[i] = SOURCE->GROW[i];
  }
  DEST->SKILLS_LOW = SOURCE->SKILLS_LOW;
  DEST->SKILLS_HIGH = SOURCE->SKILLS_HIGH;
  for (i = 0; i < 4; i++) {
    ItemAssign((ItemSlot *)&DEST->WEAPONS[i], (ItemSlot *)&SOURCE->WEAPONS[i]);
    ItemAssign((ItemSlot *)&DEST->ACCESSORIES[i], (ItemSlot *)&SOURCE->ACCESSORIES[i]);
  }
  DEST->RANK = SOURCE->RANK;
  for (i = 0; i < 10; i++) {
    DEST->SUPPORT_LOW[i] = SOURCE->SUPPORT_LOW[i];
    DEST->SUPPORT_HIGH[i] = SOURCE->SUPPORT_HIGH[i];
  }
  for (i = 0; i < 6; i++) {
    DEST->COUNTERS[i] = SOURCE->COUNTERS[i];
  }
  for (i = 0; i < 3; i++) {
    DEST->CHAPTER_TO_ORDER[i] = SOURCE->CHAPTER_TO_ORDER[i];
  }
#else
  DEST->PREV = NULL;
  DEST->NEXT = NULL;
  DEST->PERSON = SOURCE->PERSON;
  DEST->CLASS = SOURCE->CLASS;
  DEST->GROUP = SOURCE->GROUP;
  DEST->LINK = SOURCE->LINK;
  DEST->ID = SOURCE->ID;
  DEST->AFFILIATION = SOURCE->AFFILIATION;
  for (i = 0; i < 6; i++) DEST->A19A[i] = SOURCE->A19A[i];
  DEST->FLAGS = SOURCE->FLAGS;
  DEST->ST = SOURCE->ST;
  DEST->HP = SOURCE->HP;
  DEST->UBUILD_GAIN = SOURCE->UBUILD_GAIN;
  DEST->UMOVE_GAIN = SOURCE->UMOVE_GAIN;
  for (i = 0; i < 8; i++) {
    DEST->GAINS[i] = SOURCE->GAINS[i];
    DEST->GROW[i] = SOURCE->GROW[i];
    DEST->RANK[i] = SOURCE->RANK[i];
    ItemAssign(&DEST->ITEMS[i], &SOURCE->ITEMS[i]);
  }
  for (i = 0; i < 4; i++) DEST->SKILLW[i] = SOURCE->SKILLW[i];
  for (i = 0; i < 20; i++) DEST->SUPPORT[i] = SOURCE->SUPPORT[i];
  for (i = 0; i < 6; i++) DEST->F228.A228[i] = SOURCE->F228.A228[i];
  DEST->F228.LAST_CHAPTER = SOURCE->F228.LAST_CHAPTER;
  DEST->F228.B235 = SOURCE->F228.B235;
  DEST->ORDER_ARMY[0] = SOURCE->ORDER_ARMY[0];
#endif
}
#pragma pop

/* tu file UnitGetDistance */
#pragma push
#define ABS(v) ((v) < 0 ? -(v) : (v))
#pragma force_active on
// the distance between two units in tiles
u8 UnitGetDistance(Unit802BB9C4 *UNIT, Unit802BB9C4 *OTHER) { return ABS(UNIT->X - OTHER->X) + ABS(UNIT->Y - OTHER->Y); }
#pragma pop

/* tu file UnitSetPosition */
#pragma push
void UnitSetModelPosition(Unit802BB9C4 *, f32, f32);

#pragma force_active on
// moves a unit to a tile, along with the unit it carries or is carried by
void UnitSetPosition(Unit802BB9C4 *UNIT, s8 X, s8 Y) {
  Unit802BB9C4 *LINKED;
  UNIT->X = X;
  UNIT->Y = Y;
  LINKED = UNIT->LINK;
  if (LINKED != NULL) {
    LINKED->X = X;
    LINKED->Y = Y;
    UnitSetModelPosition(LINKED, (0.5f) + X, (0.5f) + Y);
  }
}
#pragma pop

/* tu file UnitSetHP */
#pragma push
static inline ItemSlot *equipped_weapon(Unit802BB9C4 *UNIT) {
  s8 i = weapon_index(UNIT);
  if (i < 0) return NULL;
  return &UNIT->ITEMS[i];
}

static inline ItemSlot *equipped_accessory(Unit802BB9C4 *UNIT) {
  s8 i = accessory_index(UNIT);
  if (i < 0) return NULL;
  return &UNIT->ITEMS[4] + i;
}

static inline s8 base_hp(Unit802BB9C4Class *CLASS, Unit802BB9C4Person *PERSON, s32 GAIN, s32 CAP) {
  s8 HP = PERSON->BASES[STAT_HP] + CLASS->BASES[STAT_HP] + GAIN;
  if (HP > CAP) HP = CAP;
  if (HP < 0) HP = 0;
  return HP;
}

static inline s32 hp_bonus(Unit802BB9C4 *UNIT) {
  s32 BONUS = 0;
  ItemSlot *SLOT = equipped_weapon(UNIT);
  if (SLOT != NULL) BONUS = SLOT->ITEM->BONUS[STAT_HP];
  SLOT = equipped_accessory(UNIT);
  if (SLOT != NULL) BONUS = (s8)(BONUS + SLOT->ITEM->BONUS[STAT_HP]);
  return BONUS;
}

static inline s8 with_hp_bonus(s8 VALUE, Unit802BB9C4 *UNIT) {
  VALUE += hp_bonus(UNIT);
  return VALUE;
}

#pragma optimization_level 3
#pragma opt_common_subs off
#pragma force_active on
// sets the unit's hp, held between 0 and its maximum
void UnitSetHP(Unit802BB9C4 *UNIT, s32 HP) {
  Unit802BB9C4Class *CLASS = UNIT->CLASS;
  Unit802BB9C4Person *PERSON = UNIT->PERSON;
  s32 GAIN = (s8)UNIT->GAINS[STAT_HP];
  s32 CAP = CLASS->CAPS[STAT_HP];
  if (HP > with_hp_bonus(base_hp(CLASS, PERSON, GAIN, CAP), UNIT)) HP = with_hp_bonus(base_hp(CLASS, PERSON, GAIN, CAP), UNIT);
  if (HP < 0) HP = 0;
  UNIT->HP = HP;
}
#pragma pop

/* tu file UnitGetBonusExp */
#pragma push
s32 DifficultyGetBossExp(void);
u8 DifficultyGetThiefExp(void);

#pragma force_active on
// experience on top for beating a boss or a unit that can steal
u8 UnitGetBonusExp(Unit802BB9C4 *UNIT) {
  u8 EXP = 0;

  if (UnitTstSkill(UNIT->SKILLS, SID_BOSS)) {
    EXP = DifficultyGetBossExp();
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_STEAL)) {
    EXP += DifficultyGetThiefExp();
  }
  return EXP;
}
#pragma pop

/* tu file UnitGetKillLevel */
#pragma push
#ifdef __MWERKS__
s32 DifficultyGetPromotedExp(void);
#else
u8 DifficultyGetPromotedExp(void);
#endif

#pragma force_active on
// the level that counts for the experience of a kill. a promoted unit is 20 levels higher, and more on a higher difficulty
u8 UnitGetKillLevel(Unit802BB9C4 *UNIT) {
  u8 LEVEL;
  s32 TOTAL;

  if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER) != 0) {
    LEVEL = UNIT->LEVEL;
    TOTAL = LEVEL + DifficultyGetPromotedExp();
    return TOTAL + LEVEL_CAP;
  }
  return UNIT->LEVEL;
}
#pragma pop

/* tu file UnitGetFightLevel */
#pragma push
#pragma force_active on
// the level that counts for the experience of a fight, 20 higher for a promoted unit
u8 UnitGetFightLevel(Unit802BB9C4 *UNIT) {
    if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER) != 0) {
      return UNIT->LEVEL + LEVEL_CAP;
    }
    return UNIT->LEVEL;
}
#pragma pop

/* tu file UnitSetEXP */
#pragma push
#pragma force_active on
void UnitSetEXP(Unit802BB9C4 *UNIT, s32 EXP) {
  if (EXP != EXP_NONE && (EXP < 0 || EXP > 100)) return;
  UNIT->EXP = EXP;
}
#pragma pop

/* tu file UnitGetExp */
#pragma push
#pragma force_active on
// the unit's experience. enemies, the third army and the brothers never have any
u8 UnitGetExp(Unit802BB9C4 *UNIT) {
  Unit802BB9C4Group *GROUP = UNIT->GROUP;
  if (GROUP->FACTION == FACTION_ENEMY || GROUP->FACTION == FACTION_THIRD || GROUP->FACTION == FACTION_BROTHER) {
    return EXP_NONE;
  }
  return UNIT->EXP;
}
#pragma pop

/* tu file UnitGetTaunt */
#pragma push
#pragma force_active on
// what provoke and shade add to an enemy's score for attacking this unit: 50 more or 50 less
s32 UnitGetTaunt(Unit802BB9C4 *UNIT) {
    s32 SCORE;

    SCORE = 0;
    if (UnitTstSkill(UNIT->SKILLS, SID_PROVOKE) != 0) {
        SCORE = 50;
    }
    if (UnitTstSkill(UNIT->SKILLS, SID_SHADE) != 0) {
        SCORE = -50;
    }
    return SCORE;
}
#pragma pop

/* tu file UnitGetItemMove */
#pragma push
#pragma force_active on
// movement from the equipped items
s8 UnitGetItemMove(Unit802BB9C4 *UNIT) {
  s8 BONUS = 0;
  ItemSlot *SLOT;
  SLOT = equipped_weapon(UNIT);
  if (SLOT != NULL) BONUS = SLOT->ITEM->BONUS[ITEM_BONUS_MOVE];
  SLOT = equipped_accessory(UNIT);
  if (SLOT != NULL) BONUS += SLOT->ITEM->BONUS[ITEM_BONUS_MOVE];
  return BONUS;
}
#pragma pop

/* tu file UnitGetItemBuild */
#pragma push
#pragma force_active on
// build from the equipped items
s8 UnitGetItemBuild(Unit802BB9C4 *UNIT) {
  s8 BONUS = 0;
  ItemSlot *SLOT;
  SLOT = equipped_weapon(UNIT);
  if (SLOT != NULL) BONUS = SLOT->ITEM->BONUS[ITEM_BONUS_BUILD];
  SLOT = equipped_accessory(UNIT);
  if (SLOT != NULL) BONUS += SLOT->ITEM->BONUS[ITEM_BONUS_BUILD];
  return BONUS;
}
#pragma pop

/* tu file UnitGetSpeedBonus */
#pragma push
// a stat of the unit alone, without what it wears
static inline s8 base_stat(Unit802BB9C4 *UNIT, s32 STAT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT];
  s8 VALUE = UNIT->PERSON->BASES[STAT] + UNIT->CLASS->BASES[STAT] + UNIT->GAINS[STAT];
  if (VALUE > CAP) VALUE = CAP;
  if (VALUE < 0) VALUE = 0;
  return VALUE;
}
static inline s32 max_hp_bonus(Unit802BB9C4 *UNIT) {
  ItemSlot *SLOT;
  s32 BONUS = 0;
  SLOT = equipped_weapon(UNIT);
  if (SLOT) BONUS = (u8)SLOT->ITEM->BONUS[STAT_HP];
  SLOT = equipped_accessory(UNIT);
  if (SLOT) BONUS = (s8)(BONUS + SLOT->ITEM->BONUS[STAT_HP]);
  return BONUS;
}
static inline s8 with_max_hp_bonus(s8 VALUE, Unit802BB9C4 *UNIT) {
  VALUE += max_hp_bonus(UNIT);
  return VALUE;
}
static inline s8 max_hp(Unit802BB9C4 *UNIT) {
  return with_max_hp_bonus(base_stat(UNIT, STAT_HP), UNIT);
}
static inline u8 is_low_hp(s8 HP, s8 MAX) {
  return HP <= MAX / 2;
}

// resolve gives half of the stat again at half hp or less
static inline s32 resolve_bonus(Unit802BB9C4 *UNIT, s32 STAT) {
  s32 BONUS = 0;
  u8 HP = UNIT->UHP;
  if (is_low_hp(HP, max_hp(UNIT)) && UnitTstSkill(UNIT->SKILLS, SID_BLAVE)) {
    BONUS = (s8)(base_stat(UNIT, STAT) / 2);
  }
  return BONUS;
}
static inline s32 half_sum(s8 A, s8 B) {
  return (A + B) / 2;
}
// a carried unit costs half, unless the carrier has savior
static inline s32 with_passenger(Unit802BB9C4 *UNIT, s32 BONUS, s32 STAT) {
  if ((UNIT->FLAGS & UNIT_CARRIES) && !UnitTstSkill(UNIT->SKILLS, SID_RESCUEP)) {
    BONUS = (s8)(BONUS - half_sum(BONUS, base_stat(UNIT, STAT)));
  }
  return BONUS;
}
// what the equipped items add. a laguz held in half form loses half of what the form adds
static inline s32 with_items(Unit802BB9C4 *UNIT, s32 BONUS, s32 STAT) {
  ItemSlot *SLOT;
  SLOT = equipped_weapon(UNIT);
  if (SLOT != NULL) BONUS = (s8)(BONUS + SLOT->ITEM->BONUS[STAT]);
  SLOT = equipped_accessory(UNIT);
  if (SLOT != NULL) {
    BONUS += SLOT->ITEM->BONUS[STAT];
    if (*ItemGetFlags(SLOT) & ITEM_HALF_BEAST) {
      const char *NAME = PORT_PTR(char, UNIT->CLASS->COUNTERPART);
      Unit802BB9C4Class *HUMAN = NAME ? IdentFind(NAME) : NULL;
      BONUS = (s8)(BONUS - ((s8)UNIT->CLASS->BASES[STAT] - (s8)HUMAN->BASES[STAT]) / 2);
    }
  }
  return BONUS;
}

#pragma opt_dead_assignments off
#pragma force_active on
// what a fight adds to the base speed
s32 UnitGetSpeedBonus(Unit802BB9C4 *UNIT) {
  return with_items(UNIT, with_passenger(UNIT, resolve_bonus(UNIT, STAT_SPEED), STAT_SPEED), STAT_SPEED);
}

/* tu file UnitGetSkillBonus */
// the same for the skill
s32 UnitGetSkillBonus(Unit802BB9C4 *UNIT) {
  return with_items(UNIT, with_passenger(UNIT, resolve_bonus(UNIT, STAT_SKILL), STAT_SKILL), STAT_SKILL);
}

typedef struct RhythmBonus {
  u8 STRENGTH;
  u8 OTHERS[3];
  u8 LAST;
} RhythmBonus;

static inline f32 rhythm(Unit802BB9C4 *UNIT) {
  s32 DAY = RhythmDay(&lbl_8033A708.F3C0);
  return RhythmAt(DAY, UNIT->PERSON->RHYTHM_PHASE, UNIT->F228.URHYTHM, UNIT->PERSON->RHYTHM_PERIOD);
}
static inline s32 with_items_and_rhythm(Unit802BB9C4 *UNIT, s32 BONUS) {
  ItemSlot *SLOT;
  RhythmBonus RESULT, RHYTHM;
  SLOT = equipped_weapon(UNIT);
  if (SLOT != NULL) BONUS = (s8)(BONUS + SLOT->ITEM->BONUS[STAT_STRENGTH]);
  SLOT = equipped_accessory(UNIT);
  if (SLOT != NULL) {
    BONUS += SLOT->ITEM->BONUS[STAT_STRENGTH];
    if (*ItemGetFlags(SLOT) & ITEM_HALF_BEAST) {
      const char *NAME = PORT_PTR(char, UNIT->CLASS->COUNTERPART);
      Unit802BB9C4Class *HUMAN = NAME ? IdentFind(NAME) : NULL;
      BONUS = (s8)(BONUS - ((s8)UNIT->CLASS->BASES[STAT_STRENGTH] - (s8)HUMAN->BASES[STAT_STRENGTH]) / 2);
    }
  }
  RhythmBonuses((s8 *)&RESULT, UNIT->SKILLS, rhythm(UNIT));
  RHYTHM = RESULT;
  BONUS += RHYTHM.STRENGTH;
  return BONUS;
}

/* tu file UnitGetStrengthBonus */
// the same for the strength, with the biorhythm. carrying a unit costs no strength
s32 UnitGetStrengthBonus(Unit802BB9C4 *UNIT) {
  return with_items_and_rhythm(UNIT, resolve_bonus(UNIT, STAT_STRENGTH));
}
#pragma pop

/* tu file UnitGetStat */
#pragma push
static inline s32 item_bonus(Unit802BB9C4 *UNIT, s32 STAT) {
  ItemSlot *SLOT;
  s32 BONUS = 0;
  SLOT = equipped_weapon(UNIT);
  if (SLOT) BONUS = (s8)SLOT->ITEM->BONUS[STAT];
  SLOT = equipped_accessory(UNIT);
  if (SLOT) BONUS = (s8)(BONUS + SLOT->ITEM->BONUS[STAT]);
  return BONUS;
}

static inline s8 base_luck(Unit802BB9C4 *UNIT) {
  s8 STAT = UNIT->PERSON->BASES[STAT_LUCK] + UNIT->GAINS[STAT_LUCK];
  if (STAT > LUCK_CAP) STAT = LUCK_CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}
static inline s8 with_luck_bonus(s8 STAT, Unit802BB9C4 *UNIT) {
  STAT += item_bonus(UNIT, STAT_LUCK);
  if (STAT < 0) STAT = 0;
  return STAT;
}

static inline s8 total_build(Unit802BB9C4 *UNIT) {
  s32 TOTAL;
  TOTAL = UNIT->PERSON->BUILD;
  TOTAL += UNIT->CLASS->BUILD;
  TOTAL += UNIT->BUILD_GAIN;
  TOTAL += (s8)item_bonus(UNIT, ITEM_BONUS_BUILD);
  if (TOTAL > BUILD_CAP) TOTAL = BUILD_CAP;
  if (TOTAL < 0) TOTAL = 0;
  return TOTAL;
}

static inline s8 total_move(Unit802BB9C4 *UNIT) {
  s32 TOTAL;
  if (UNIT->ST.SHOCK) return 0;
  TOTAL = UNIT->CLASS->MOVE;
  TOTAL += UNIT->MOVE_GAIN;
  TOTAL += UnitTstSkill(UNIT->SKILLS, SID_SWIFT) ? 2 : 0;
  TOTAL += (s8)item_bonus(UNIT, ITEM_BONUS_MOVE);
  if (TOTAL > MOVE_CAP) TOTAL = MOVE_CAP;
  if (TOTAL < 0) TOTAL = 0;
  return TOTAL;
}

#pragma force_active on
// one effective stat by number: 0 to 7 in stat order, 8 build, 9 movement
s8 UnitGetStat(Unit802BB9C4 *UNIT, u8 STAT) {
  switch (STAT) {
  case STAT_HP:
    return max_hp(UNIT);
  case STAT_STRENGTH:
    return UnitGetStr(UNIT);
  case STAT_MAGIC:
    return UnitGetMpow(UNIT);
  case STAT_SKILL:
    return UnitGetTech(UNIT);
  case STAT_SPEED:
    return UnitGetQuick(UNIT);
  case STAT_LUCK:
    return with_luck_bonus(base_luck(UNIT), UNIT);
  case STAT_DEFENSE:
    return UnitGetDef(UNIT);
  case STAT_RESISTANCE:
    return UnitGetMdef(UNIT);
  case 8:
    return total_build(UNIT);
  case 9:
    return total_move(UNIT);
  }
  return -1;
}
#pragma pop

/* tu file UnitGetLargePortrait */
#pragma push
#pragma force_active on
// the id of the unit's large portrait. ike and the unit PID_VOKE have a second one once they are promoted
char *UnitGetLargePortrait(Unit802BB9C4 *UNIT) {
  Unit802BB9C4Person *PERSON;
  if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER) == 0) {
    return PersonGetLargePortrait(UNIT->PERSON);
  }
  PERSON = UNIT->PERSON;
  if (PERSON == PersonGetByPID("PID_IKE")) {
    return "FID_L_IKE2";
  }
  PERSON = UNIT->PERSON;
  if (PERSON == PersonGetByPID("PID_VOKE")) {
    return "FID_L_VOKE2";
  }
  return PersonGetLargePortrait(UNIT->PERSON);
}
#pragma pop

/* tu file UnitGetSmallPortrait */
#pragma push
#pragma force_active on
// the id of the unit's small portrait, by the same rule
char *UnitGetSmallPortrait(Unit802BB9C4 *UNIT) {
  Unit802BB9C4Person *PERSON;
  if (UnitTstSkill(UNIT->SKILLS, SID_HIGHER) == 0) {
    return PORT_PTR(char, UNIT->PERSON->PORTRAIT);
  }
  PERSON = UNIT->PERSON;
  if (PERSON == PersonGetByPID("PID_IKE")) {
    return "FID_IKE2";
  }
  PERSON = UNIT->PERSON;
  if (PERSON == PersonGetByPID("PID_VOKE")) {
    return "FID_VOKE2";
  }
  return PORT_PTR(char, UNIT->PERSON->PORTRAIT);
}
#pragma pop
