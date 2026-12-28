#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/map/dispos_record.h"
#include "game/proto/memory_card.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_record.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_transform.h"
#pragma use_lmw_stmw on

PORT_LAYOUT(DisposUnitInputsLayout, sizeof(Dispos8010832C) == 0x68 &&
  PORT_OFFSET(Dispos8010832C, ITEMS) == 0x10 && PORT_OFFSET(Dispos8010832C, END.R.SKILLS) == 0x48)

#define HALFWORDS(U) ((s16 *)(U)->F228.A228)
typedef Dispos8010832C Rec;

#ifdef __MWERKS__
Unit802BB9C4Person *IdentFind(void *);
#else
#include "game/proto/ident_base.h"
#endif

#ifdef __MWERKS__
ItemSlot *UnitGetItem(Unit802BB9C4 *, s32);
#else
#include "game/proto/unit_stats.h"
#endif
#ifdef __MWERKS__
ItemSlot *UnitGetItemChecked(Unit802BB9C4 *, s32);
void UnitSetPosition(Unit802BB9C4 *, u8, u8);
#else
#endif
#ifdef __MWERKS__
void UnitSetHP(Unit802BB9C4 *, s32);
#else
#endif
PORT_C_ENTRY void UnitSetBehaviours(Unit802BB9C4 *, Rec *);

#include "game/proto/unit_can_use_or_consume.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/unit_add_item.h"

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

static inline u8 item_kind(ItemRec *ITEM) {
  return ITEM ? ITEM->TYPE : 0xC;
}

static inline u8 item_rank(ItemRec *ITEM) {
  return ITEM ? ITEM->RANK : 0;
}

static inline u32 item_rank_word(ItemRec *ITEM) {
  return ITEM ? ITEM->RANK : 0;
}

static inline u32 has_item(register ItemRec *ITEM) {
  register uptr VALUE = 0UL - (uptr) ITEM;
  VALUE = VALUE | (uptr)ITEM;
#ifdef __MWERKS__
  asm { srwi VALUE, VALUE, 31 }
#else
  VALUE = VALUE >> (sizeof(uptr) * 8 - 1);
#endif
  return (u32)VALUE;
}

static inline u8 person_rank(Unit802BB9C4 *UNIT, u8 KIND) {
  return UNIT->PERSON->RANK[KIND];
}

static inline void set_rank(Unit802BB9C4 *UNIT, u8 KIND, u8 v) {
  UNIT->RANK[KIND] = v;
}

static inline u8 *person_ranks(Unit802BB9C4Person *PERSON) {
  return PERSON->RANK;
}

#ifdef __MWERKS__
// rule: bytes the slot flag bits share one byte and the native code tests it as a whole
static inline u8 slot_flags(ItemSlot *s) { return ((u8 *)s)[5]; }
#endif

static inline void mark_drop(ItemSlot *s) { s->DROPS = 1; }
static inline s8 person_level(Unit802BB9C4Person *PERSON) { return PERSON->LEVEL; }
#pragma push
#pragma force_active off
#pragma always_inline on
#pragma cplusplus on
// makes a unit from its line in a chapter's placement file
static inline void build_unit(Unit802BB9C4 *UNIT, Rec *PLACEMENT, u8 &j, s32 &i) {
  register uptr CURSOR_RANK;
  register s32 INDEX4;
  register u32 BOOL;
  ItemSlot *s;
  register ItemRec *ITEM;
  u8 tmp[8];
  Unit802BB9C4Person *PERSON;
  Unit802BB9C4Class *CLASS;
  typedef u8 (*GET_LV)(Unit802BB9C4 *, u8);

  UNIT->PERSON = (Unit802BB9C4Person *)IdentFind(PLACEMENT->ID);
  UNIT->EXP = 0;
  UNIT->UBUILD_GAIN = 0;
  UNIT->UMOVE_GAIN = 0;
  UNIT->FLAGS = 0;
  UnitStatesClear(&UNIT->ST);
  UNIT->LINK = 0;
  UNIT->SKILLW[3] = 0;
  UNIT->SKILLW[2] = 0;
  UNIT->SKILLW[1] = 0;
  UNIT->SKILLW[0] = 0;
  HALFWORDS(UNIT)[0] = 0;
  HALFWORDS(UNIT)[1] = 0;
  HALFWORDS(UNIT)[2] = 0;
  HALFWORDS(UNIT)[3] = 0;
  HALFWORDS(UNIT)[4] = 0;
  HALFWORDS(UNIT)[5] = 0;
  UNIT->F228.LAST_CHAPTER = 0;
  UNIT->F228.B235 = 0;
  if (PLACEMENT->CLASS == NULL) {
    UNIT->CLASS = (Unit802BB9C4Class *)IdentFind(PORT_PTR(char, UNIT->PERSON->CLASS_NAME));
  } else {
    UNIT->CLASS = (Unit802BB9C4Class *)IdentFind(PLACEMENT->CLASS);
  }
  UnitSetPosition(UNIT, PLACEMENT->X, PLACEMENT->Y);
  PERSON = UNIT->PERSON;
  UNIT->SKILLW[0] |= PERSON->SKILLS[0];
  UNIT->SKILLW[1] |= PERSON->SKILLS[1];
  UNIT->SKILLW[2] |= PERSON->SKILLS[2];
  UNIT->SKILLW[3] |= PERSON->SKILLS[3];
  CLASS = UNIT->CLASS;
  UNIT->SKILLW[0] |= CLASS->SKILLW[0];
  UNIT->SKILLW[1] |= CLASS->SKILLW[1];
  UNIT->SKILLW[2] |= CLASS->SKILLW[2];
  UNIT->SKILLW[3] |= CLASS->SKILLW[3];
  for (i = 0; i < 5; i++) {
    if (PLACEMENT->END.R.SKILLS[i] != NULL) UnitAddSkill(UNIT->SKILLW, PLACEMENT->END.R.SKILLS[i]);
  }
  if (strcmp(PLACEMENT->CLASS, PORT_PTR(char, UNIT->PERSON->CLASS_NAME)) != 0 || PLACEMENT->LEVEL > person_level(UNIT->PERSON)) {
    UNIT->LEVEL = PLACEMENT->LEVEL;
  } else {
    UNIT->LEVEL = UNIT->PERSON->LEVEL;
  }
  if (UnitTstSkill(UNIT->SKILLW, SID_SUMMONED)) {
    if (BMGetActor()) BMGetActor();
    if (UnitTstSkill(UNIT->SKILLW, SID_HIGHER)) {
      UNIT->LEVEL = 1;
    } else {
      UNIT->LEVEL = 10;
    }
  }
  UnitInitGauge(UNIT);
  if (PLACEMENT->END.R.STATS[8] != 0 && PLACEMENT->END.R.STATS[8] < 20) UNIT->GAUGE = PLACEMENT->END.R.STATS[8];
  if (PLACEMENT->FLAGS & PLACE_GENERIC) {
    UnitGrowToLevel(UNIT);
    UnitRollRhythm(HALFWORDS(UNIT));
  }
  tmp[0] = PLACEMENT->END.R.STATS[0];
  tmp[1] = PLACEMENT->END.R.STATS[1];
  tmp[2] = PLACEMENT->END.R.STATS[2];
  tmp[3] = PLACEMENT->END.R.STATS[3];
  tmp[4] = PLACEMENT->END.R.STATS[4];
  tmp[5] = PLACEMENT->END.R.STATS[5];
  tmp[6] = PLACEMENT->END.R.STATS[6];
  tmp[7] = PLACEMENT->END.R.STATS[7];
  UnitAddStats(UNIT, tmp);
  UNIT->GROW[STAT_HP] = UNIT->PERSON->GROW[STAT_HP];
  UNIT->GROW[STAT_STRENGTH] = UNIT->PERSON->GROW[STAT_STRENGTH];
  UNIT->GROW[STAT_MAGIC] = UNIT->PERSON->GROW[STAT_MAGIC];
  UNIT->GROW[STAT_SKILL] = UNIT->PERSON->GROW[STAT_SKILL];
  UNIT->GROW[STAT_SPEED] = UNIT->PERSON->GROW[STAT_SPEED];
  UNIT->GROW[STAT_LUCK] = UNIT->PERSON->GROW[STAT_LUCK];
  UNIT->GROW[STAT_DEFENSE] = UNIT->PERSON->GROW[STAT_DEFENSE];
  UNIT->GROW[STAT_RESISTANCE] = UNIT->PERSON->GROW[STAT_RESISTANCE];
  for (i = 0; i < 8; i++) {
    if (PLACEMENT->ITEMS[i] != NULL && (!(PLACEMENT->ITEMFLAGS[i] & 2) || lbl_8033A708.PLAYTHROUGH != 1)) {
      UnitAddItem(UNIT, (sptr)PLACEMENT->ITEMS[i]);
      if (PLACEMENT->ITEMFLAGS[i] & 1) {
        if (PLACEMENT->ITEMFLAGS[i] & 2) {
          UnitClearDrops(UNIT);
          mark_drop(UnitGetItemChecked(UNIT, i));
        } else if (!UnitHasDrop(UNIT)) {
          mark_drop(UnitGetItemChecked(UNIT, i));
        }
      }
    }
  }
  UnitGiveInnateWeapon(UNIT);
  UNIT->RANK[0] = UNIT->CLASS->RANK[0];
  UNIT->RANK[1] = UNIT->CLASS->RANK[1];
  UNIT->RANK[2] = UNIT->CLASS->RANK[2];
  UNIT->RANK[3] = UNIT->CLASS->RANK[3];
  UNIT->RANK[4] = UNIT->CLASS->RANK[4];
  UNIT->RANK[5] = UNIT->CLASS->RANK[5];
  UNIT->RANK[6] = UNIT->CLASS->RANK[6];
  UNIT->RANK[7] = UNIT->CLASS->RANK[7];
  UnitAddSkillRanks(UNIT);
  for (j = 0; j < 8; j++) {
    if (((GET_LV)UnitGetWeaponRank)(UNIT, j) && person_ranks(UNIT->PERSON)[j] != 0) {
      ((u8 *)UNIT->RANK)[j] = person_ranks(UNIT->PERSON)[j];
    }
  }
  if (PLACEMENT->FLAGS & PLACE_GENERIC) {
    for (INDEX4 = 0; INDEX4 < 4; INDEX4++) {
      s = UnitGetItem(UNIT, INDEX4);
      if (s) {
        ITEM = s->ITEM;
        if (has_item(ITEM)) {
          {
            register u32 RAW = UnitCanUseOrConsume(UNIT, ITEM);
            BOOL = RAW & 0xFF;
          }
          if (!BOOL) {
            ITEM = s->ITEM;
            if (item_kind(ITEM) < 8) {
              {
                register u32 RAW = ((GET_LV)UnitGetWeaponRank)(UNIT, item_kind(ITEM));
                BOOL = RAW & 0xFF;
              }
              if (!BOOL) {
#ifdef __MWERKS__
                BOOL = slot_flags(s);
                asm { rlwinm BOOL, BOOL, 26, 31, 31 }
#else
                BOOL = s->DROPS;
#endif
                if (!BOOL) ConsoleSetHidden(0);
              } else {
                ITEM = s->ITEM;
                register u32 RAW_RANK = item_rank_word(ITEM);
                CURSOR_RANK = RAW_RANK & 0xFF;
                {
                  register u32 RAW = ((GET_LV)UnitGetWeaponRank)(UNIT, item_kind(ITEM));
                  BOOL = RAW & 0xFF;
                }
                if (BOOL < CURSOR_RANK) {
                  ((u8 *)UNIT->RANK)[item_kind(s->ITEM)] = item_rank(s->ITEM);
                }
              }
            }
          }
        }
      }
    }
  }
  UnitInitSupports(UNIT);
  UnitEquipWeapon(UNIT, -1);
  UnitEquipAccessory(UNIT, -1);
  UnitSetHP(UNIT, UnitGetMaxHP(UNIT));
  if ((u8)UnitHasBeastAccessory(UNIT) && !UnitTstSkill(UNIT->SKILLW, SID_LYCANTHROPE)) {
    UnitTransform(UNIT);
  }
  UnitModelClear(UNIT);
  if (PLACEMENT->END.R.AFFILIATION != 0) UNIT->AFFILIATION = PLACEMENT->END.R.AFFILIATION;
  if (PLACEMENT->FLAGS & PLACE_LEADER) UNIT->FLAGS |= 0x100;
  UnitClearBehaviours(UNIT);
  UnitSetBehaviours(UNIT, PLACEMENT);
  UNIT->TURN_GROUP = PLACEMENT->END.R.TURN_GROUP;
  if (PLACEMENT->FLAGS & PLACE_STAYS) UNIT->FLAGS2 |= 0x02000000;
  if (PLACEMENT->FLAGS & PLACE_OPENS_DOORS) UNIT->FLAGS2 |= 0x10000000;
  if (PLACEMENT->FLAGS & PLACE_OPENS_CHESTS) UNIT->FLAGS2 |= 0x20000000;
  if (PLACEMENT->FLAGS & PLACE_KNOWS_HOLES) UNIT->FLAGS2 |= 0x20000;
  SystemAddPerson(&SYSTEM_RECORD, UNIT->PERSON);
  UNIT->FLAGS |= 0x80000;
}

#pragma cplusplus off
#pragma pop
#pragma push
#pragma always_inline on
// makes a unit from its line in a chapter's placement file
PORT_C_ENTRY void UnitCreateFromDispos(Unit802BB9C4 *UNIT, Rec *PLACEMENT) {
  register u8 J = 0;
  s32 i;
  build_unit(UNIT, PLACEMENT, J, i);
}
#pragma pop
