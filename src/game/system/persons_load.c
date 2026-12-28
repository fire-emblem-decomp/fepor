#include "m2c/m2c_prelude.h"
#include "game/system/database_counts.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/arena.h"
#include "game/unit/unit_record.h"

void RanksParse(u8 *RANKS, char *LETTERS);
u16 GetRnd(s32 LIMIT);

#ifdef __MWERKS__
Unit802BB9C4Person *__construct_new_array(void *, void *(*)(void *), void *, s32, s32);
#else
#include "m2c/port_runtime.h"
static void construct_one(void *OBJECT) { PersonInit(OBJECT); }
#endif
#include "game/system/database_strings.h"
#include "game/system/data_reader.h"

// the numbers of a person in the file, behind its texts
typedef struct PersonDataTail {
  u8 LIST_ORDER[2];
  u8 RHYTHM_PHASE[2];
  u8 START_GAUGE;
  u8 RHYTHM_PERIOD;
  u8 LEVEL;
  u8 BUILD;
  u8 WEIGHT;
  u8 BASES[8];
  u8 GROWTH[8];
  u8 GROW[8];
} PersonDataTail;
PORT_LAYOUT(PersonDataTailLayout, sizeof(PersonDataTail) == 0x21 &&
  PORT_OFFSET(PersonDataTail, RHYTHM_PHASE) == 2 && PORT_OFFSET(PersonDataTail, START_GAUGE) == 4 &&
  PORT_OFFSET(PersonDataTail, RHYTHM_PERIOD) == 5 && PORT_OFFSET(PersonDataTail, LEVEL) == 6)

// makes the persons from PersonData
void PersonsLoad(void) {
  u8 *DATA;
  const PersonDataTail *TAIL;
  Unit802BB9C4Person *PERSON;
  s32 i;
  s32 COUNT;
  u16 PHASE;
  u16 PHASE_IN_FILE;
  u8 PERIOD;

  DATA = IdentFind2(STR_PERSON_DATA);
  COUNT = read_count(&DATA);
  lbl_80375470 = COUNT;
#ifdef __MWERKS__
  lbl_80375474 = __construct_new_array(ArenaAllocPlain(COUNT * sizeof(Unit802BB9C4Person) + 0x10), PersonInit, 0, sizeof(Unit802BB9C4Person), COUNT);
#else
  lbl_80375474 = port_rt_construct_new_array(ArenaAllocPlain(COUNT * sizeof(Unit802BB9C4Person) + PORT_RT_ARRAY_HEADER_SIZE),
    construct_one, NULL, sizeof(Unit802BB9C4Person), COUNT);
#endif
  for (i = 0, PERSON = lbl_80375474; i < lbl_80375470; i++, PERSON++) {
    PERSON->INDEX = i + 1;
    PERSON->PID = READ_TEXT(&DATA);
    PORT_SET_ADDR32(char, PERSON->NAME_KEY, read_word(&DATA));
    PORT_SET_ADDR32(char, PERSON->HELP_KEY, read_word(&DATA));
    PORT_SET_ADDR32(char, PERSON->PORTRAIT, read_word(&DATA));
    PORT_SET_ADDR32(char, PERSON->CLASS_NAME, read_word(&DATA));
    PERSON->AFFINITY = AffinityParse(READ_TEXT(&DATA));
    { u8 *RANKS = PERSON->RANK; RanksParse(RANKS, READ_TEXT(&DATA)); }
    { u32 *SKILLS = PERSON->SKILLS; UnitAddSkill(SKILLS, READ_TEXT(&DATA)); }
    { u32 *SKILLS = PERSON->SKILLS; UnitAddSkill(SKILLS, READ_TEXT(&DATA)); }
    { u32 *SKILLS = PERSON->SKILLS; UnitAddSkill(SKILLS, READ_TEXT(&DATA)); }
    PORT_SET_ADDR32(char, PERSON->NAME[0], read_word(&DATA));
    PORT_SET_ADDR32(char, PERSON->NAME[1], read_word(&DATA));
    TAIL = (const PersonDataTail *)DATA;
    PERSON->LIST_ORDER = (TAIL->LIST_ORDER[0] << 8) + TAIL->LIST_ORDER[1];
    // most persons have no phase and no period of their own
    PHASE_IN_FILE = (TAIL->RHYTHM_PHASE[0] << 8) + TAIL->RHYTHM_PHASE[1];
    PHASE = PHASE_IN_FILE;
    if (PHASE_IN_FILE == 0) PHASE = GetRnd(366);
    PERSON->RHYTHM_PHASE = PHASE;
    PERSON->START_GAUGE = TAIL->START_GAUGE;
    PERIOD = TAIL->RHYTHM_PERIOD;
    if (PERIOD == 0) PERIOD = 30;
    PERSON->RHYTHM_PERIOD = PERIOD;
    PERSON->LEVEL = TAIL->LEVEL;
    PERSON->BUILD = TAIL->BUILD;
    PERSON->WEIGHT = TAIL->WEIGHT;
    PERSON->BASES[STAT_HP] = TAIL->BASES[STAT_HP];
    PERSON->BASES[STAT_STRENGTH] = TAIL->BASES[STAT_STRENGTH];
    PERSON->BASES[STAT_MAGIC] = TAIL->BASES[STAT_MAGIC];
    PERSON->BASES[STAT_SKILL] = TAIL->BASES[STAT_SKILL];
    PERSON->BASES[STAT_SPEED] = TAIL->BASES[STAT_SPEED];
    PERSON->BASES[STAT_LUCK] = TAIL->BASES[STAT_LUCK];
    PERSON->BASES[STAT_DEFENSE] = TAIL->BASES[STAT_DEFENSE];
    PERSON->BASES[STAT_RESISTANCE] = TAIL->BASES[STAT_RESISTANCE];
    PERSON->GROWTH[STAT_HP] = TAIL->GROWTH[STAT_HP];
    PERSON->GROWTH[STAT_STRENGTH] = TAIL->GROWTH[STAT_STRENGTH];
    PERSON->GROWTH[STAT_MAGIC] = TAIL->GROWTH[STAT_MAGIC];
    PERSON->GROWTH[STAT_SKILL] = TAIL->GROWTH[STAT_SKILL];
    PERSON->GROWTH[STAT_SPEED] = TAIL->GROWTH[STAT_SPEED];
    PERSON->GROWTH[STAT_LUCK] = TAIL->GROWTH[STAT_LUCK];
    PERSON->GROWTH[STAT_DEFENSE] = TAIL->GROWTH[STAT_DEFENSE];
    PERSON->GROWTH[STAT_RESISTANCE] = TAIL->GROWTH[STAT_RESISTANCE];
    PERSON->GROW[STAT_HP] = TAIL->GROW[STAT_HP];
    PERSON->GROW[STAT_STRENGTH] = TAIL->GROW[STAT_STRENGTH];
    PERSON->GROW[STAT_MAGIC] = TAIL->GROW[STAT_MAGIC];
    PERSON->GROW[STAT_SKILL] = TAIL->GROW[STAT_SKILL];
    PERSON->GROW[STAT_SPEED] = TAIL->GROW[STAT_SPEED];
    PERSON->GROW[STAT_LUCK] = TAIL->GROW[STAT_LUCK];
    PERSON->GROW[STAT_DEFENSE] = TAIL->GROW[STAT_DEFENSE];
    PERSON->GROW[STAT_RESISTANCE] = TAIL->GROW[STAT_RESISTANCE];
    IdentAdd(PERSON->PID, PERSON);
    DATA = NEXT_RECORD(TAIL);
  }
}
