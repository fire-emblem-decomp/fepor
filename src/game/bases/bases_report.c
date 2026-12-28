#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/bases/bases_work.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_lists.h"
#include "game/system/pad_record.h"
#include "game/system/database_tables.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"
#include "game/game_new.h"
#include "game/proto/module_release.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/proto/rect.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_draw.h"
#include "game/proto/event_runner.h"
#include "game/proto/fade.h"
#include "game/unit/unit_ids.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/window_find.h"
#pragma push
#pragma cplusplus on
#include "game/bases/bases_help_window.h"
#include "game/bases/bases_report_window.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#pragma pop
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the report of the last chapter when the base opens: a talk, the window with the numbers, a word about the fallen, and the end of
// the talk. the messages are MS_<chapter>_REPO_...

PORT_C_BEGIN
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif
#ifdef __MWERKS__
Tbl803754A4 *BMGetChapterData(void *STATE);
void __dt__3StrFv(void *STRING, s32 FLAGS);
#endif
void WindowsDraw(BasesListProc *PROC);
extern ProcWord BASES_REPORT_SCRIPT[];
PORT_C_END

// labels of the script
#define SCRIPT_FALLEN 2
#define SCRIPT_NO_FALLEN 3

// the strings of the file in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "BasesReportProc";
  P[8] = "gf_canceled";
  P[9] = "BGM_SELECT1";
  P[10] = "MS_\077\077_REPO_END";
  P[11] = "MS_%02d_REPO_END";
  P[12] = "MS_\077\077_REPO_NODIE";
  P[13] = "MS_%02d_REPO_NODIE";
  P[14] = "MS_\077\077_REPO_DIE";
  P[15] = "MS_%02d_REPO_DIE";
  P[16] = "SFX_SYS_MSG_OK1";
  P[17] = "MS_\077\077_REPO_BEGIN";
  P[18] = "MS_%02d_REPO_BEGIN";
}

#pragma force_active on
// starts the script of the report, PARENT waits for it
PORT_C_ENTRY u8 *BasesReportOpen(sptr PARENT) {
  BasesReportProc *PROC;

  PROC = PROC_VIEW_OF(BasesReportProc, ProcStartBlocking(BASES_REPORT_SCRIPT, (Proc802B0BB8 *)PARENT));
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.F40 = 0;
    PROC->W.STRING.size = 0;
    PROC->W.STRING.cap = 0;
    PROC->W.STRING.data = 0;
    PROC->W.STRING.cap = 0;
  }
  return (u8 *)PROC;
}

static inline void clear_units(const u8 *FACTIONS) {
  u32 i;
  for (i = 1; i <= UNIT_IDS; i++) {
    Unit802BB9C4 *UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      UNIT->FLAGS &= ~(UNIT_JOINED | UNIT_FELL);
      UNIT->F228.CHAPTER_KILLS = 0;
    }
  }
}

// the end function of the script: lets go of the pictures and windows, and clears what the report has shown
void BasesReportEnd(BasesReportProc *PROC) {
  u8 FACTIONS[8];

  TALK_STATE[0] &= ~TALK_HELD;
  ModuleRelease(PROC->W.MODULE);
  BasesPicturesRelease();
  RectKill((char *)PORT_BPTR(void, BMGetChapterData(&lbl_8033A708)->BASE_PICTURE));
  if (PROC != NULL) {
#ifdef __MWERKS__
    __dt__3StrFv(&PROC->W.STRING, -1);
    WindowListDestroy((struct ElemListObj *)PROC, 0);
#else
    port_str_destroy(&PROC->W.STRING, -1);
    port_bases_release(PROC, 0);
#endif
  }
  lbl_8033A708.REPO_LOSS = 0;
  lbl_8033A708.REPO_PROFIT = 0;
  lbl_8033A708.REPO_EXP = 0;
  lbl_8033A708.REPO_SCORE = 0;
  FactionMaskSet(1, 0, 0, 0, 0, 1, 1, 1, FACTIONS);
  clear_units(FACTIONS);
  EventFlagClear(&lbl_8033A708.EVENT_FLAGS, "gf_canceled");
  lbl_803753B0 &= ~EVENT_SILENT;
  ForceFadeStart(0, 0);
  FadeStart(1, 0);
  if (BGMFind("BGM_SELECT1")) {
    BGMStopAll(750);
  }
}

// the key of a message with the number of the chapter in it. the original writes it over a string of the program
#ifdef __MWERKS__
#define KEY_BUFFER(KEY, EMPTY) KEY = EMPTY
#else
#define KEY_BUFFER(KEY, EMPTY) static char BUFFER[sizeof(EMPTY) + 1]; KEY = BUFFER
#endif
#define MAKE_CHAPTER_KEY(KEY, IS_SET, EMPTY, FORMAT) \
  if (IS_SET == 0) { \
    IS_SET = 1; \
    KEY_BUFFER(KEY, EMPTY); \
  } \
  sprintf(KEY, FORMAT, lbl_8033A708.CHAPTER)

PORT_C_BEGIN
extern char *REPORT_KEY_END;
extern s8 REPORT_KEY_END_IS_SET;
extern char *REPORT_KEY_NOBODY_FELL;
extern s8 REPORT_KEY_NOBODY_FELL_IS_SET;
extern char *REPORT_KEY_FALLEN;
extern s8 REPORT_KEY_FALLEN_IS_SET;
extern char *REPORT_KEY_BEGIN;
extern s8 REPORT_KEY_BEGIN_IS_SET;
PORT_C_END

// the end of the talk
void BasesReportTalkEnd(void) {
  MAKE_CHAPTER_KEY(REPORT_KEY_END, REPORT_KEY_END_IS_SET, "MS_\077\077_REPO_END", "MS_%02d_REPO_END");
  TalkContinueForScript(REPORT_KEY_END);
}

// what they say when nobody fell
void BasesReportTalkNobodyFell(Proc802B0BB8 *PROC) {
  MAKE_CHAPTER_KEY(REPORT_KEY_NOBODY_FELL, REPORT_KEY_NOBODY_FELL_IS_SET, "MS_\077\077_REPO_NODIE", "MS_%02d_REPO_NODIE");
  TalkContinueForScript(REPORT_KEY_NOBODY_FELL);
  ProcWake(PROC);
}

// what they say when somebody did
void BasesReportTalkFallen(Proc802B0BB8 *PROC) {
  MAKE_CHAPTER_KEY(REPORT_KEY_FALLEN, REPORT_KEY_FALLEN_IS_SET, "MS_\077\077_REPO_DIE", "MS_%02d_REPO_DIE");
  TalkContinueForScript(REPORT_KEY_FALLEN);
  ProcWake(PROC);
}

// goes on in the script by whether one of the player's units fell in the chapter
void BasesReportCheckFallen(Proc802B0BB8 *PROC) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_DEAD].first;
  u32 FLAGS;
  while (UNIT != NULL) {
    FLAGS = UNIT->FLAGS;
    UNIT = UNIT->NEXT;
    if (FLAGS & UNIT_FELL) {
      ProcGoto(PROC, SCRIPT_FALLEN);
      return;
    }
  }
  ProcGoto(PROC, SCRIPT_NO_FALLEN);
}

// while an event plays the pad belongs to its script
static inline u8 is_event_running(void) {
  u8 TAKEN = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) {
    TAKEN = 1;
  }
  return TAKEN;
}

#pragma push
#pragma cplusplus on
extern "C" {
// the input of the window, a or b closes it
void BasesReportInput(BasesReportProc *PROC) {
  u32 HELD;

  if (lbl_803753B0 & EVENT_SILENT) {
    ProcWake(PROC_OF(PROC));
    return;
  }
#ifndef __MWERKS__
  if (WindowFind(BASES_LIST_OF(PROC), REPORT_WINDOW, 0) == NULL) {
    ProcWake(PROC_OF(PROC));
    return;
  }
#endif
  WindowFind(BASES_LIST_OF(PROC), REPORT_WINDOW, 0)->V7(BASES_LIST_OF(PROC));
  if (is_event_running()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_KEY_A | PAD_KEY_B)) {
    SFXPlay("SFX_SYS_MSG_OK1", 100);
    WindowFadeOut(PROC, WindowFind(BASES_LIST_OF(PROC), REPORT_WINDOW, 0), NULL);
    ProcWake(PROC_OF(PROC));
  }
}

// opens the window, unless the player skips the talk
void BasesReportOpenWindow(BasesReportProc *PROC) {
  Ctor801D6884 *WINDOW;

  if (!(lbl_803753B0 & EVENT_SILENT)) {
    WINDOW = new Ctor801D6884(0x40, 0x10, 0xA);
#ifndef __MWERKS__
    if (WINDOW == NULL) return;
#endif
    WINDOW->ID = REPORT_WINDOW;
    WINDOW->DRAW_FLAGS |= 0x10;
    WINDOW->MOVE_TICKS = 8;
    WindowAdd(BASES_LIST_OF(PROC), WINDOW);
    WindowFadeIn(PROC, WINDOW, (void *)1);
  }
}
}
#pragma pop

// the talk before the window
void BasesReportTalkBegin(Proc802B0BB8 *PROC) {
  MAKE_CHAPTER_KEY(REPORT_KEY_BEGIN, REPORT_KEY_BEGIN_IS_SET, "MS_\077\077_REPO_BEGIN", "MS_%02d_REPO_BEGIN");
  TalkOpen(REPORT_KEY_BEGIN, PROC);
}

// loads the pictures of the base
void BasesReportLoadPictures(BasesReportProc *PROC) {
  PROC->W.MODULE = (struct Hdr80375060 *)ModuleLoad((const char *)BasesRectsGetPath());
  BasesPicturesLoad();
  lbl_803753B0 &= ~EVENT_SILENT;
}

// every frame: draws the window, and start asks whether to skip the talk
void BasesReportDraw(BasesListProc *PROC) {
  s32 HELD;

  WindowsDraw(PROC);
  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_START) {
    EventCancelOpen((sptr)PROC);
  }
}

// the script of the report
PORT_SECTION(".data") ProcWord BASES_REPORT_SCRIPT[42] = {
  0x00002003, (ProcWord)"BasesReportProc",
  0x00002004, (ProcWord)&BasesReportEnd,
  0x00002005, (ProcWord)&BasesReportDraw,
  0x00001001,
  0x0000200F, (ProcWord)&BasesReportLoadPictures,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000200F, (ProcWord)&BasesReportTalkBegin,
  0x00011001,
  0x0000200F, (ProcWord)&BasesReportOpenWindow,
  0x0000201A, (ProcWord)&BasesReportInput,
  0x0000200F, (ProcWord)&BasesReportCheckFallen,
  // somebody fell
  0x00021001,
  0x0000201A, (ProcWord)&BasesReportTalkFallen,
  0x0004100C,
  // nobody fell
  0x00031001,
  0x0000201A, (ProcWord)&BasesReportTalkNobodyFell,
  0x00041001,
  0x0000200F, (ProcWord)&BasesReportTalkEnd,
  0x00052010, (ProcWord)&FadeIsBlack,
  0x00052010, (ProcWord)&FadeIsRunning,
  0x00001108,
  0x00051001,
  0x0000200F, (ProcWord)&TalkClose,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x00000000, 0x00000000
};
