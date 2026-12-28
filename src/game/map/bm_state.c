#include "m2c/m2c_prelude.h"
#include "game/proto/chapter_goal.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_is_loaded.h"
#include "game/proto/map_functions_apart.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#include "game/system/proc_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/proto/map_camera.h"
#include "game/proto/map_route.h"
#include "game/proto/unit_stats.h"
#include "game/proto/file_cache.h"
#include "game/proto/tutorial_menu.h"
#include "game/event/event_flag_table.h"
#include "game/map/map_record.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/system/database_tables.h"
#include "game/system/cache_flags.h"
#include "game/unit/unit_ids.h"
#ifndef __MWERKS__
#include "game/item/item_record.h"
#endif
#include "game/battle/battle_record.h"
#include "game/unit/unit_lists.h"
#include "game/map/map_objects_list.h"
#include "game/item/convoy_items.h"
#if !defined(__MWERKS__) && defined(PORT_GAME_SDK)
PORT_C_BEGIN
void *memset(void *DST, int VALUE, PORT_SIZE_T SIZE);
PORT_C_END
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80280798(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "-";
  P[17] = "C";
  P[18] = "B";
  P[19] = "A";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
  P[23] = "Terminate";
  P[24] = "Skip";
  P[25] = "Opened";
  P[26] = "Mine";
  P[27] = "Fragile";
  P[28] = "Unused";
  P[29] = "Torch";
  P[30] = "Shooter";
  P[31] = "Unused2";
  P[32] = "Pit";
  P[33] = "Rock";
  P[34] = "Tmp";
  P[35] = "DoorOpened";
  P[36] = "RoofOpened";
  P[37] = "TBoxOpened";
  P[38] = "VillageVisited";
  P[39] = "VillageDestroyed";
  P[40] = "FalledPit";
  P[41] = "FalledRock";
  P[42] = "Animated";
  P[43] = "Hide";
}

/* tu file BMFreeMap */
#pragma push
extern ProcWord lbl_8029D7E0[];

// native pool order from the table strings of BMGetGoalKind on. the five A to E format strings and the newline have
// no user, zmap and the later strings follow them although their functions sit earlier. stripped by the linker
static void SEED_POOL(const char **P) {
  P[0] = "\203{\203X";
  P[1] = "\220\247\210\263";
  P[2] = "\221S\226\305";
  P[3] = "\226h\211q";
  P[4] = "\220\266\221\266";
  P[5] = "\227\243\222E";
  P[6] = "\223\236\222B";
  P[7] = "\203\212\220\266";
  P[8] = "\201H\201H\201H";
  P[9] = "E_MapFree";
  P[10] = "A%c|";
  P[11] = "B%c|";
  P[12] = "C%c|";
  P[13] = "D%c|";
  P[14] = "E%c|";
  P[15] = "\012";
  P[16] = "zmap/%s/";
  P[17] = "\203}\203b\203v(%s)\202\252\203\215\201[\203h\202\263\202\352\202\334\202\265\202\275\201B\012";
  P[18] = "gf_gameover";
  P[19] = "gf_complete";
  P[20] = "Startup";
  P[21] = "RegistLocationTT";
  P[22] = "TUT_DATA";
  P[23] = "%2d:[chapter%2d] [turn%3d]\012";
}

#pragma force_active on
// frees the map, when there is one: at once, or in a process that first lets the one that draws it end
void BMFreeMap(void *STATE, void *PARENT) {
  if (MapIsLoaded(STATE)) {
    if (PARENT == NULL) {
      MapViewClose();
      MapFree((Obj_8004141C *)MapGetCurrent());
    } else {
      ProcStartUnder(lbl_8029D7E0, (uptr)PARENT);
    }
  }
}
#pragma pop

/* tu file BMFreeMapEnd */
#pragma push
#pragma force_active on
// the end of that process
void BMFreeMapEnd(void) {
  MapFree((Obj_8004141C *)MapGetCurrent());
}
#pragma pop

/* tu file BMRestoreMapEvents */
#pragma push
struct Obj8037554C;

#pragma force_active on
// after a map is loaded for a save: what has changed on it since the start of the chapter comes back
void BMRestoreMapEvents(void *STATE) {
  MapCameraResetOffsets();
  MapRestoreEvents((struct Obj8037554C *)MapGetCurrent());
}
#pragma pop

/* tu file BMLoadMap */
#pragma push
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
#endif
void *ChapterGet(sptr);

#pragma force_active on
// loads a map by its name, NULL for the one of the chapter
void BMLoadMap(void *GLOBAL, char *MAP_NAME) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  char FOLDER[0x40];

#ifdef __MWERKS__
  if (MAP_NAME == 0) {
    MAP_NAME = PORT_BPTR(char, ((Tbl803754A4 *)ChapterGet(STATE->CHAPTER))->MAP);
  }
  if (MAP_NAME == 0) {
    STATE->NAME[0] = 0;
  } else {
    strcpy(STATE->NAME, MAP_NAME);
  }
#else
  if (MAP_NAME == NULL) {
    MAP_NAME = PORT_BPTR(char, port_chapter_by_id(STATE->CHAPTER)->MAP);
  }
  if (MAP_NAME == NULL) {
    STATE->NAME[0] = '\0';
  } else {
    char COPY[sizeof(STATE->NAME)];
    strcpy(COPY, MAP_NAME);
    strcpy(STATE->NAME, COPY);
  }
#endif
  sprintf(FOLDER, "zmap/%s/", MAP_NAME);
  MapSetCurrent((sptr)MapInitRecord(0));
  MapLoadFiles((Map_800416DC *)(MapGetCurrent()), FOLDER);
  MapInitSize(&lbl_802D49F8);
  MapViewOpen();
  DebugPrint("\203}\203b\203v(%s)\202\252\203\215\201[\203h\202\263\202\352\202\334\202\265\202\275\201B\012", MAP_NAME);
#ifdef FEPOR_RUNTIME
  fepor_map_loaded(MAP_NAME);
#endif
}
#pragma pop

/* tu file BMGetGoalKind */
#pragma push
/* tu file BMGetGoalKind */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// which GoalKind a goal is, from its message id (MW_ and a word), and the number in it, for turns
void BMGetGoalKind(Glb8033A708 *STATE, s32 INDEX, s8 *KIND, u8 *NUMBER) {
  s32 i;
  char *TEXT = STATE->GOALS[INDEX];

  *NUMBER = 0;
  *KIND = GOAL_ROUT;
  {
    char *WORDS[10] = { "\203{\203X", "\220\247\210\263", "\221S\226\305", "\226h\211q", "\220\266\221\266", "\227\243\222E", "\223\236\222B", "\203\212\220\266", "\201H\201H\201H", NULL };
    for (i = 0; i < 10; i++) {
      if (WORDS[i] == NULL) {
        return;
      }
      if (PORT_GET_BE32(TEXT + 3) == PORT_GET_BE32(WORDS[i])) {
        *KIND = i;
        break;
      }
    }
  }
  // rule: bytes the kind is a word of four bytes behind "MW_", a number can follow it
  if (TEXT[7] == '_') {
    TEXT += 8;
    *NUMBER = 0;
    while (*TEXT != 0) {
      *NUMBER *= 10;
      *NUMBER += *TEXT++ - '0';
    }
  }
}
#pragma pop

// event table of this tu, its name string follows the strings of the table above in the native pool
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029D7E0[8] = {0x00002003, (ProcWord)"E_MapFree", 0x0000200F, (ProcWord)&MapViewClose, 0x0000100A, 0x0000200F, (ProcWord)&BMFreeMapEnd, 0x00000000};
#pragma pop

/* tu file BMGetDefeatText */
#pragma push
#pragma force_active on
// the text of what loses the chapter, 0 or 1
char *BMGetDefeatText(Glb8033A708 *STATE, s32 INDEX) {
  return MessageGet(STATE->GOALS[INDEX + 2]);
}
#pragma pop

/* tu file BMGetGoalId */
#pragma push
#pragma force_active on
// the message id of a goal
char *BMGetGoalId(Glb8033A708 *STATE, s32 INDEX) { return STATE->GOALS[INDEX]; }
#pragma pop

/* tu file BMGetVictoryText */
#pragma push
#pragma force_active on
// the text of what wins the chapter, 0 or 1
char *BMGetVictoryText(Glb8033A708 *STATE, s32 INDEX) {
  return MessageGet(STATE->GOALS[INDEX]);
}
#pragma pop

/* tu file BMSetTerm */
#pragma push
#pragma force_active on
// sets one of the four goals
void BMSetTerm(Glb8033A708 *STATE, s32 INDEX, const char *KEY) {
  if (KEY != NULL) {
    strcpy(STATE->GOALS[INDEX], KEY);
  }
}
#pragma pop

/* tu file BMSetCursorPoint */
#pragma push
#pragma force_active on
// moves the cursor's point on the ground, with the height there
void BMSetCursorPoint(void *GLOBAL, f32 X, f32 Y) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  STATE->PLANE_X = X;
  STATE->PLANE_Y = Y;
  STATE->PLANE_Z = MapGetCursorHeight(&lbl_802D49F8, X, Y);
}
#pragma pop

/* tu file BMSetCursorOnUnit */
/* tu file BMSetCursor */
#pragma push
/* tu file BMSetCursorOnUnit */
#pragma push
#ifdef __MWERKS__
#pragma push
#pragma force_active on
// puts the cursor on a unit
void BMSetCursorOnUnit(Glb8033A708 *STATE, Unit802BB9C4 *UNIT) {
  f32 X;
  f32 Y;

  Y = UNIT->Y;
  X = UNIT->X;
  X += 0.5f;
  Y += 0.5f;
  STATE->GRID_X = X;
  STATE->GRID_Y = Y;
  STATE->PLANE_X = X;
  STATE->PLANE_Y = Y;
  STATE->PLANE_Z = MapGetCursorHeight(&lbl_802D49F8, X, Y);
  STATE->CURSOR_X = X;
  STATE->CURSOR_Y = Y;
}
#else
#pragma push
#pragma force_active on
PORT_C_ENTRY void BMSetCursorOnUnit(Glb8033A708 *STATE, const Unit802BB9C4 *UNIT) {
  BMSetCursor(STATE, UNIT->X, UNIT->Y);
}
#endif
#pragma pop
#pragma pop

static inline f32 middle_of(f32 X, f32 HALF) { return X + HALF; }

/* tu file BMSetCursor */
#pragma push
#pragma force_active on
// puts the cursor in the middle of a tile
PORT_C_ENTRY void BMSetCursor(Glb8033A708 *STATE, f32 TILE_X, f32 TILE_Y) {
  f32 Y;
  f32 X;

  Y = middle_of(TILE_Y, 0.5f);
  X = middle_of(TILE_X, 0.5f);
  STATE->GRID_X = X;
  STATE->GRID_Y = Y;
  STATE->PLANE_X = X;
  STATE->PLANE_Y = Y;
  STATE->PLANE_Z = MapGetCursorHeight(&lbl_802D49F8, X, Y);
  STATE->CURSOR_X = X;
  STATE->CURSOR_Y = Y;
}
#pragma pop
#pragma pop

/* tu file BMAddSallyGroup */
#pragma push
#include "game/map/sally_places.h"
s32 DisposGetTiles(void *GROUP, SallyPlace *PLACES);
#pragma force_active on
// adds the tiles of a group of the placement file to those where the player can deploy units
s8 BMAddSallyGroup(SallyList *LIST, void *GROUP) {
  SallyPlace PLACES[64];
  s32 COUNT = DisposGetTiles(GROUP, PLACES);
  s32 i;
  for (i = 0; i < COUNT; i++) {
    u8 X = PLACES[i].X;
    u8 Y = PLACES[i].Y;
    LIST->PLACES[LIST->COUNT].X = X;
    LIST->PLACES[LIST->COUNT].Y = Y;
    LIST->COUNT++;
  }
  return COUNT;
}
#pragma pop

/* tu file BMAddSallyPlace */
#pragma push
#pragma force_active on
// adds a tile
void BMAddSallyPlace(SallyList *LIST, u8 X, u8 Y) {
  LIST->PLACES[LIST->COUNT].X = X;
  LIST->PLACES[LIST->COUNT].Y = Y;
  LIST->COUNT++;
}
#pragma pop

/* tu file BMSetSallyGroup */
#pragma push
static inline void add_place(SallyList *LIST, u8 X, u8 Y) {
  LIST->PLACES[LIST->COUNT].X = X;
  LIST->PLACES[LIST->COUNT].Y = Y;
  LIST->COUNT++;
}

static inline void add_places(SallyList *LIST, SallyPlace *PLACES, s32 COUNT) {
  s32 i;
  for (i = 0; i < COUNT; i++) {
    add_place(LIST, PLACES[i].X, PLACES[i].Y);
  }
}

#pragma force_active on
// the tiles of a group in place of those there are
s8 BMSetSallyGroup(SallyList *LIST, void *GROUP) {
  SallyPlace PLACES[0x40];
  s32 COUNT;

  LIST->COUNT = 0;
  COUNT = DisposGetTiles(GROUP, PLACES);
  add_places(LIST, PLACES, COUNT);
  return COUNT;
}
#pragma pop

/* tu file BMSetSallyPlace */
#pragma push
#pragma force_active on
// one tile in place of those there are
void BMSetSallyPlace(SallyList *LIST, u8 X, u8 Y) {
  LIST->COUNT = 0;
  LIST->PLACES[LIST->COUNT].X = X;
  LIST->PLACES[LIST->COUNT].Y = Y;
  LIST->COUNT++;
}
#pragma pop

/* tu file BMSetArmyTanto */
#pragma push
#pragma force_active on
// sets who plays an army
PORT_C_ENTRY void BMSetArmyTanto(Glb8033A708 *STATE, u8 INDEX, u8 VALUE) {
  STATE->CONTROLLERS[INDEX] = VALUE;
}
#pragma pop

/* tu file BMSetTanto */
#pragma push
#pragma force_active on
// who plays each army, 1 the player and 2 the game
void BMSetTanto(void *GLOBAL, s8 PLAYER, s8 ENEMY, s8 THIRD, s8 BROTHER) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  STATE->CONTROLLERS[0] = PLAYER;
  STATE->CONTROLLERS[1] = ENEMY;
  STATE->CONTROLLERS[2] = THIRD;
  STATE->CONTROLLERS[3] = BROTHER;
}
#pragma pop

/* tu file BMSetMoney */
#pragma push
#define MOST_MONEY 9999999

#pragma force_active on
// sets the money and counts what came in or went out for the report after the chapter
void BMSetMoney(void *GLOBAL, s32 MONEY) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  s32 BEFORE;
  s32 CHANGE;
  s32 NOW;

  NOW = MONEY;
  BEFORE = STATE->GOLD;
  CHANGE = NOW - BEFORE;
  if (CHANGE < 0) {
    STATE->REPO_LOSS = STATE->REPO_LOSS + (BEFORE - NOW);
  } else {
    STATE->REPO_PROFIT = STATE->REPO_PROFIT + CHANGE;
  }
  if (NOW > MOST_MONEY) {
    NOW = MOST_MONEY;
  }
  STATE->GOLD = NOW;
}
#pragma pop

/* tu file BMSetChapter */
#pragma push
#pragma force_active on
// goes to another chapter and keeps which one it was before
void BMSetChapter(void *GLOBAL, u8 CHAPTER) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  u8 BEFORE;

  BEFORE = STATE->CHAPTER;
  if (BEFORE != CHAPTER) {
    STATE->LAST_CHAPTER = BEFORE;
    STATE->CHAPTER = CHAPTER;
  }
}
#pragma pop

/* tu file BMGetWorth */
#pragma push
u16 ItemGetWorth(const ItemSlot *SLOT);

#pragma force_active on
// what the army is worth: its money and half the price of every item, for the debug menu
s32 BMGetWorth(Glb8033A708 *STATE) {
  Unit802BB9C4 *NEXT;
  s32 TOTAL = STATE->GOLD;
  {
    Unit802BB9C4 *UNIT;
    s32 i;
    for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT) {
      NEXT = UNIT->NEXT;
      for (i = 0; i < 8; i++) {
        ItemSlot *ITEM = UnitGetItemChecked(UNIT, i);
        if (ITEM->ITEM) {
          TOTAL += ItemGetWorth(ITEM) >> 1;
        }
      }
    }
  }
  {
    Unit802BB9C4 *UNIT;
    s32 i;
    for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT) {
      NEXT = UNIT->NEXT;
      for (i = 0; i < 8; i++) {
        ItemSlot *ITEM = UnitGetItemChecked(UNIT, i);
        if (ITEM->ITEM) {
          TOTAL += ItemGetWorth(ITEM) >> 1;
        }
      }
    }
  }
  return TOTAL;
}
#pragma pop

/* tu file BMNextPhase */
#pragma push
#pragma force_active on
// the next phase: the player, the brother army, the enemy, the third army, then the next turn
void BMNextPhase(void *GLOBAL) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  u8 PHASE;

  PHASE = STATE->PHASE;
  switch ((s32)PHASE) {
  case FACTION_PLAYER:
    STATE->PHASE = FACTION_BROTHER;
    return;
  case FACTION_BROTHER:
    STATE->PHASE = FACTION_ENEMY;
    return;
  case FACTION_ENEMY:
    STATE->PHASE = FACTION_THIRD;
    return;
  case FACTION_THIRD:
    STATE->PHASE = FACTION_PLAYER;
    STATE->TURN = (s16)(STATE->TURN + 1);
    return;
  }
}
#pragma pop

/* tu file BMClearWins */
#pragma push
static inline Unit802BB9C4 *unit_at(u8 INDEX) {
  if (INDEX != 0) {
    return &lbl_802BB9C4[INDEX - 1];
  }
  return NULL;
}

#pragma force_active on
// for a new chapter: nobody has won a battle in it, and nobody fell
void BMClearWins(Glb8033A708 *STATE) {
  u8 WANTED[8];
  s32 i;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_PLAYER_ARMY, WANTED);
  for (i = 1; i < 160; i++) {
    UNIT = unit_at(i);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
      UNIT->F228.CHAPTER_KILLS = 0;
    }
  }
  {
    Unit802BB9C4 *NEXT;
    Unit802BB9C4 *DEAD = lbl_802D4744[FACTION_DEAD].first;
    while (DEAD != NULL) {
      NEXT = DEAD->NEXT;
      DEAD->FLAGS &= ~UNIT_FELL;
      DEAD = NEXT;
    }
  }
}
#pragma pop

/* tu file BMInitLesson */
#pragma push
void EventFlagsLeaveChapter(void *FLAGS);
void EventFlagClear(EventFlagTable *FLAGS, const char *NAME);
#ifdef __MWERKS__
void BattleClear(void *BATTLE);
#else
PORT_C_ENTRY void BattleClear(Battle8033AEAC *BATTLE);
#endif
void UnitsInitialize(void);
void ConvoyClear(void *SLOTS);
void ForgeRecordsClear(void *FORGED);
void MapObjectsClear(EvList80335B58 *LIST);

#include "game/item/forge_records.h"

#pragma force_active on
// clears the game for a lesson: chapter 0, 1000 gold, 1000 bonus experience, no units and nothing in the convoy
void BMInitLesson(u8 *GLOBAL) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  s32 CHANGE;

  STATE->CHAPTER = 0;
  STATE->TURN = 1;
  STATE->PHASE = 0;
  STATE->F50 = 0;
  STATE->CONTROLLERS[0] = 1;
  STATE->CONTROLLERS[1] = 2;
  STATE->CONTROLLERS[2] = 2;
  STATE->CONTROLLERS[3] = 2;
  STATE->GOALS[0][0] = 0;
  STATE->GOALS[1][0] = 0;
  STATE->GOALS[2][0] = 0;
  STATE->GOALS[3][0] = 0;
  ArmyOrderInit(STATE->PLAYER_ORDER, FACTION_PLAYER);
  ArmyOrderInit(STATE->BROTHER_ORDER, FACTION_BROTHER);
  CHANGE = 1000 - STATE->GOLD;
  if (CHANGE < 0) {
    STATE->REPO_LOSS += STATE->GOLD - 1000;
  } else {
    STATE->REPO_PROFIT += CHANGE;
  }
  STATE->GOLD = 1000;
  STATE->BEXP = 1000;
  EventFlagsLeaveChapter(&STATE->EVENT_FLAGS);
  EventFlagClear(&STATE->EVENT_FLAGS, "gf_gameover");
  EventFlagClear(&STATE->EVENT_FLAGS, "gf_complete");
  BattleClear(&lbl_8033AEAC);
  UnitsInitialize();
  ConvoyClear(CONVOY_ITEMS);
  ForgeRecordsClear(FORGE_RECORDS_TABLE);
  MapObjectsClear(&MAP_OBJECTS);
}
#pragma pop

/* tu file BMStartChapterClock */
#pragma push
#pragma force_active on
// for the start of a chapter: no time in it yet, and its units aren't on the map
void BMStartChapterClock(void *STATE) {
  ((Glb8033A708 *)STATE)->F60 = 0;
  lbl_8033A708.DEPLOYED = 0;
  lbl_8033A708.F51 = 0;
}
#pragma pop

/* tu file BMNewGame */
#pragma push
#ifdef __MWERKS__
void SettingsReset(Glb8033A708Settings *SETTINGS);
#else
#include "game/proto/system_functions.h"
#endif
void *ModuleLoad(const char *KEY);

PORT_BE32(u32) *IdentFind2(void *NAME);
void SkillSetAdd(u32 *SKILLS, u8 SKILL);

void ModuleRelease(void *MODULE);
void EventFlagsNewGame(EventFlagTable *FLAGS);

// a row of TUT_DATA: a lesson of the guide, and for each difficulty whether it is listed from the start (2) and counts as read (1)
typedef struct TutDataEntry {
  u8 ID;
  u8 PAD1[4];
  u8 FLAGS[0x13];
} TutDataEntry;

#pragma use_lmw_stmw on
#pragma force_active on
// the state of a new game, chapter 1
void BMNewGame(Glb8033A708 *STATE, u8 SLOT, u8 DIFFICULTY, s32 FIXED_GROWTH, u8 PLAYTHROUGH) {
  TutDataEntry *ENTRIES;
  sptr FILE_LOADED;
  u32 COUNT;
  u32 i;
  PORT_BE32(u32) *TABLE;
  u32 j;

  STATE->VARS[0] = 0;
  STATE->VARS[1] = 0;
  STATE->VARS[2] = 0;
  STATE->VARS[3] = 0;
  STATE->VARS[4] = 0;
  STATE->VARS[5] = 0;
  STATE->VARS[6] = 0;
  STATE->VARS[7] = 0;
  STATE->CHAPTER = 1;
  STATE->SAVE_PLACE = 4;
  STATE->GOLD = 0;
  STATE->BEXP = 0;
  STATE->F51 = 0;
  STATE->DEPLOYED = 0;
  STATE->PLAYTHROUGH = PLAYTHROUGH;
  STATE->TIME = 0;
  STATE->GAME_ID = SLOT;
  SettingsReset(&STATE->SETTINGS);
  STATE->DIFFICULTY = DIFFICULTY;
  STATE->OPT.F.FIXED_GROWTH = FIXED_GROWTH;
  STATE->LESSONS_LISTED[3] = 0;
  STATE->LESSONS_LISTED[2] = 0;
  STATE->LESSONS_LISTED[1] = 0;
  STATE->LESSONS_LISTED[0] = 0;
  STATE->LESSONS_READ_WORDS[3] = 0;
  STATE->LESSONS_READ_WORDS[2] = 0;
  STATE->LESSONS_READ_WORDS[1] = 0;
  STATE->LESSONS_READ_WORDS[0] = 0;
  FILE_LOADED = (sptr)ModuleLoad(TutorialGetTextPath());
  TABLE = IdentFind2(((u8 *)"TUT_DATA"));
  COUNT = PORT_RD32(u32, *TABLE);
  ENTRIES = (TutDataEntry *)(TABLE + 1);
  for (i = 0; i < COUNT; i++) {
    if (ENTRIES[i].FLAGS[DIFFICULTY] & 2) {
      SkillSetAdd(STATE->LESSONS_LISTED, ENTRIES[i].ID);
    }
    if (ENTRIES[i].FLAGS[DIFFICULTY] & 1) {
      SkillSetAdd(STATE->LESSONS_READ_WORDS, ENTRIES[i].ID);
    }
  }
  CacheAddFlags(TutorialGetTextPath(), CACHE_FREE_AT_ONCE);
  ModuleRelease((void *)FILE_LOADED);
  EventFlagsNewGame(&STATE->EVENT_FLAGS);
  BattleClear(&lbl_8033AEAC);
  UnitsInitialize();
  MapObjectsClear(&MAP_OBJECTS);
  ConvoyClear(CONVOY_ITEMS);
  ForgeRecordsClear(FORGE_RECORDS_TABLE);
  for (j = 0; j < 40; j++) {
    STATE->LOG[j].CHAPTER = 0;
    STATE->LOG[j].KIND = 0;
    STATE->LOG[j].TURN = 0;
    STATE->LOG[j].TIME = 0;
  }
}
#pragma pop

/* tu file BMHasOrders */
#pragma push
#pragma force_active on
// whether ike can give orders to the army, which he can from chapter 9 on
s32 BMHasOrders(void *GLOBAL) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  u8 CHAPTER = STATE->CHAPTER;
  s32 IS_OPEN = 0;
  if (CHAPTER >= 9 || CHAPTER == 0) {
    IS_OPEN = 1;
  }
  return IS_OPEN;
}
#pragma pop

/* tu file BMHasConvoy */
#pragma push
#pragma force_active on
// whether there is a convoy, from chapter 9 on
s32 BMHasConvoy(void *GLOBAL) {
  Glb8033A708 *STATE = (Glb8033A708 *)GLOBAL;
  u8 CHAPTER = STATE->CHAPTER;
  s32 IS_OPEN = 0;
  if (CHAPTER >= 9 || CHAPTER == 0) {
    IS_OPEN = 1;
  }
  return IS_OPEN;
}
#pragma pop

/* tu file BMGetChapterData */
#pragma push
#pragma force_active on
// the record of the chapter
#ifdef __MWERKS__
u8 *BMGetChapterData(void *STATE) {
  return ChapterGet(((const Glb8033A708 *)STATE)->CHAPTER);
}
#else
PORT_C_ENTRY Tbl803754A4 *BMGetChapterData(const Glb8033A708 *STATE) {
  return port_chapter_by_id(STATE->CHAPTER);
}
#endif
#pragma pop

/* tu file BMInitChapter */
#pragma push
s32 VmFindFunction(char *NAME);
s32 VmCallFound(void);

PORT_LAYOUT(GoalsLayout, PORT_OFFSET(Glb8033A708, GOALS) == 0x20 &&
  sizeof(((Glb8033A708 *)0)->GOALS) == 0x30)

// the first turn, and the goals the chapter names
static inline void reset_turn_and_goals(void) {
  s32 i;
  char *GOAL;

  i = 0;
  lbl_8033A708.PHASE = i;
  lbl_8033A708.TURN = 1;
  lbl_8033A708.F50 = i;
  lbl_8033A708.F56 = i;
  lbl_8033A708.CONTROLLERS[0] = 1;
  lbl_8033A708.CONTROLLERS[1] = 2;
  lbl_8033A708.CONTROLLERS[2] = 2;
  lbl_8033A708.CONTROLLERS[3] = 2;
  lbl_8033A708.GOALS[0][0] = i;
  lbl_8033A708.GOALS[1][0] = i;
  lbl_8033A708.GOALS[2][0] = i;
  lbl_8033A708.GOALS[3][0] = i;
  for (; i < 4; i++) {
    GOAL = ChapterGoal(ChapterGet(lbl_8033A708.CHAPTER), i);
    if (GOAL != NULL) {
      strcpy(lbl_8033A708.GOALS[i], GOAL);
    }
  }
}

#pragma force_active on
// the start of a chapter: turn, goals and orders are new, and the chapter's script gets to run its function "Startup"
void BMInitChapter(void) {
  void *FLAGS;

  reset_turn_and_goals();
  ArmyOrderInit(lbl_8033A708.PLAYER_ORDER, FACTION_PLAYER);
  ArmyOrderInit(lbl_8033A708.BROTHER_ORDER, FACTION_BROTHER);
  FLAGS = lbl_8033A708.FB4;
  EventFlagsLeaveChapter(FLAGS);
  EventFlagClear(FLAGS, "gf_gameover");
  EventFlagClear(FLAGS, "gf_complete");
  MapObjectsClear(&MAP_OBJECTS);
  VmFindFunction("Startup");
  VmCallFound();
  VmFindFunction("RegistLocationTT");
  VmCallFound();
}
#pragma pop

/* tu file BMIsFixedGrowth */
#pragma push
#pragma force_active on
// whether the game was started with fixed growth, "Fraction" in the debug menu: a level up then isn't random
s32 BMIsFixedGrowth(void) {
  return lbl_8033A708.OPT.F.FIXED_GROWTH != 0;
}
#pragma pop

/* tu file BMLogAdd */
#pragma push
#define LOG_ROWS 40

// the first row that is empty, which is how many there are. a full log answers -1
static inline s32 first_empty(Glb8033A708Log *LOG) {
  s32 i;
  for (i = 0; i < LOG_ROWS; i++) {
    if (LOG[i].TURN == 0) return i;
  }
  return -1;
}

#ifdef __MWERKS__
#pragma force_active on
// writes down that a chapter is over, with its turns and the time played so far
void BMLogAdd(Glb8033A708Log *LOG, s8 KIND) {
  s32 i;

  i = first_empty(LOG);
  LOG[i].CHAPTER = lbl_8033A708.CHAPTER;
  LOG[i].KIND = KIND;
  LOG[i].TURN = lbl_8033A708.TURN;
  LOG[i].TIME = lbl_8033A708.TIME / (*(u32 *)0x800000F8 / 4);
}
#else
#pragma force_active on
PORT_C_ENTRY void BMLogAdd(Glb8033A708Log *LOG, s8 KIND) {
  for (s32 i = 0; i < 0x28; ++i) {
    if (LOG[i].TURN == 0) {
      LOG[i].CHAPTER = lbl_8033A708.CHAPTER;
      LOG[i].KIND = KIND;
      LOG[i].TURN = lbl_8033A708.TURN;
#ifdef PORT_AURORA
      LOG[i].TIME = OSTicksToSeconds(lbl_8033A708.TIME);
#else
      LOG[i].TIME = lbl_8033A708.TIME / (162000000 / 4);
#endif
      return;
    }
  }
}
#endif
#pragma pop

/* tu file BMLogGet */
#pragma push
#pragma force_active on
// a row of the log
void BMLogGet(Glb8033A708Log *LOG, s32 ROW, u8 *CHAPTER, u16 *TURN, u32 *TIME) {
  *CHAPTER = LOG[ROW].CHAPTER;
  *TURN = LOG[ROW].TURN;
  *TIME = LOG[ROW].TIME;
}
#pragma pop

/* tu file BMLogCount */
#pragma push
#pragma force_active on
// how many rows the log has
s32 BMLogCount(Glb8033A708Log *LOG) {
  s32 i;

  for (i = 0; i < LOG_ROWS; i++) {
    if (LOG[i].TURN == 0) {
      return i;
    }
  }
  return -1;
}
#pragma pop

/* tu file BMLogPrint */
#pragma push
#pragma opt_loop_invariants off

#pragma force_active on
// prints the log
void BMLogPrint(Glb8033A708Log *LOG) {
  s32 i;

  if (first_empty(LOG) != 0) {
    for (i = 0; i < LOG_ROWS; i++) {
      if (LOG[i].TURN == 0) {
        break;
      }
      DebugPrint("%2d:[chapter%2d] [turn%3d]\012", i, LOG[i].CHAPTER, LOG[i].TURN);
    }
  }
}
#pragma pop
