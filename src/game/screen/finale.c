#include "m2c/m2c_prelude.h"
#pragma push
#pragma cplusplus on
// its rows are copied by member only as a c++ struct
#include "game/screen/chapter_records_work.h"
#pragma pop
#include "game/system/ease_types.h"
#include "game/gfx/flat_draw.h"
#include "game/save/system_record.h"
#include "game/screen/staff_roll_work.h"
#include "game/screen/unit_records_work.h"
#include "game/screen/finale_script.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/map/game_state.h"
#include "game/event/rect_record.h"
#include "game/debug/debug_settings.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gfx/display_flags.h"
#include "game/model/node.h"
#include "game/gfx/texture_palette.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/port_wide.h"
#include "game/tex_obj.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/vec3.h"
#include "game/proto/text_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/module_release.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/unit_functions.h"
#include "game/proto/class_get_name.h"
#include "game/proto/screen_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/army.h"
#include "game/proto/bmap_main.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/GActor.h"
#include "game/proto/GAnim.h"
#include "game/proto/texture_image.h"
#include "game/proto/event_runner.h"
#include "game/proto/arena.h"
#include "game/proto/rect.h"
#include "game/proto/bm_state.h"
#include "game/proto/finale.h"
PORT_C_BEGIN
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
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
  P[23] = "StaffRollProc";
  P[24] = "WarRecordProc";
  P[25] = "ending/ind_war_rec.tpl";
  P[26] = "ending/ind_war_rec_en.tpl";
  P[27] = "ending/ind_war_rec_de.tpl";
  P[28] = "ending/ind_war_rec_fr.tpl";
  P[29] = "ending/ind_war_rec_es.tpl";
  P[30] = "ending/ind_war_rec_it.tpl";
  P[31] = "IndividualWarRecordProc";
  P[32] = "ending/RectFinale.bin";
  P[33] = "ending/RectFinale_en.bin";
  P[34] = "ending/RectFinale_de.bin";
  P[35] = "ending/RectFinale_fr.bin";
  P[36] = "ending/RectFinale_es.bin";
  P[37] = "ending/RectFinale_it.bin";
  P[38] = "mess/ending.m";
  P[39] = "mess/d_ending.m";
  P[40] = "mess/f_ending.m";
  P[41] = "mess/s_ending.m";
  P[42] = "mess/i_ending.m";
  P[43] = "Finale";
  P[44] = "zmap/common.cmp";
  P[45] = "Ending";
  P[46] = "ENDING_MEM";
  P[47] = "ENDING_FILE";
  P[48] = "Scripts/ending.cmb";
  P[49] = "GrandFinale";
  P[50] = "RID_END_RANK00";
  P[51] = "RID_END_%s";
  P[52] = "RID_END_RANK%02d";
  P[53] = "RID_END_IWR_BG";
  P[54] = "RID_END_IWR";
  P[55] = "%s %2d";
  P[56] = "MED_REC_LV";
  P[57] = "%4d %s";
  P[58] = "MED_REC_WIN";
  P[59] = "MED_DIED_CHAP\077\077";
  P[60] = "MED_DIED_CHAP%02d";
  P[61] = "%s %d  %d %s";
  P[62] = "RID_END_WR_BG";
  P[63] = "RID_END_WR";
  P[64] = "MED_CHAP00_TAG";
  P[65] = "MED_CHAP00_TITLE";
  P[66] = "MED_CHAP%02d_TAG";
  P[67] = "MED_CHAP%02d_TITLE";
  P[68] = "%2d";
  P[69] = "%s";
  P[70] = "MED_REC_TURN";
  P[71] = "%02d:%02d:%02d";
  P[72] = "MED_STAFFROLL_LINES";
  P[73] = "MED_STAFFROLL_L000_\077";
  P[74] = "MED_STAFFROLL_L%03d_L";
  P[75] = "MED_STAFFROLL_L%03d_C";
  P[76] = "MED_STAFFROLL_L%03d_R";
  P[77] = "#F04%s";
  P[78] = "vector::insert length error\012";
  P[79] = "Memory allocation failure";
  P[80] = "vector::reserve length error\012";
}

// the end of the game. the script "Finale" runs the events "GrandFinale" and "Ending" of Scripts/ending.cmb, and the second one starts
// the three processes here: what each unit has done, the table of the chapters and the credits

#ifdef PORT_GAME_SDK
u16 GXGetTexObjHeight(void *TEXTURE);
u16 GXGetTexObjWidth(void *TEXTURE);
void PSMTXConcat(Mtx A, Mtx B, Mtx RESULT);
void PSMTXRotRad(Mtx MATRIX, s8 AXIS, f32 ANGLE);
void PSMTXScaleApply(Mtx SOURCE, Mtx RESULT, f32 X, f32 Y, f32 Z);
void PSMTXTransApply(Mtx SOURCE, Mtx RESULT, f32 X, f32 Y, f32 Z);
int atoi(const char *TEXT);
void *memset(void *TARGET, s32 VALUE, u32 SIZE);
f64 pow(f64 BASE, f64 EXPONENT);
int sprintf(char *TEXT, const char *FORMAT, ...);
#endif

#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *OBJECT);
f32 RectGet(struct T_80109490 *RECT, u8 FIELD);
void RectSetCurve(struct T_80109490 *RECT, s32 FIELD, s32 MODE, f32 FROM, f32 TO, f32 TICKS);
#endif

// sets NAME to a string that sprintf writes over. the original writes into the literal itself, a host needs a buffer for that
#ifdef __MWERKS__
#define WRITTEN_TEXT(NAME, TEXT) NAME = TEXT;
#else
#define WRITTEN_TEXT(NAME, TEXT) { static char BUFFER[] = TEXT; NAME = BUFFER; }
#endif

// queues a function that draws by itself
#ifdef __MWERKS__
#define DRAW_WITH(FUNCTION, ADDRESS, ARGUMENT) Gfx2DSetCall((sptr)FUNCTION, ARGUMENT)
#else
#define DRAW_WITH(FUNCTION, ADDRESS, ARGUMENT) port_gfx2d_draw_action(port_gfx2d_##ADDRESS, ARGUMENT)
#endif

#define SCREEN_HEIGHT 448.0f
// the title over a list, and a row of the three lists
#define TITLE_HEIGHT 96.0f
#define UNIT_HEIGHT 80
#define CHAPTER_HEIGHT 64
#define CREDIT_HEIGHT 48

// for the figures: drawn as usual, but without light
#define FIGURE_FLAGS (NODE_DEPTH_WRITTEN | NODE_NO_CALLBACKS | NODE_WRITES_ALPHA | NODE_UNLIT)

// the labels of "IndividualWarRecordProc"
enum {
  UNITS_NEXT_RANK = 1,
  UNITS_WAIT = 2,
  UNITS_END = 3
};

// the label of the other two at their end
#define RECORD_END 1

void FinaleUnload(void);
void FinaleRunEnding(Proc802B0BB8 *PROC);
void FinaleLoad(void);
void FinaleFreeMap(void);
void FinaleRunGrandFinale(Proc802B0BB8 *PROC);
void FinaleLoadMap(void);
void UnitRecordsClose(IndividualWarRecordProc *PROC);
void UnitRecordsOpen(IndividualWarRecordProc *PROC);
u8 UnitRecordLess(WarRecordUnit *FIRST, WarRecordUnit *SECOND);
void UnitRecordsDrawList(IndividualWarRecordProc *PROC);
void UnitRecordsClearDepth(void);
void UnitRecordsScroll(IndividualWarRecordProc *PROC);
void UnitRecordsDrawBest(IndividualWarRecordProc *PROC);
void UnitRecordsShowRank(IndividualWarRecordProc *PROC);
void UnitRecordsHideRank(IndividualWarRecordProc *PROC);
void UnitRecordsNextRank(IndividualWarRecordProc *PROC);
void UnitRecordsWait(Proc802B0BB8 *PROC);
WarRecordProc *ChapterRecordsNew(Proc802B0BB8 *PARENT);
void ChapterRecordsClose(WarRecordProc *PROC);
void ChapterRecordsOpen(WarRecordProc *PROC);
void ChapterRecordsDraw(WarRecordProc *PROC);
void ChapterRecordsScroll(WarRecordProc *PROC);
void StaffRollClose(void);
void StaffRollOpen(StaffRollProc *PROC);
void StaffRollDraw(StaffRollProc *PROC);
void StaffRollScroll(StaffRollProc *PROC);
void UnitRecordListSort(IndividualWarRecordList *LIST, WarRecordLess LESS);
void ChapterRecordInsert(WarRecordVector *ROWS, WarRecordSegment *POSITION, u32 COUNT, const WarRecordSegment *ROW);
void ChapterRecordReserve(WarRecordVector *ROWS, u32 COUNT);
void UnitRecordListErase(WarRecordPlace *AFTER, IndividualWarRecordList *LIST, WarRecordPlace FIRST, WarRecordPlace LAST);
void UnitRecordListInsert(WarRecordPlace *ADDED, IndividualWarRecordList *LIST, WarRecordPlace *POSITION, Unit802BB9C4 *const *UNIT);

#pragma force_active on

PORT_SECTION(".data") ProcWord STAFF_ROLL_SCRIPT[14] = {
  0x00002003, (ProcWord)"StaffRollProc",
  0x00002004, (ProcWord)&StaffRollClose,
  0x0000100A,
  0x00001001,
  0x0000200F, (ProcWord)&StaffRollOpen,
  0x00002005, (ProcWord)&StaffRollDraw,
  0x0000201A, (ProcWord)&StaffRollScroll,
  // RECORD_END
  0x00011001,
  0x00000000
};

PORT_SECTION(".data") ProcWord CHAPTER_RECORDS_SCRIPT[19] = {
  0x00002003, (ProcWord)"WarRecordProc",
  0x00002004, (ProcWord)&ChapterRecordsClose,
  0x0000100A,
  0x00001001,
  0x00022102, 0x000003E8,
  0x0000200F, (ProcWord)&ChapterRecordsOpen,
  0x00002005, (ProcWord)&ChapterRecordsDraw,
  0x0000201A, (ProcWord)&ChapterRecordsScroll,
  0x00032102, 0x000003E8,
  0x00001104,
  // RECORD_END
  0x00011001,
  0x00000000
};

// the pictures of the list of units, by the language
PORT_SECTION(".data") char *UNIT_RECORD_PICTURES[7] = {
  "ending/ind_war_rec.tpl", "ending/ind_war_rec_en.tpl", "ending/ind_war_rec_de.tpl", "ending/ind_war_rec_fr.tpl",
  "ending/ind_war_rec_es.tpl", "ending/ind_war_rec_it.tpl", "ending/ind_war_rec_en.tpl"
};

// first the list of all units, then the five best from the fifth to the first, until a button is pressed
PORT_SECTION(".data") ProcWord UNIT_RECORDS_SCRIPT[34] = {
  0x00002003, (ProcWord)"IndividualWarRecordProc",
  0x00002004, (ProcWord)&UnitRecordsClose,
  0x0000100A,
  0x00022102, 0x000003E8,
  0x00001001,
  0x0000200F, (ProcWord)&UnitRecordsOpen,
  0x00002005, (ProcWord)&UnitRecordsDrawList,
  0x0000201A, (ProcWord)&UnitRecordsScroll,
  0x00002005, (ProcWord)&UnitRecordsDrawBest,
  // UNITS_NEXT_RANK
  0x00011001,
  0x0000200F, (ProcWord)&UnitRecordsShowRank,
  0x0000100B,
  0x0000200F, (ProcWord)&UnitRecordsHideRank,
  0x0000100B,
  0x0000200F, (ProcWord)&UnitRecordsNextRank,
  0x0001100C,
  // UNITS_WAIT
  0x00021001,
  0x0000201A, (ProcWord)&UnitRecordsWait,
  0x00032102, 0x000003E8,
  0x00001104,
  // UNITS_END
  0x00031001,
  0x00000000
};

// the pictures and the messages of the end, by the language
PORT_SECTION(".data") char *FINALE_PICTURES[7] = {
  "ending/RectFinale.bin", "ending/RectFinale_en.bin", "ending/RectFinale_de.bin", "ending/RectFinale_fr.bin",
  "ending/RectFinale_es.bin", "ending/RectFinale_it.bin", "ending/RectFinale_en.bin"
};

PORT_SECTION(".data") char *FINALE_MESSAGES[7] = {
  "mess/ending.m", "mess/ending.m", "mess/d_ending.m", "mess/f_ending.m",
  "mess/s_ending.m", "mess/i_ending.m", "mess/ending.m"
};

PORT_SECTION(".data") ProcWord FINALE_SCRIPT[16] = {
  0x00002003, (ProcWord)"Finale",
  0x54911001,
  0x0000200F, (ProcWord)&FinaleLoadMap,
  0x0000200F, (ProcWord)&FinaleRunGrandFinale,
  0x0000200F, (ProcWord)&FinaleFreeMap,
  0x0000200F, (ProcWord)&FinaleLoad,
  0x0000200F, (ProcWord)&FinaleRunEnding,
  0x0000200F, (ProcWord)&FinaleUnload,
  0x00000000
};

extern Hdr80375060 *FINALE_PICTURE_MODULE;
extern Hdr80375060 *FINALE_MESSAGE_MODULE;

// gives back everything the end has loaded, and its two heaps
void FinaleUnload(void) {
  UnitDrawingFree();
  CacheReleasePath("zmap/common.cmp");
  if (FINALE_PICTURE_MODULE != NULL) {
    ModuleRelease(FINALE_PICTURE_MODULE);
    FINALE_PICTURE_MODULE = NULL;
  }
  if (FINALE_MESSAGE_MODULE != NULL) {
    ModuleRelease(FINALE_MESSAGE_MODULE);
    FINALE_MESSAGE_MODULE = NULL;
  }
  vm_CmFreeScript();
  CacheSweep();
  ArenaDestroyLowHeap();
  ArenaDestroyLowHeap();
}

void FinaleRunEnding(Proc802B0BB8 *PROC) {
  EventRunFunction((void *)"Ending", PROC);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
// a heap for what the end keeps in memory and one for its files, then its script, pictures and messages
void FinaleLoad(void) {
  Sys8033BFB8 *SYSTEM;

  ArenaCreateLowHeap("ENDING_MEM", 0x180000);
  ArenaCreateLowHeap("ENDING_FILE", ArenaGetFreeSize());
  ArenaUseHeapByName("ENDING_MEM");
  vm_CmLoadScript("Scripts/ending.cmb");
  SYSTEM = &SYSTEM_RECORD;
  FINALE_PICTURE_MODULE = (Hdr80375060 *)ModuleLoad(FINALE_PICTURES[(u8)SYSTEM->lang]);
  FINALE_MESSAGE_MODULE = (Hdr80375060 *)ModuleLoad(FINALE_MESSAGES[(u8)SYSTEM->lang]);
  UnitDrawingInit(CacheLoad("zmap/common.cmp"));
  lbl_803759D0 = 0;
}
#pragma pop

void FinaleFreeMap(void) {
  BMapFreeFiles();
}

void FinaleRunGrandFinale(Proc802B0BB8 *PROC) {
  EventRunFunction((void *)"GrandFinale", PROC);
}

// the great finale plays on the map of the last chapter
void FinaleLoadMap(void) {
  BMSetChapter(&lbl_8033A708, 31);
  BMapLoadFiles();
}

// starts the list of what each unit has done. TICKS is how long a screen of it takes
void UnitRecordsStart(s32 TICKS, void *PARENT) {
  IndividualWarRecordProc *PROC = PROC_VIEW_OF(IndividualWarRecordProc, ProcStartBlocking(UNIT_RECORDS_SCRIPT, (Proc802B0BB8 *)PARENT));

  if (PROC != NULL) {
    UnitRecordListInit(&PROC->W.LIST);
    PROC->W.SCROLL = SCREEN_HEIGHT;
    PROC->W.WINDOW = NULL;
    PROC->W.TEXTURE = NULL;
    PROC->W.RANK = WAR_RECORD_RANKS;
  }
  PROC->W.TICKS = TICKS;
}

// two records go by value, for which the original passes the address of its own
#ifdef __MWERKS__
#define ERASE_ROWS(AFTER, LIST, FIRST, LAST) \
  (*(void (*)(WarRecordPlace *, IndividualWarRecordList *, WarRecordPlace *, WarRecordPlace *))&UnitRecordListErase)(AFTER, LIST, &FIRST, &LAST)
#else
#define ERASE_ROWS(AFTER, LIST, FIRST, LAST) UnitRecordListErase(AFTER, LIST, FIRST, LAST)
#endif

static inline void erase_all(IndividualWarRecordList *LIST) {
  WarRecordPlace AFTER;
  WarRecordPlace FIRST;
  WarRecordPlace LAST;
  WarRecordNode *END = war_record_end(LIST);

  LAST.NODE = END;
  FIRST.NODE = END->NEXT;
  ERASE_ROWS(&AFTER, LIST, FIRST, LAST);
}

void UnitRecordsClose(IndividualWarRecordProc *PROC) {
  if (PROC->W.TEXTURE != NULL) {
    TexturesReleaseSlot(&PROC->W.TEXTURE);
  }
  // the destructor of a list has two more inside, and each asks for its object
  if (PROC != NULL && &PROC->W.LIST != NULL && &PROC->W.LIST != NULL && &PROC->W.LIST != NULL) {
    erase_all(&PROC->W.LIST);
  }
}

static inline void make_actor(WarRecordUnit *ROW) {
  if (ROW->ACTOR != NULL) {
    ActorDelete(ROW->ACTOR);
  }
  ROW->ACTOR = GActorCreate();
}

static inline Unit802BB9C4 *unit_by_number(u8 NUMBER) {
  return NUMBER != 0 ? &lbl_802BB9C4[NUMBER - 1] : NULL;
}

static inline s32 scale(f32 FACTOR, s32 VALUE) {
  return FACTOR * VALUE;
}

#pragma push
#pragma use_lmw_stmw on
#pragma opt_lifetimes off
// makes the list of everybody who was in the army, the fallen first and the best last, and loads the pictures
void UnitRecordsOpen(IndividualWarRecordProc *PROC) {
  u8 FACTIONS[8];
  char NAME[0x20];
  WarRecordPlace POSITION;
  WarRecordPlace ADDED;
  WarRecordUnit ROW;
  WarRecordNode *END;
  Unit802BB9C4 *UNIT;
  s32 i;
  WarRecordNode *NODE;
  char *RANK;

  FactionMaskSet(1, 0, 0, 0, 0, 1, 1, 0, FACTIONS);
  for (i = 1, END = war_record_end(&PROC->W.LIST); i <= 0x9F; i++) {
    UNIT = unit_by_number(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      ROW.UNIT = UNIT;
      ROW.ACTOR = NULL;
      make_actor(&ROW);
      ROW.ACTOR->parent = (GNode *)&UNIT->SPR;
      ROW.ACTOR->flags |= FIGURE_FLAGS;
      ROW.ACTOR->ANIMATION = AnimLoad(UnitGetAnimPath(UNIT, 0));
      ActorPrepare(ROW.ACTOR);
      POSITION.NODE = END;
      UnitRecordListInsert(&ADDED, &PROC->W.LIST, &POSITION, &ROW.UNIT);
      if (ROW.ACTOR != NULL) {
        ActorDelete(ROW.ACTOR);
      }
    }
  }
  UnitRecordListSort(&PROC->W.LIST, UnitRecordLess);
  WRITTEN_TEXT(RANK, "RID_END_RANK00")
  NODE = END->PREV;
  NODE = NODE->PREV;
  NODE = NODE->PREV;
  NODE = NODE->PREV;
  NODE = NODE->PREV;
  for (; NODE != END; NODE = NODE->NEXT) {
    sprintf(NAME, "RID_END_%s", IdGetName(&NODE->VALUE.UNIT->PERSON->PID));
    sprintf(RANK, "RID_END_RANK%02d", PROC->W.RANK);
    vm_RectPreLoad(NAME);
    vm_RectPreLoad(RANK);
  }
  memset(PROC->W.PAIRS, 0, sizeof(PROC->W.PAIRS));
  PROC->W.TOTAL = TITLE_HEIGHT + PROC->W.SCROLL + (f32)((PROC->W.LIST.COUNT - WAR_RECORD_RANKS) * UNIT_HEIGHT);
  PROC->W.TICKS = scale(PROC->W.TOTAL / SCREEN_HEIGHT, PROC->W.TICKS);
  PROC->W.STEP = PROC->W.TOTAL / PROC->W.TICKS;
  RectOpen((sptr)"RID_END_IWR_BG", PROC);
  PROC->W.WINDOW = (struct T_80109490 *)RectOpen((sptr)"RID_END_IWR", PROC);
  TexturesLoadSlot(&PROC->W.TEXTURE, UNIT_RECORD_PICTURES[(u8)SYSTEM_RECORD.langS]);
}
#pragma pop

static inline u8 faction_of(const Unit802BB9C4Group *GROUP) {
  return GROUP->FACTION;
}

// the fallen come first, in the order they fell, then those with fewer wins
u8 UnitRecordLess(WarRecordUnit *FIRST, WarRecordUnit *SECOND) {
  Unit802BB9C4 *UNIT = FIRST->UNIT;
  Unit802BB9C4 *OTHER = SECOND->UNIT;
  Unit802BB9C4Group *GROUP = UNIT->GROUP;

  if (faction_of(GROUP) == FACTION_DEAD && OTHER->GROUP->FACTION != FACTION_DEAD) {
    return 1;
  }
  if (GROUP->FACTION != FACTION_DEAD && OTHER->GROUP->FACTION == FACTION_DEAD) {
    return 0;
  }
  if (GROUP->FACTION == FACTION_DEAD && OTHER->GROUP->FACTION == FACTION_DEAD) {
    if (UNIT->F228.LAST_CHAPTER == OTHER->F228.LAST_CHAPTER) {
      if (UNIT->F228.KILLS == OTHER->F228.KILLS) {
        return UNIT->PERSON->LIST_ORDER < OTHER->PERSON->LIST_ORDER;
      }
      return UNIT->F228.KILLS < OTHER->F228.KILLS;
    }
    return UNIT->F228.LAST_CHAPTER < OTHER->F228.LAST_CHAPTER;
  }
  if (UNIT->F228.KILLS == OTHER->F228.KILLS) {
    return UNIT->PERSON->LIST_ORDER < OTHER->PERSON->LIST_ORDER;
  }
  return UNIT->F228.KILLS < OTHER->F228.KILLS;
}

static inline u8 is_on_screen(f32 Y, f32 HEIGHT) {
  u8 RESULT = 0;

  if (Y <= SCREEN_HEIGHT && 0.0f < Y + HEIGHT) RESULT = 1;
  return RESULT;
}

#define PLACE_TITLE(LEFT) \
  TITLE->W.X = LEFT; \
  TITLE->W.Y = TOP;

#pragma push
#pragma opt_common_subs off
#pragma opt_loop_invariants off
// draws the title and the rows of the list, with a figure in front of each. the five best at its end are left out
void UnitRecordsDrawList(IndividualWarRecordProc *PROC) {
  f32 SCROLL;
  f32 X;
  f32 FIGURE_Y;
  f32 LINE_Y;
  f32 FIGURE_X;
  f32 TOP;
  f32 Y;
  f32 SCALE;
  f32 MARGIN;
  f32 ROW_Y;
  WarRecordNode *LAST_FIGURE;
  WarRecordNode *FIGURE;
  WarRecordNode *NODE;
  WarRecordNode *LAST;
  Tex LINE;
  Mtx TURN;
  Mtx MATRIX;
  Vec SHIFT;
  T_80109490 *TITLE;
  Unit802BB9C4 *UNIT;
  u16 KILLS;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    ProcGoto(PROC_OF(PROC), UNITS_END);
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
  // on a whole pixel, or the picture flickers
  SCROLL = PROC->W.SCROLL;
  SCALE = pow(10.0, 0.0);
  TOP = (s32)(SCALE * (SCROLL + 0.5f / SCALE)) / SCALE;
  TITLE = PROC->W.WINDOW;
  if (TITLE != 0 && is_on_screen(TOP, TITLE_HEIGHT)) {
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      PLACE_TITLE(208.0f)
      break;
    case LANGUAGE_ENGLISH:
    case 7:
      PLACE_TITLE(176.0f)
      break;
    case LANGUAGE_GERMAN:
      PLACE_TITLE(168.0f)
      break;
    case LANGUAGE_FRENCH:
      PLACE_TITLE(104.0f)
      break;
    case LANGUAGE_SPANISH:
      PLACE_TITLE(232.0f)
      break;
    case LANGUAGE_ITALIAN:
      PLACE_TITLE(152.0f)
      break;
    case LANGUAGE_DUTCH:
      break;
    }
  } else {
    RectKill("RID_END_IWR");
    PROC->W.WINDOW = 0;
  }
  Y = TOP;
  Y += TITLE_HEIGHT;
  MARGIN = 0.5f * (UNIT_HEIGHT - TextLineHeight(-1, 1.0f));
  Y += MARGIN;
  LAST = war_record_end(&PROC->W.LIST);
  {
    s32 i;
    for (i = WAR_RECORD_RANKS; i != 0; i--) LAST = LAST->PREV;
  }
  for (NODE = PROC->W.LIST.END.NEXT; NODE != LAST; NODE = NODE->NEXT, Y += 80.0f) {
    if (is_on_screen(Y, 80.0f)) {
      use_text();
      X = 120.0f;
      TextQueue(X, Y, TEXT_BLACK, (const char *)PersonGetName(NODE->VALUE.UNIT->PERSON));
      X = 248.0f;
      TextQueue(X, Y, TEXT_BLACK, (const char *)ClassGetName(NODE->VALUE.UNIT->CLASS));
      UNIT = NODE->VALUE.UNIT;
      if (UNIT->GROUP->FACTION != FACTION_DEAD) {
        X = 414.0f;
        TextQueue(X, Y, TEXT_BLACK, "%s %2d", MessageGet("MED_REC_LV"), UNIT->SLEVEL);
        KILLS = NODE->VALUE.UNIT->F228.KILLS;
        X = 486.0f;
        TextQueue(X, Y, TEXT_BLACK, "%4d %s", KILLS, MessageGet("MED_REC_WIN"));
      } else {
        char *FELL;
        WRITTEN_TEXT(FELL, "MED_DIED_CHAP\077\077")
        sprintf(FELL, "MED_DIED_CHAP%02d", UNIT->F228.LAST_CHAPTER);
        X = 414.0f;
        TextQueue(X, Y, TEXT_BLACK, MessageGet(FELL));
      }
      // the line under a row
      LINE_Y = Y + TextLineHeight(-1, 1.0f);
      TexturesInitTexObj(PROC->W.TEXTURE, &LINE, 2);
      LINE.w = GXGetTexObjWidth(&LINE.obj);
      LINE.h = GXGetTexObjHeight(&LINE.obj);
      Gfx2DStateBegin();
      Gfx2DStateTexture(&LINE.obj, 0x10);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(1);
      Gfx2DSetRect(104.0f, LINE_Y, LINE.w, LINE.h);
      Gfx2DEndDraw();
    }
  }
  ROW_Y = TITLE_HEIGHT + PROC->W.SCROLL;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x410);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(0xB);
  DRAW_WITH(UnitRecordsClearDepth, 801FD518, NULL);
  Gfx2DEndDraw();
  move_depth(-0.1f);
  LAST_FIGURE = war_record_end(&PROC->W.LIST);
  {
    s32 i;
    for (i = WAR_RECORD_RANKS; i != 0; i--) LAST_FIGURE = LAST_FIGURE->PREV;
  }
  for (FIGURE = PROC->W.LIST.END.NEXT; FIGURE != LAST_FIGURE; FIGURE = FIGURE->NEXT, ROW_Y += 80.0f) {
    if (is_on_screen(ROW_Y - 32.0f, 144.0f)) {
      GNode *ACTOR;
      // turned by 30 degrees to the side and seen from 30 degrees above, upside down as y grows downwards here
      PSMTXRotRad(TURN, 'y', -0.52359879f);
      PSMTXRotRad(MATRIX, 'x', 3.66519141f);
      PSMTXConcat(MATRIX, TURN, MATRIX);
      PSMTXScaleApply(MATRIX, MATRIX, 4.0f, 4.0f, 4.0f);
      ACTOR = FIGURE->VALUE.ACTOR;
      FIGURE_Y = 80.0f + ROW_Y;
      FIGURE_X = 72.0f;
      UnitGetModelShift(FIGURE->VALUE.UNIT, &SHIFT, 4.0f);
      FIGURE_X += SHIFT.x;
      FIGURE_Y += SHIFT.y;
      PSMTXTransApply(MATRIX, ACTOR->m10, FIGURE_X, FIGURE_Y, 100.0f);
      ActorSetColor(ACTOR, 0x80, 0x80, 0x80);
      ActorSetAlpha(ACTOR, 0xFF);
      ActorSetOpaqueAlpha(ACTOR, 0xFF);
      ActorAdvance(ACTOR);
      ActorUpdate(ACTOR);
      Gfx2DBeginDraw(0xB);
      DRAW_WITH(ActorDrawNow, 80069E24, ACTOR);
      Gfx2DEndDraw();
    }
  }
  UnitOutlinesDrawFlat(0x63);
}
#pragma pop

// clears the depth of the screen before the figures
void UnitRecordsClearDepth(void) {
  GfxFillAlpha(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(608), 448, 0);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_801FD518(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitRecordsClearDepth();
}
#endif

void UnitRecordsScroll(IndividualWarRecordProc *PROC) {
  PROC->W.SCROLL -= PROC->W.STEP;
  if (--PROC->W.TICKS < 0) {
    ProcWake(PROC_OF(PROC));
  }
}

static inline void go_on(WarRecordNode **NODE, s32 STEPS) {
  if (STEPS >= 0) {
    for (; STEPS > 0; STEPS--) *NODE = (*NODE)->NEXT;
  } else {
    for (; STEPS < 0; STEPS++) *NODE = (*NODE)->PREV;
  }
}

static inline WarRecordNode *node_from(WarRecordNode *NODE, s32 STEPS) {
  go_on(&NODE, STEPS);
  return NODE;
}

// the class, the level and the wins beside a portrait, as visible and as high as that is now
static inline void draw_best(T_80109490 *PORTRAIT, WarRecordNode *NODE, char *TEXT) {
  f32 Y;
  f32 X;
  char *CLASS;
  s8 LEVEL;
  u16 KILLS;

  Gfx2DStateBegin();
  Gfx2DStateAlpha(RectGet(PORTRAIT, RECT_FIELD_ALPHA));
  Gfx2DStateEnd();
  Y = RectGet(PORTRAIT, RECT_FIELD_Y);
  X = 424.0f;
  CLASS = (char *)ClassGetName(NODE->VALUE.UNIT->CLASS);
  X -= (s16)TextWidth(CLASS, -1, 1.0f) >> 1;
  TextQueueStyled(X, 152.0f + Y, TEXT_WHITE, 1, 0, CLASS, 1.0f, 0.0f);
  KILLS = NODE->VALUE.UNIT->F228.KILLS;
  LEVEL = NODE->VALUE.UNIT->SLEVEL;
  sprintf(TEXT, "%s %d  %d %s", MessageGet("MED_REC_LV"), LEVEL, KILLS, MessageGet("MED_REC_WIN"));
  X = 424.0f;
  X -= (s16)TextWidth(TEXT, -1, 1.0f) >> 1;
  TextQueueStyled(X, 192.0f + Y, TEXT_WHITE, 1, 0, TEXT, 1.0f, 0.0f);
}

#pragma push
#pragma use_lmw_stmw on
// draws the words of the one that is shown and of the one before, which is still leaving
void UnitRecordsDrawBest(IndividualWarRecordProc *PROC) {
  char TEXT[0x80];
  s8 RANK;
  WarRecordNode *NODE;
  WarRecordNode *BEFORE;
  T_80109490 *PORTRAIT;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    ProcGoto(PROC_OF(PROC), UNITS_END);
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 90.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
  RANK = PROC->W.RANK;
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateMoveDepth(RANK * 2);
  Gfx2DStateEnd();
  NODE = war_record_end(&PROC->W.LIST);
  NODE = node_from(NODE, -RANK);
  if (RANK > 0) {
    PORTRAIT = PROC->W.PAIRS[RANK & 1].PORTRAIT;
    if (PORTRAIT != NULL) draw_best(PORTRAIT, NODE, TEXT);
  }
  move_depth(2.0f);
  BEFORE = NODE->PREV;
  if ((s8)(RANK + 1) < WAR_RECORD_RANKS) {
    PORTRAIT = PROC->W.PAIRS[(s8)(RANK + 1) & 1].PORTRAIT;
    if (PORTRAIT != NULL) draw_best(PORTRAIT, BEFORE, TEXT);
  }
}
#pragma pop

static inline u8 is_50_hz(void) {
  u8 RESULT = 0;

  if ((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) != 0 && (lbl_80376554 & DISPLAY_PAL_60) == 0) RESULT = 1;
  return RESULT;
}

// how long a tick is, in milliseconds
static inline f32 tick_time(void) {
  return is_50_hz() ? 20.0f : 16.666666f;
}

static inline void place_picture(T_80109490 *PICTURE, f32 X, f32 Y, f32 Z) {
  PICTURE->W.X = X;
  PICTURE->W.Y = Y;
  PICTURE->W.Z = Z;
}

#define SLIDE_TIME 400.0f

#pragma push
#pragma opt_propagation off
// the next one comes in from below, with the number of its rank, and stays for four seconds
void UnitRecordsShowRank(IndividualWarRecordProc *PROC) {
  char NAME[0x20];
  char *RANK_NAME;
  IndividualWarRecordProc *AT;
  s32 RANK;
  s8 SHOWN;
  s32 STEPS;
  WarRecordNode *NODE;

  SHOWN = PROC->W.RANK;
  RANK = SHOWN;
  // the process as if the pair of this rank were its first one
  AT = (IndividualWarRecordProc *)((IndividualWarRecordPair *)PROC + (RANK & 1));
  STEPS = -RANK;
  NODE = node_from(war_record_end(&PROC->W.LIST), STEPS);
  WRITTEN_TEXT(RANK_NAME, "RID_END_RANK00")
  sprintf(NAME, "RID_END_%s", IdGetName(&NODE->VALUE.UNIT->PERSON->PID));
  sprintf(RANK_NAME, "RID_END_RANK%02d", PROC->W.RANK);
  AT->W.PAIRS[0].PORTRAIT = (T_80109490 *)RectOpen((sptr)NAME, PROC);
  AT->W.PAIRS[0].RANK = (T_80109490 *)RectOpen((sptr)RANK_NAME, AT->W.PAIRS[0].PORTRAIT);
  place_picture(AT->W.PAIRS[0].PORTRAIT, 0.0f, 0.0f, RANK * 2);
  place_picture(AT->W.PAIRS[0].RANK, 0.0f, 0.0f, RANK * 2);
  RectFadeIn((u8 *)AT->W.PAIRS[0].PORTRAIT, SLIDE_TIME / tick_time());
  RectSetCurve(AT->W.PAIRS[0].PORTRAIT, RECT_FIELD_Y, EASE_OUT_3, 64.0f, 0.0f, SLIDE_TIME);
  RectFadeIn((u8 *)AT->W.PAIRS[0].RANK, SLIDE_TIME / tick_time());
  RectSetCurve(AT->W.PAIRS[0].RANK, RECT_FIELD_Y, EASE_OUT_3, 64.0f, 0.0f, SLIDE_TIME);
  PROC_OF(PROC)->TIMER = (s32)(4000.0f / tick_time());
}

// it leaves upwards, only the best one stays
void UnitRecordsHideRank(IndividualWarRecordProc *PROC) {
  s32 INDEX;
  T_80109490 *PICTURE;

  if (PROC->W.RANK > 1) {
    INDEX = PROC->W.RANK & 1;
    PICTURE = PROC->W.PAIRS[INDEX].PORTRAIT;
    RectFadeOut((u8 *)PICTURE, SLIDE_TIME / tick_time());
    RectSetCurve(PICTURE, RECT_FIELD_Y, EASE_IN_3, 0.0f, -64.0f, SLIDE_TIME);
    PICTURE = PROC->W.PAIRS[INDEX].RANK;
    RectFadeOut((u8 *)PICTURE, SLIDE_TIME / tick_time());
    RectSetCurve(PICTURE, RECT_FIELD_Y, EASE_IN_3, 0.0f, -64.0f, SLIDE_TIME);
  }
  PROC_OF(PROC)->TIMER = (s32)(SLIDE_TIME / tick_time());
}
#pragma pop

void UnitRecordsNextRank(IndividualWarRecordProc *PROC) {
  s8 RANK = --PROC->W.RANK;

  if (RANK == 0) {
    ProcGoto(PROC_OF(PROC), UNITS_WAIT);
  } else if (PROC->W.PAIRS[RANK & 1].PORTRAIT) {
    ProcEnd(PROC_OF(PROC->W.PAIRS[RANK & 1].PORTRAIT));
  }
}

void UnitRecordsWait(Proc802B0BB8 *PROC) {
  s32 HELD;

  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_ALL_KEYS) {
    ProcWake(PROC);
  }
}

// starts the table of the chapters. TICKS is how long a screen of it takes
void ChapterRecordsStart(sptr TICKS, Proc802B0BB8 *PARENT) {
  ChapterRecordsNew(PARENT)->W.TICKS = TICKS;
}

PORT_C_END
#pragma force_active off
#pragma push
#pragma cplusplus on
// the process as the c++ of the original makes it, over the memory the scheduler has given it
struct RowBlock {
  u32 CAP;
  u32 SIZE;

  RowBlock() {
    CAP = 0;
    SIZE = 0;
  }
  ~RowBlock() {}
};

struct RowVector : RowBlock {
  WarRecordSegment *DATA;

  RowVector() { DATA = 0; }
};

struct NewWarRecord {
  u8 HDR[PORT_OFFSET(WarRecordProc, W)];
  RowVector SEGMENTS;
  f32 SCROLL;
  f32 TOTAL;
  f32 STEP;
  s32 TICKS;
  struct T_80109490 *WINDOW;

  NewWarRecord() {
    SCROLL = SCREEN_HEIGHT;
    WINDOW = 0;
    ChapterRecordReserve((WarRecordVector *)&SEGMENTS, 40);
  }
};
PORT_LAYOUT(NewWarRecordLayout, sizeof(NewWarRecord) == sizeof(WarRecordProc))

inline void *operator new(PORT_SIZE_T, void *PLACE) { return PLACE; }

#pragma force_active on
extern "C" WarRecordProc *ChapterRecordsNew(Proc802B0BB8 *PARENT) {
  WarRecordProc *PROC = PROC_VIEW_OF(WarRecordProc, ProcStartBlocking(CHAPTER_RECORDS_SCRIPT, PARENT));

  new (PROC) NewWarRecord;
  return PROC;
}
#pragma pop
PORT_C_BEGIN

WarRecordVector *ChapterRecordVectorDelete(WarRecordVector *ROWS, s16 FREE);

#pragma force_active on

void ChapterRecordsClose(WarRecordProc *PROC) {
  if (PROC != NULL && &PROC->W.SEGMENTS != NULL && &PROC->W.SEGMENTS != NULL) {
    ChapterRecordVectorDelete(&PROC->W.SEGMENTS, 0);
  }
}

#pragma push
#pragma use_lmw_stmw on
// makes the rows from the log, which has the turns and the clock at the end of each part of a chapter. the parts of a chapter are one
// row, and so are the chapters 28 and 29
void ChapterRecordsOpen(WarRecordProc *PROC) {
  WarRecordSegment ROW;
  WarRecordSegment PART;
  Glb8033A708Log *LOG;
  s32 CLOCK;
  s32 COUNT;
  s32 i;

  LOG = lbl_8033A708.LOG;
  CLOCK = 0;
  ROW.CHAPTER = 0xFF;
  ROW.TIME = 0;
  ROW.TURNS = 0;
  COUNT = BMLogCount(LOG);
  for (i = 0; i < COUNT; i++) {
    BMLogGet(LOG, i, &PART.CHAPTER, &PART.TURNS, (u32 *)&PART.TIME);
    if (ROW.CHAPTER == PART.CHAPTER || (ROW.CHAPTER == 28 && PART.CHAPTER == 29)) {
      ROW.TURNS += PART.TURNS;
      ROW.TIME += PART.TIME - CLOCK;
      CLOCK = PART.TIME;
    } else {
      if (ROW.CHAPTER != 0xFF) {
        ChapterRecordInsert(&PROC->W.SEGMENTS, PROC->W.SEGMENTS.DATA + PROC->W.SEGMENTS.SIZE, 1, &ROW);
      }
      ROW.CHAPTER = PART.CHAPTER;
      ROW.TURNS = PART.TURNS;
      ROW.TIME = PART.TIME - CLOCK;
      CLOCK = PART.TIME;
    }
  }
  if (ROW.CHAPTER != 0xFF) {
    ChapterRecordInsert(&PROC->W.SEGMENTS, PROC->W.SEGMENTS.DATA + PROC->W.SEGMENTS.SIZE, 1, &ROW);
  }
  PROC->W.TOTAL = TITLE_HEIGHT + PROC->W.SCROLL + (f32)(PROC->W.SEGMENTS.SIZE * CHAPTER_HEIGHT);
  PROC->W.TICKS = scale(PROC->W.TOTAL / SCREEN_HEIGHT, PROC->W.TICKS);
  PROC->W.STEP = PROC->W.TOTAL / PROC->W.TICKS;
  RectOpen((sptr)"RID_END_WR_BG", PROC);
  PROC->W.WINDOW = (struct T_80109490 *)RectOpen((sptr)"RID_END_WR", PROC);
}

#pragma opt_loop_invariants off
// draws the title and the rows: the number and the name of a chapter, its turns and its time. outside japan the columns are further
// apart
void ChapterRecordsDraw(WarRecordProc *PROC) {
  f32 SCROLL;
  f32 TOP;
  f32 Y;
  f32 SCALE;
  f32 X;
  f32 TURNS_X;
  WarRecordSegment *END;
  WarRecordSegment *ROW;
  Sys8033BFB8 *SYSTEM;
  T_80109490 *TITLE;
  char *TEXT;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    ProcGoto(PROC_OF(PROC), RECORD_END);
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
  SCROLL = PROC->W.SCROLL;
  SCALE = pow(10.0, 0.0);
  TOP = (s32)(SCALE * (SCROLL + 0.5f / SCALE)) / SCALE;
  TITLE = PROC->W.WINDOW;
  if (TITLE != NULL && is_on_screen(TOP, TITLE_HEIGHT)) {
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      PLACE_TITLE(208.0f)
      break;
    case LANGUAGE_ENGLISH:
    case 7:
      PLACE_TITLE(224.0f)
      break;
    case LANGUAGE_GERMAN:
      PLACE_TITLE(232.0f)
      break;
    case LANGUAGE_FRENCH:
      PLACE_TITLE(184.0f)
      break;
    case LANGUAGE_SPANISH:
      PLACE_TITLE(208.0f)
      break;
    case LANGUAGE_ITALIAN:
      PLACE_TITLE(232.0f)
      break;
    case LANGUAGE_DUTCH:
      break;
    }
  } else {
    RectKill("RID_END_WR");
    PROC->W.WINDOW = NULL;
  }
  Y = TOP;
  Y += TITLE_HEIGHT;
  X = 0.5f * (CHAPTER_HEIGHT - TextLineHeight(-1, 1.0f));
  Y += X;
  SYSTEM = &SYSTEM_RECORD;
  END = PROC->W.SEGMENTS.DATA + PROC->W.SEGMENTS.SIZE;
  for (ROW = PROC->W.SEGMENTS.DATA; ROW != END; ROW++, Y += 64.0f) {
    if (is_on_screen(Y, 64.0f)) {
      char *TAG;
      char *NAME;
      u32 TIME;
      u32 HOURS;
      u32 MINUTES;
      u32 SECONDS;
      WRITTEN_TEXT(TAG, "MED_CHAP00_TAG")
      WRITTEN_TEXT(NAME, "MED_CHAP00_TITLE")
      sprintf(TAG, "MED_CHAP%02d_TAG", ROW->CHAPTER);
      sprintf(NAME, "MED_CHAP%02d_TITLE", ROW->CHAPTER);
      use_text();
      TEXT = MessageGet(TAG);
      X = 128 - ((s16)TextWidth(TEXT, -1, 1.0f) >> 1);
      if (SYSTEM->lang) X -= 16.0f;
      TextQueueStyled(X, Y, TEXT_WHITE, 1, 0, TEXT, 1.0f, 0.0f);
      TEXT = MessageGet(NAME);
      X = 178.0f;
      if (SYSTEM->lang) X += 16.0f;
      TextQueueStyled(X, Y, TEXT_WHITE, 1, 0, TEXT, 1.0f, 0.0f);
      TURNS_X = 360.0f;
      if (SYSTEM->lang) TURNS_X += 16.0f;
      TextQueueStyled(TURNS_X, Y, TEXT_WHITE, 1, 0, "%2d", 1.0f, 0.0f, ROW->TURNS);
      TextQueueStyled(24.0f + TURNS_X, Y, 0x20, 1, 0, "%s", 1.0f, 0.0f, MessageGet("MED_REC_TURN"));
      TIME = ROW->TIME;
      HOURS = TIME / 3600;
      SECONDS = TIME - HOURS * 3600;
      MINUTES = SECONDS / 60;
      SECONDS -= MINUTES * 60;
      X = 440.0f;
      if (SYSTEM->lang) X += 16.0f;
      TextQueueStyled(X, Y, 0x21, 1, 0, "%02d:%02d:%02d", 1.0f, 0.0f, HOURS, MINUTES, SECONDS);
    }
  }
}
#pragma pop

void ChapterRecordsScroll(WarRecordProc *PROC) {
  PROC->W.SCROLL -= PROC->W.STEP;
  if (--PROC->W.TICKS < 0) {
    ProcWake(PROC_OF(PROC));
  }
}

// starts the credits, which take TICKS as a whole
void StaffRollStart(s32 TICKS, Proc802B0BB8 *PARENT) {
  StaffRollProc *PROC;

  PROC = PROC_VIEW_OF(StaffRollProc, ProcStart(STAFF_ROLL_SCRIPT, PARENT));
  if (PROC != NULL) {
    PROC->W.SCROLL = SCREEN_HEIGHT;
  }
  PROC->W.TICKS = TICKS;
}

void StaffRollClose(void) {
}

void StaffRollOpen(StaffRollProc *PROC) {
  PROC->W.LINES = atoi(MessageGet("MED_STAFFROLL_LINES"));
  PROC->W.DISTANCE = PROC->W.SCROLL + (f32)(PROC->W.LINES * CREDIT_HEIGHT);
  PROC->W.STEP = PROC->W.DISTANCE / (f32)PROC->W.TICKS;
}

static inline char *message(char *KEY) {
  return MessageGet(KEY);
}

#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
// draws the credits. a line has up to three texts: one that ends left of the middle, one in the middle and one right of it
void StaffRollDraw(StaffRollProc *PROC) {
  f32 SCALE;
  f32 Y;
  f32 X;
  char *KEY;
  u32 i;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    ProcGoto(PROC_OF(PROC), RECORD_END);
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
  Y = PROC->W.SCROLL;
  SCALE = pow(10.0, 0.0);
  Y = (s32)(SCALE * (Y + 0.5f / SCALE)) / SCALE;
  WRITTEN_TEXT(KEY, "MED_STAFFROLL_L000_\077")
  for (i = 0; i < PROC->W.LINES; i++, Y += 48.0f) {
    if (is_on_screen(Y, 48.0f)) {
      s16 WIDTH;
      char *RIGHT;
      char *CENTER;
      char *LEFT;
      sprintf(KEY, "MED_STAFFROLL_L%03d_L", i);
      LEFT = message(KEY);
      sprintf(KEY, "MED_STAFFROLL_L%03d_C", i);
      CENTER = message(KEY);
      sprintf(KEY, "MED_STAFFROLL_L%03d_R", i);
      RIGHT = message(KEY);
      use_text();
      if (LEFT != NULL) {
        WIDTH = TextWidth(LEFT, -1, 1.0f);
        X = 288 - WIDTH;
        TextQueue(X, Y, TEXT_WHITE, LEFT);
      }
      if (CENTER != NULL) {
        WIDTH = TextWidth(CENTER, -1, 1.0f);
        X = 304 - (WIDTH >> 1);
        TextQueue(X, Y, TEXT_WHITE, CENTER);
      }
      if (RIGHT != NULL) {
        WIDTH = TextWidth(RIGHT, -1, 1.0f);
        X = 320.0f;
        TextQueue(X, Y, TEXT_WHITE, "#F04%s", RIGHT);
      }
    }
  }
}
#pragma pop

void StaffRollScroll(StaffRollProc *PROC) {
  PROC->W.SCROLL -= PROC->W.STEP;
  if (--PROC->W.TICKS < 0) {
    ProcWake(PROC_OF(PROC));
  }
}

// the list and the vector of the c++ library

static inline void turn_links(WarRecordNode *NODE) {
  WarRecordNode *PREV;

  PREV = NODE->PREV;
  NODE->PREV = NODE->NEXT;
  NODE->NEXT = PREV;
}

#pragma push
#pragma use_lmw_stmw on
// sorts a list: each half by itself, then both are merged
void UnitRecordListSort(IndividualWarRecordList *LIST, WarRecordLess LESS) {
  switch ((s32)LIST->COUNT) {
  case 0:
  case 1:
    break;
  case 2: {
    WarRecordNode *SECOND;
    WarRecordNode *FIRST;

    SECOND = LIST->END.NEXT->NEXT;
    FIRST = LIST->END.NEXT;
    if (LESS(&SECOND->VALUE, &FIRST->VALUE)) {
      // the links of all three turned round
      WarRecordNode *NODE;
      NODE = FIRST->PREV;
      FIRST->PREV = FIRST->NEXT;
      FIRST->NEXT = NODE;
      NODE = SECOND->PREV;
      SECOND->PREV = SECOND->NEXT;
      SECOND->NEXT = NODE;
      NODE = LIST->END.PREV;
      LIST->END.PREV = LIST->END.NEXT;
      LIST->END.NEXT = NODE;
    }
    break;
  }
  default: {
    WarRecordNode *MIDDLE = LIST->END.NEXT;
    u32 HALF = LIST->COUNT >> 1;
    WarRecordNode *LAST;
    IndividualWarRecordList OTHER;
    u32 i;

    for (i = HALF; i != 0; i--) {
      MIDDLE = MIDDLE->NEXT;
    }
    OTHER.COUNT = 0;
    OTHER.END.NEXT = (WarRecordNode *)&OTHER.END;
    OTHER.END.PREV = (WarRecordNode *)&OTHER.END;
    LAST = LIST->END.PREV;
    MIDDLE->PREV->NEXT = LAST->NEXT;
    LAST->NEXT->PREV = MIDDLE->PREV;
    OTHER.END.PREV->NEXT = MIDDLE;
    MIDDLE->PREV = OTHER.END.PREV;
    OTHER.END.PREV = LAST;
    LAST->NEXT = (WarRecordNode *)&OTHER.END;
    OTHER.COUNT = LIST->COUNT - HALF;
    LIST->COUNT = HALF;
    UnitRecordListSort(LIST, LESS);
    UnitRecordListSort(&OTHER, LESS);
    UnitRecordListMerge(LIST, &OTHER, LESS);
    // nothing is left in the other list after that
    {
      WarRecordNode *NODE = OTHER.END.NEXT;
      if (NODE != (WarRecordNode *)&OTHER.END) {
        WarRecordNode *END = OTHER.END.PREV;
        NODE->PREV->NEXT = END->NEXT;
        END->NEXT->PREV = NODE->PREV;
        while (NODE != (WarRecordNode *)&OTHER.END) {
          WarRecordNode *OLD;
          WarRecordUnit *VALUE = &NODE->VALUE;
          if (VALUE) {
            if (VALUE->ACTOR) {
              ActorDelete(VALUE->ACTOR);
            }
          }
          OLD = NODE;
          NODE = NODE->NEXT;
          __dl__FPv(OLD);
          OTHER.COUNT--;
        }
      }
    }
  }
  }
}
#pragma pop

PORT_C_END
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
extern "C" {
void abort(void);
s32 fprintf(void *STREAM, const char *FORMAT, ...);
#include <ansi_files.h>
}
#endif

// how many rows there can be at most
#define ROWS_LIMIT 0x1FFFFFFF

static inline u32 capacity_of(const WarRecordVector *ROWS) {
  return ROWS->CAP;
}

static inline void construct(WarRecordSegment *PLACE, const WarRecordSegment &ROW) {
  new (PLACE) WarRecordSegment(ROW);
}

#pragma force_active on
// vector::insert, puts COUNT copies of a row in front of POSITION. without room for them all rows move to a new block, twice as
// large or more
extern "C" void ChapterRecordInsert(WarRecordVector *ROWS, WarRecordSegment *POSITION, u32 COUNT, const WarRecordSegment *ROW) {
  WarRecordSegment *LAST;
  WarRecordSegment *FROM;
  WarRecordSegment *FILL;
  WarRecordSegment *TO;
  WarRecordSegment *END;
  WarRecordSegment *BLOCK;
  u32 SIZE;
  const WarRecordSegment *SOURCE;
  u32 CAPACITY;
  WarRecordSegment *NEW_END;
  WarRecordSegment *MOVED;
  u32 BEHIND;
  WarRecordSegment *TAIL;
  WarRecordSegment *TAIL_TO;
  WarRecordSegment *MIDDLE;

  if (COUNT == 0) {
    return;
  }
  if (COUNT > ROWS_LIMIT || ROWS->SIZE > ROWS_LIMIT - COUNT) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "vector::insert length error\012");
    abort();
  }
  SIZE = ROWS->SIZE + COUNT;
  if (SIZE <= ROWS->CAP) {
    END = ROWS->DATA + ROWS->SIZE;
    SOURCE = ROW;
    BEHIND = END - POSITION;
    if (COUNT > BEHIND) {
      NEW_END = END;
      for (; COUNT > BEHIND; NEW_END++, COUNT--) {
        construct(NEW_END, *ROW);
        ROWS->SIZE++;
      }
      for (MOVED = POSITION; MOVED < END; MOVED++, NEW_END++) {
        construct(NEW_END, *MOVED);
        ROWS->SIZE++;
      }
    } else {
      TAIL_TO = END;
      for (TAIL = END - COUNT; TAIL < END; TAIL++, TAIL_TO++) {
        construct(TAIL_TO, *TAIL);
        ROWS->SIZE++;
      }
      // the row itself may be one of those that move
      if (END - (BEHIND - COUNT) <= ROW && ROW < END) {
        SOURCE += COUNT;
      }
      MIDDLE = POSITION + (BEHIND - COUNT);
      while (MIDDLE > POSITION) {
        *--END = *--MIDDLE;
      }
    }
    for (FILL = POSITION; COUNT != 0; COUNT--) {
      *FILL++ = *SOURCE;
    }
    return;
  }
  {
    WarRecordVector NEW_ROWS;
    NEW_ROWS.CAP = 0;
    NEW_ROWS.SIZE = 0;
    NEW_ROWS.DATA = 0;
    CAPACITY = capacity_of(ROWS) != 0 ? capacity_of(ROWS) : 1;
    while (SIZE > CAPACITY) {
      if (CAPACITY < ROWS_LIMIT / 2) {
        CAPACITY *= 2;
      } else {
        CAPACITY = ROWS_LIMIT;
      }
    }
    BLOCK = (WarRecordSegment *)__nw__FUl(CAPACITY * sizeof(WarRecordSegment));
    if (BLOCK == NULL) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
      abort();
    }
    NEW_ROWS.DATA = BLOCK;
    NEW_ROWS.CAP = CAPACITY;
    TO = BLOCK;
    FROM = ROWS->DATA;
    LAST = FROM + ROWS->SIZE;
    for (; FROM < POSITION; FROM++, TO++) {
      construct(TO, *FROM);
      NEW_ROWS.SIZE++;
    }
    for (BEHIND = COUNT; BEHIND != 0; BEHIND--) {
      construct(TO, *ROW);
      TO++;
      NEW_ROWS.SIZE++;
    }
    for (; FROM < LAST; FROM++, TO++) {
      construct(TO, *FROM);
      NEW_ROWS.SIZE++;
    }
    if (&NEW_ROWS != ROWS) {
      CAPACITY = NEW_ROWS.CAP; NEW_ROWS.CAP = ROWS->CAP; ROWS->CAP = CAPACITY;
      TO = NEW_ROWS.DATA; NEW_ROWS.DATA = ROWS->DATA; ROWS->DATA = TO;
      CAPACITY = NEW_ROWS.SIZE; NEW_ROWS.SIZE = ROWS->SIZE; ROWS->SIZE = CAPACITY;
    }
    ChapterRecordClear(&NEW_ROWS);
    if (NEW_ROWS.DATA != NULL) {
      __dl__FPv(NEW_ROWS.DATA);
    }
  }
}
#pragma pop
PORT_C_BEGIN

static inline void swap_vectors(WarRecordVector *FIRST, WarRecordVector *SECOND) {
  u32 NUMBER;
  WarRecordSegment *DATA;

  NUMBER = FIRST->CAP; FIRST->CAP = SECOND->CAP; SECOND->CAP = NUMBER;
  DATA = FIRST->DATA; FIRST->DATA = SECOND->DATA; SECOND->DATA = DATA;
  NUMBER = FIRST->SIZE; FIRST->SIZE = SECOND->SIZE; SECOND->SIZE = NUMBER;
}

// vector::reserve, makes room for COUNT rows
void ChapterRecordReserve(WarRecordVector *ROWS, u32 COUNT) {
  WarRecordVector NEW_ROWS;
  WarRecordSegment *FROM;
  WarRecordSegment *TO;
  WarRecordSegment *LAST;

  if (COUNT > ROWS->CAP) {
    if (COUNT > ROWS_LIMIT) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "vector::reserve length error\012");
      abort();
    }
    NEW_ROWS.CAP = 0;
    NEW_ROWS.SIZE = 0;
    NEW_ROWS.DATA = 0;
    FROM = (WarRecordSegment *)__nw__FUl(COUNT * sizeof(WarRecordSegment));
    if (FROM == NULL) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
      abort();
    }
    NEW_ROWS.DATA = FROM;
    NEW_ROWS.CAP = COUNT;
    TO = FROM;
    LAST = ROWS->DATA + ROWS->SIZE;
    for (FROM = ROWS->DATA; FROM < LAST; FROM++, TO++) {
      if (TO != NULL) {
        *TO = *FROM;
      }
      NEW_ROWS.SIZE++;
    }
    if (&NEW_ROWS != ROWS) {
      swap_vectors(&NEW_ROWS, ROWS);
    }
    ChapterRecordClear(&NEW_ROWS);
    if (NEW_ROWS.DATA != NULL) {
      __dl__FPv(NEW_ROWS.DATA);
    }
  }
}

// the destructor of the vector, FREE above 0 gives back the vector as well
WarRecordVector *ChapterRecordVectorDelete(WarRecordVector *ROWS, s16 FREE) {
  if (ROWS != NULL) {
    ChapterRecordClear(ROWS);
    if (ROWS->DATA != NULL) {
      __dl__FPv(ROWS->DATA);
    }
    if (FREE > 0) {
      __dl__FPv(ROWS);
    }
  }
  return ROWS;
}

// list::erase, deletes the rows from FIRST up to LAST and gives back what stands behind them
void UnitRecordListErase(WarRecordPlace *AFTER, IndividualWarRecordList *LIST, WarRecordPlace FIRST, WarRecordPlace LAST) {
  WarRecordNode *BEFORE_LAST;
  WarRecordNode *NODE;
  WarRecordUnit *ROW;

  if (FIRST.NODE == LAST.NODE) {
    *AFTER = LAST;
    return;
  }
  BEFORE_LAST = LAST.NODE->PREV;
  FIRST.NODE->PREV->NEXT = BEFORE_LAST->NEXT;
  BEFORE_LAST->NEXT->PREV = FIRST.NODE->PREV;
  while (FIRST.NODE != LAST.NODE) {
    ROW = &FIRST.NODE->VALUE;
    if (ROW && ROW->ACTOR) {
      ActorDelete(ROW->ACTOR);
    }
    NODE = FIRST.NODE;
    FIRST.NODE = NODE->NEXT;
    __dl__FPv(NODE);
    LIST->COUNT--;
  }
  *AFTER = LAST;
}
PORT_C_END

#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on

static inline void make_row(WarRecordUnit *ROW, Unit802BB9C4 *const *OWNER) {
  Unit802BB9C4 *UNIT;

  if (ROW == NULL) return;
  UNIT = *OWNER;
  ROW->UNIT = UNIT;
  ROW->ACTOR = 0;
  if (ROW->ACTOR) {
    ActorDelete(ROW->ACTOR);
  }
  ROW->ACTOR = GActorCreate();
  ROW->ACTOR->parent = (GNode *)&UNIT->SPR;
  ROW->ACTOR->flags |= FIGURE_FLAGS;
  ROW->ACTOR->ANIMATION = AnimLoad(UnitGetAnimPath(UNIT, 0));
  ActorPrepare(ROW->ACTOR);
}

#pragma force_active off
// a new node, which goes again when its row can't be made
struct NodeHolder {
  void *LIST;
  WarRecordNode *NODE;

  NodeHolder(void *OWNER, WarRecordNode *NEW_NODE) : LIST(OWNER), NODE(NEW_NODE) {}
  ~NodeHolder() {
    if (NODE) {
      __dl__FPv(NODE);
    }
  }
  WarRecordNode *release() {
    WarRecordNode *RESULT = NODE;
    NODE = 0;
    return RESULT;
  }
};

static inline WarRecordNode *new_node(void) {
  WarRecordNode *NODE = (WarRecordNode *)__nw__FUl(sizeof(WarRecordNode));
  if (NODE == 0) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
    abort();
  }
  return NODE;
}

static inline void link_before(WarRecordNode *POSITION, WarRecordNode *NODE) {
  POSITION->PREV->NEXT = NODE;
  NODE->PREV = POSITION->PREV;
  POSITION->PREV = NODE;
  NODE->NEXT = POSITION;
}

#pragma force_active on
// list::insert, makes a row for a unit in front of POSITION
extern "C" void UnitRecordListInsert(WarRecordPlace *ADDED, IndividualWarRecordList *LIST, WarRecordPlace *POSITION, Unit802BB9C4 *const *UNIT) {
  void *END = &LIST->END;
  NodeHolder HOLDER(END, new_node());
  make_row(&HOLDER.NODE->VALUE, UNIT);
  WarRecordNode *NODE;
  link_before(POSITION->NODE, NODE = HOLDER.release());
  LIST->COUNT++;
  ADDED->NODE = NODE;
}
#pragma pop
#pragma force_active off
