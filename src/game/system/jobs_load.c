#include "m2c/m2c_prelude.h"
#include "game/system/database_counts.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/arena.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item.h"
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#include "game/unit/unit_record.h"

#ifdef __MWERKS__
Unit802BB9C4Class *__construct_new_array(void *, void (*)(void *), void *, s32, s32);
#else
#include "m2c/port_runtime.h"
static void construct_one(void *OBJECT) { ClassInit(OBJECT); }
#endif
#ifdef PORT_GAME_SDK
void *strstr(char *, char *);
#endif
#include "game/system/database_strings.h"
#include "game/system/data_reader.h"

// the numbers of a class in the file, behind its texts. luck has a base and a cap there too, but nobody reads them
typedef struct ClassDataTail {
  u8 BUILD;
  u8 WEIGHT;
  u8 MOVE;
  u8 U3F;
  u8 CAPACITY;
  u8 SIGHT;
  u8 MOVE_TYPE;
  u8 ATTRIBUTES;
  u8 BASES[8];
  u8 CAPS[8];
  u8 GROWTH[8];
  u8 GROWTH_TO_FOE[8];
} ClassDataTail;
PORT_LAYOUT(ClassDataTailLayout, sizeof(ClassDataTail) == 0x28 && PORT_OFFSET(ClassDataTail, BASES) == 8 &&
  PORT_OFFSET(ClassDataTail, CAPS) == 0x10 && PORT_OFFSET(ClassDataTail, GROWTH_TO_FOE) == 0x20)

// makes the classes from JobData
void JobsLoad(void) {
  u8 *DATA;
  const ClassDataTail *TAIL;
  Unit802BB9C4Class *CLASS;
  uptr JID;
  register s32 i;
  char *STRINGS;
  s32 COUNT;
  char *RANKS;

  DATA = IdentFind2(STR_JOB_DATA);
  COUNT = read_count(&DATA);
  lbl_80375478 = COUNT;
#ifdef __MWERKS__
  lbl_8037547C = __construct_new_array(ArenaAllocPlain(COUNT * sizeof(Unit802BB9C4Class) + 0x10), (void (*)(void *))ClassInit, 0, sizeof(Unit802BB9C4Class), COUNT);
#else
  lbl_8037547C = port_rt_construct_new_array(ArenaAllocPlain(COUNT * sizeof(Unit802BB9C4Class) + PORT_RT_ARRAY_HEADER_SIZE),
    construct_one, NULL, sizeof(Unit802BB9C4Class), COUNT);
#endif
  STRINGS = lbl_80271288;
  i = 0;
#ifdef __MWERKS__
  // the dead neg makes mwcc load the loop counter before the mr, the neg itself is dropped
  asm { neg r11, i }
#endif
  CLASS = lbl_8037547C;
  for (; i < lbl_80375478; i++, CLASS++) {
    CLASS->INDEX = i + 1;
    JID = read_word(&DATA);
    CLASS->JID = PORT_GADDR(char *, JID);
    PORT_SET_ADDR32(char, CLASS->NAME_KEY, read_word(&DATA));
    PORT_SET_ADDR32(char, CLASS->HELP_KEY, read_word(&DATA));
    PORT_SET_ADDR32(char, CLASS->COUNTERPART, read_word(&DATA));
    PORT_SET_ADDR32(char, CLASS->INNATE_WEAPON, read_word(&DATA));
    RANKS = READ_TEXT(&DATA);
    RanksParse(CLASS->RANK, (s8 *)RANKS);
    CLASS->WEAPON_RANKS = RANKS;
    { u8 *SKILLS = CLASS->SKILL_BYTES; UnitAddSkill((u32 *)SKILLS, READ_TEXT(&DATA)); }
    { u8 *SKILLS = CLASS->SKILL_BYTES; UnitAddSkill((u32 *)SKILLS, READ_TEXT(&DATA)); }
    { u8 *SKILLS = CLASS->SKILL_BYTES; UnitAddSkill((u32 *)SKILLS, READ_TEXT(&DATA)); }
    { u8 *SKILLS = CLASS->SKILL_BYTES; UnitAddSkill((u32 *)SKILLS, READ_TEXT(&DATA)); }
    { u8 *SKILLS = CLASS->SKILL_BYTES; UnitAddSkill((u32 *)SKILLS, READ_TEXT(&DATA)); }
    if (!UnitTstSkill(CLASS->SKILL_BYTES, SID_TWICE)) {
      SkillSetAdd((u32 *)CLASS->SKILL_BYTES, SID_TACKLE);
    }
    { u16 *KINDS = &CLASS->KINDS; ClassKindsAddWord(KINDS, READ_TEXT(&DATA)); }
    { u16 *KINDS = &CLASS->KINDS; ClassKindsAddWord(KINDS, READ_TEXT(&DATA)); }
    { u16 *KINDS = &CLASS->KINDS; ClassKindsAddWord(KINDS, READ_TEXT(&DATA)); }
    PORT_SET_ADDR32(char, CLASS->NAME, read_word(&DATA));
    TAIL = (const ClassDataTail *)DATA;
    CLASS->BUILD = TAIL->BUILD;
    CLASS->WEIGHT = TAIL->WEIGHT;
    CLASS->MOVE = TAIL->MOVE;
    CLASS->U3F = TAIL->U3F;
    CLASS->CAPACITY = TAIL->CAPACITY;
    CLASS->SIGHT = TAIL->SIGHT;
    CLASS->MOVE_TYPE = TAIL->MOVE_TYPE;
    CLASS->ATTRIBUTES[0] = TAIL->ATTRIBUTES;
    CLASS->BASES[STAT_HP] = TAIL->BASES[STAT_HP];
    CLASS->BASES[STAT_STRENGTH] = TAIL->BASES[STAT_STRENGTH];
    CLASS->BASES[STAT_MAGIC] = TAIL->BASES[STAT_MAGIC];
    CLASS->BASES[STAT_SKILL] = TAIL->BASES[STAT_SKILL];
    CLASS->BASES[STAT_SPEED] = TAIL->BASES[STAT_SPEED];
    CLASS->BASES[STAT_DEFENSE] = TAIL->BASES[STAT_DEFENSE];
    CLASS->BASES[STAT_RESISTANCE] = TAIL->BASES[STAT_RESISTANCE];
    CLASS->UCAPS[STAT_HP] = TAIL->CAPS[STAT_HP];
    CLASS->UCAPS[STAT_STRENGTH] = TAIL->CAPS[STAT_STRENGTH];
    CLASS->UCAPS[STAT_MAGIC] = TAIL->CAPS[STAT_MAGIC];
    CLASS->UCAPS[STAT_SKILL] = TAIL->CAPS[STAT_SKILL];
    CLASS->UCAPS[STAT_SPEED] = TAIL->CAPS[STAT_SPEED];
    CLASS->UCAPS[STAT_DEFENSE] = TAIL->CAPS[STAT_DEFENSE];
    CLASS->UCAPS[STAT_RESISTANCE] = TAIL->CAPS[STAT_RESISTANCE];
    CLASS->GROWTH[STAT_HP] = TAIL->GROWTH[STAT_HP];
    CLASS->GROWTH[STAT_STRENGTH] = TAIL->GROWTH[STAT_STRENGTH];
    CLASS->GROWTH[STAT_MAGIC] = TAIL->GROWTH[STAT_MAGIC];
    CLASS->GROWTH[STAT_SKILL] = TAIL->GROWTH[STAT_SKILL];
    CLASS->GROWTH[STAT_SPEED] = TAIL->GROWTH[STAT_SPEED];
    CLASS->GROWTH[STAT_LUCK] = TAIL->GROWTH[STAT_LUCK];
    CLASS->GROWTH[STAT_DEFENSE] = TAIL->GROWTH[STAT_DEFENSE];
    CLASS->GROWTH[STAT_RESISTANCE] = TAIL->GROWTH[STAT_RESISTANCE];
    CLASS->GROWTH_TO_FOE[STAT_HP] = TAIL->GROWTH_TO_FOE[STAT_HP];
    CLASS->GROWTH_TO_FOE[STAT_STRENGTH] = TAIL->GROWTH_TO_FOE[STAT_STRENGTH];
    CLASS->GROWTH_TO_FOE[STAT_MAGIC] = TAIL->GROWTH_TO_FOE[STAT_MAGIC];
    CLASS->GROWTH_TO_FOE[STAT_SKILL] = TAIL->GROWTH_TO_FOE[STAT_SKILL];
    CLASS->GROWTH_TO_FOE[STAT_SPEED] = TAIL->GROWTH_TO_FOE[STAT_SPEED];
    CLASS->GROWTH_TO_FOE[STAT_LUCK] = TAIL->GROWTH_TO_FOE[STAT_LUCK];
    CLASS->GROWTH_TO_FOE[STAT_DEFENSE] = TAIL->GROWTH_TO_FOE[STAT_DEFENSE];
    CLASS->GROWTH_TO_FOE[STAT_RESISTANCE] = TAIL->GROWTH_TO_FOE[STAT_RESISTANCE];
    // the classes of women have "/F" in their id
    if (strstr(PORT_GADDR(char *, JID), STRINGS + (STR_FEMALE_CLASS - lbl_80271288))) {
      UnitAddSkill((u32 *)CLASS->SKILL_BYTES, STR_SID_FEMALE);
    }
    IdentAdd(CLASS->JID, CLASS);
    DATA = NEXT_RECORD(TAIL);
  }
}
