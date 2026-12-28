#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/float_consts.h"
#include "game/game_new.h"
#include "game/map/map_grids.h"
#include "game/system/proc_commands.h"
#include "game/menu/prompt_menu.h"
#include "game/gfx/fade_modes.h"
#include "game/event/rect_record.h"
#include "game/map/build_event_scripts.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/menu/question_menu_vtbl.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/event/pad_actor_work.h"
#include "game/event/button_act_work.h"
#include "game/event/arrow_bounce_work.h"
#include "game/event/lesson_take_pad_script.h"
#include "game/event/lesson_menu_work.h"
#include "game/map/build_event_skip_script.h"
#include "game/map/build_tbox_script.h"
#include "game/map/build_tbox_work.h"
#include "game/native_vtbl.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/script/event_vm_threads.h"
#include "game/ai/ai_state.h"
#include "game/event/lesson_menu_object.h"
#include "game/menu/prompt_answers.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/script/vm_record.h"
#include "game/event/lesson_choice.h"
#include "game/proto/text_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/script_functions_apart.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/event_functions.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/menu_base_slots.h"
#include "game/proto/menu_providers.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/text_draw.h"
#include "game/proto/map_route.h"
#include "game/proto/menu.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/move_limit_view.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/fade.h"
#include "game/proto/popup.h"
#include "game/proto/event_runner.h"
#include "game/proto/arena.h"
#include "game/proto/map_cursor.h"
#include "game/proto/ai_search.h"
#include "game/proto/rect.h"
#include "game/proto/sally.h"
#include "game/proto/lesson.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bm_state.h"
#include "game/menu/menu_prompts.h"
#ifdef __MWERKS__
#include "game/event/lesson_choice_items.h"
// the original calls them without their argument
void BasesEnd(void);
struct BMapSallyProc *SallyOpen(Proc802B0BB8 *PARENT);
struct BasesMainProc *BasesOpen(Proc802B0BB8 *PARENT);
s32 CacheGetHeap(void);
void CacheSetHeap(s32 HEAP);
void CacheReleasePath(char *PATH);
void CacheAddFlags(char *PATH, s32 FLAGS);
f32 RectGet(struct T_80109490 *PICTURE, u8 VALUE);
#define UNUSED_ARGUMENT
#else
#include "game/proto/file_cache.h"
#include "game/proto/bases_main.h"
#define UNUSED_ARGUMENT 0
#include "game/screen/startup_prompt.h"
#endif

// the lessons of the guide: the script that shows one, the menu the player can open meanwhile, the presses it plays and the pictures
// it points with. behind them is another file, what the computer does with doors, chests and items (AiItem*)

#ifdef PORT_AURORA
#define BUS_CLOCK OS_BUS_CLOCK
#else
#define BUS_CLOCK (*(u32 *)0x800000F8)
u32 OSGetTick(void);
f64 sin(f64);
s32 strcmp(const char *, const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, u32);
#endif

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings before, between and after those this file uses, in the original's order. the function itself is stripped
static void tu_pool_lbl_8027E420(const char **P) {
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

// the process E_TutEvent, which runs the script of a lesson on a thread of its own
typedef struct ProcVmWork {
  char NAME[0x20];
  // the function NAME names in the symbol table, started on THREAD at the first tick when START is set
  VmFunc *FUNC;
  VmThread *THREAD;
  u8 START;
} ProcVmWork;
PROC_VIEW(ProcVm, ProcVmWork)

// a picture of a lesson (E_Rect), as far as the arrows move it
#ifdef __MWERKS__
typedef struct TutorialRectWork {
  u8 PAD[0x10];
  f32 X;
  f32 Y;
} TutorialRectWork;
PROC_VIEW(TutorialRectProc, TutorialRectWork)
#else
typedef T_80109490 TutorialRectProc;
#endif

PORT_C_BEGIN
void LessonStartAgain(ProcSel *PROC);
void LessonStop(void);
void LessonLeaveMap(ProcSel *PROC);
void LessonStartOut(void);
void LessonQuit(Proc802B0BB8 *PROCESS);
void TutInitializeUpdate(Proc802B0BB8 *PROCESS);
void TutInitializeAsk(Proc802B0BB8 *PROCESS);
void TutInitializeKill(void);
void TutInitializeStart(Proc802B0BB8 *PROCESS);
void MapHoldCursorUpdate(void);
void PadTestUpdate(Proc802B0BB8 *PROCESS);
void ButtonActFadeOut(ButtonActProc *PROC);
void PadActorKill(void);
void PadActorUpdate(PadActorProc *PROC);
void TutEventKill(void);
void TutEventInit(void);
void TutEventRun(ProcVm *PROC);
void TutEventUpdate(void);
void ArrowSwing(TutorialArrowProc *PROC);
void ArrowInit(TutorialArrowProc *PROC);
void ArrowKill(TutorialArrowProc *PROC);
void ArrowBounce(TutorialArrowProc *PROC);
PORT_C_END

#pragma force_active on
// a lesson. the script runs on every tick until it ends, meanwhile start opens the menu of the lesson
PORT_SECTION(".data") ProcWord TUT_EVENT_SCRIPT[11] = {
  0x00002003, (ProcWord)"E_TutEvent",
  0x00002005, (ProcWord)&TutEventUpdate,
  0x00002004, (ProcWord)&TutEventKill,
  0x0000200F, (ProcWord)&TutEventInit,
  0x0000201A, (ProcWord)&TutEventRun,
  0x00000000
};

// holds the game while a lesson shows something
PORT_SECTION(".data") ProcWord GAME_BIND_SCRIPT[5] = {
  0x54911001,
  0x00002003, (ProcWord)"E_Bind",
  0x0000100B,
  0x00000000
};

PORT_SECTION(".data") ProcWord PAD_ACTOR_SCRIPT[8] = {
  0x00002003, (ProcWord)"E_PadActor",
  0x54911001,
  0x00002004, (ProcWord)&PadActorKill,
  0x0000201A, (ProcWord)&PadActorUpdate,
  0x00000000
};

// the picture of a button that was pressed, for 10 ticks and 5 more to fade out
PORT_SECTION(".data") ProcWord BUTTON_ACT_SCRIPT[9] = {
  0x00002003, (ProcWord)"E_ButtonAct",
  0x000A101B,
  0x0000100B,
  0x0000200F, (ProcWord)&ButtonActFadeOut,
  0x0005101B,
  0x0000100B,
  0x00000000
};

PORT_SECTION(".data") ProcWord PAD_TEST_SCRIPT[3] = {
  0x0000201A, (ProcWord)&PadTestUpdate,
  0x00000000
};

// draws the way of a unit on the map until EndMapHoldCursor, and two ticks longer
PORT_SECTION(".data") ProcWord MAP_HOLD_CURSOR_SCRIPT[6] = {
  0x0000201A, (ProcWord)&MapHoldCursorUpdate,
  0x0002101B,
  0x0000201A, (ProcWord)&MapHoldCursorUpdate,
  0x00000000
};

// the texts of the lessons by Language
PORT_SECTION(".data") const char *LESSON_TEXT_PATHS[7] = {
  "mess/tut.m", "mess/tut.m", "mess/d_tut.m", "mess/f_tut.m", "mess/s_tut.m", "mess/i_tut.m", "mess/tut.m"
};

// three marks that do nothing, the scripts of the lessons look for them by their names
PORT_SECTION(".data") ProcWord TAIKI_TOKEN_SCRIPT[5] = {
  0x00002003, (ProcWord)"E_TaikiToken",
  0x00001007,
  0x0000100B,
  0x00000000
};

PORT_SECTION(".data") ProcWord TURN_TOKEN_SCRIPT[5] = {
  0x00002003, (ProcWord)"E_TurnToken",
  0x00001007,
  0x0000100B,
  0x00000000
};

PORT_SECTION(".data") ProcWord TURN_A_TOKEN_SCRIPT[5] = {
  0x00002003, (ProcWord)"E_TurnAToken",
  0x00001007,
  0x0000100B,
  0x00000000
};

// asks at the start of a game whether the player wants the lessons
PORT_SECTION(".data") ProcWord TUT_INITIALIZE_SCRIPT[13] = {
  0x00002003, (ProcWord)"TutInitialize",
  0x00002004, (ProcWord)&TutInitializeKill,
  0x0000200F, (ProcWord)&TutInitializeStart,
  0x000A1001,
  0x0000200F, (ProcWord)&TutInitializeAsk,
  0x0000201A, (ProcWord)&TutInitializeUpdate,
  0x00631001,
  0x00000000
};

PORT_SECTION(".data") ProcWord ARROW_BOUNCE_SCRIPT[10] = {
  0x00002003, (ProcWord)"Tut3SArrowUPAnimProc",
  0x0000100A,
  0x0000200F, (ProcWord)&ArrowInit,
  0x00002004, (ProcWord)&ArrowKill,
  0x0000201A, (ProcWord)&ArrowBounce,
  0x00000000
};

PORT_SECTION(".data") ProcWord ARROW_SWING_SCRIPT[10] = {
  0x00002003, (ProcWord)"Tut3SArrowABCAnimProc",
  0x0000100A,
  0x0000200F, (ProcWord)&ArrowInit,
  0x00002004, (ProcWord)&ArrowKill,
  0x0000201A, (ProcWord)&ArrowSwing,
  0x00000000
};

// the menu of a lesson: go on, end the lesson, start it again
#ifdef __MWERKS__
PORT_SECTION(".data") void *LESSON_MENU_CHOICES[4] = {&LESSON_GO_ON_CHOICE, &LESSON_QUIT_CHOICE, &LESSON_REPLAY_CHOICE, NULL};
#else
class Menu8029A810 : public Menu80290010 {
public:
  s32 v6(MenuProc *, MenuItemProc *) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE { return v6(MENU, ITEM); }
};

class Item8029A998 : public Item8028FF14 {
public:
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

class Item8029A944 : public Item8029A998 { public: char *v1() MENU_OVERRIDE; };
class Item8029A8F0 : public Item8029A998 { public: char *v1() MENU_OVERRIDE; };
class Item8029A89C : public Item8029A998 { public: char *v1() MENU_OVERRIDE; };

Menu8029A810 LESSON_MENU;
Item8029A944 LESSON_GO_ON_CHOICE;
Item8029A8F0 LESSON_QUIT_CHOICE;
Item8029A89C LESSON_REPLAY_CHOICE;
Item8028E4B4 *LESSON_MENU_CHOICES[4] = {&LESSON_GO_ON_CHOICE, &LESSON_QUIT_CHOICE, &LESSON_REPLAY_CHOICE, NULL};

PORT_C_ENTRY void port_open_80339E48(Proc802B0BB8 *PARENT) {
  port_menu_open(&LESSON_MENU, PARENT, 0);
}
#endif

PORT_SECTION(".data") ProcWord LESSON_TAKE_PAD_SCRIPT[4] = {
  0x0003100A,
  0x0000200F, (ProcWord)&LessonTakePad,
  0x00000000
};

// the process of the menu. its labels are the choices (LessonChoice)
PORT_SECTION(".data") ProcWord LESSON_MENU_SCRIPT[39] = {
  0x00002003, (ProcWord)"E_TI",
  0x54911001,
  0x0000100A,
  0x0000200F, (ProcWord)&LessonMenuOpen,
  0x0000100A,
  0x0000200F, (ProcWord)&LessonMenuChoose,
  // LESSON_QUIT
  0x00011001,
  0x00032102, 0x0000010A,
  0x00001104,
  0x0000200F, (ProcWord)&LessonQuit,
  0x0000100A,
  0x0000200F, (ProcWord)&LessonStartOut,
  0x0000100A,
  0x0063100C,
  // LESSON_REPLAY
  0x00021001,
  0x00032102, 0x0000010A,
  0x00001104,
  0x0000200F, (ProcWord)&LessonLeaveMap,
  0x0000100A,
  0x0000200F, (ProcWord)&LessonStop,
  0x0000100A,
  0x0000200F, (ProcWord)&LessonStartAgain,
  0x0063100C,
  // LESSON_GO_ON
  0x00001001,
  // LESSON_MENU_CANCELLED
  0x00631001,
  0x0000200F, (ProcWord)&LessonMenuEnd,
  0x0004100A,
  0x00000000
};

// starts the script function NAME on the thread of the lessons
static inline void start_lesson(const char *NAME) {
  ProcVm *PROC = PROC_VIEW_OF(ProcVm, ProcStart(TUT_EVENT_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_HIGH));
  strncpy(PROC->W.NAME, NAME, 0x20);
  PROC->W.FUNC = (VmFunc *)IdentFind(PROC->W.NAME);
  PROC->W.START = 1;
  PROC->W.THREAD = &lbl_8032A060;
}

// "again" of the menu: the same lesson from its start
void LessonStartAgain(ProcSel *PROC) {
  VmClearThread(&lbl_8032A060);
  ProcEndByName("E_CP_PhaseMain");
  if (IdentFind(PROC->W.NAME) != 0) {
    start_lesson(PROC->W.NAME);
  }
}

void LessonStop(void) {
  ProcEndScript(TUT_EVENT_SCRIPT);
}

void LessonLeaveMap(ProcSel *PROC) {
  MapEventsEndAll(PROC);
  strcpy(PROC->W.NAME, ((ProcVm *)ProcFind(TUT_EVENT_SCRIPT))->W.NAME);
  BMFreeMap(&lbl_8033A708, PROC);
}

// "quit" of the menu: the script function TutorialOut leads back to the guide
#pragma push
#pragma opt_common_subs off
void LessonStartOut(void) {
  VmClearThread(&lbl_8032A060);
  ProcEndByName("E_CP_PhaseMain");
  if (IdentFind("TutorialOut") != 0) {
    start_lesson("TutorialOut");
  }
}
#pragma pop

void LessonQuit(Proc802B0BB8 *PROCESS) {
  MapEventsEndAll(PROCESS);
  ProcEndScript(TUT_EVENT_SCRIPT);
  BMFreeMap(&lbl_8033A708, PROCESS);
}

PORT_C_BEGIN
u8 vm_GetTutorial(void);
void vm_Config_TutSet_sfx_vol(u8 LEVEL);
u8 vm_Config_TutGet_sfx_vol(void);
void vm_Config_TutSet_XinfoPage(u8 PAGE);
void vm_Config_TutSet_otheridoshowing(s32 ON);
void vm_Config_TutSet_terInfo(s32 ON);
void vm_Config_TutSet_unitInfo(s32 ON);
void vm_Config_Tutorial(void);
s32 vm_TutorialInitialize(void);
s32 vm_TutorialBasesDelete(void);
s32 vm_TutorialBasesCreate(void);
s32 vm_TutorialSallyDelete(void);
s32 vm_TutorialSallyCreate(void);
s32 vm_TutorialForget(s32 LESSON);
s32 vm_TutorialLearn(s32 LESSON);
s32 vm_TutorialLock(s32 LESSON);
s32 vm_TutorialUnlock(s32 LESSON);
s32 vm_turnatk(void);
s32 vm_turntk(void);
s32 vm_taikitk(void);
s32 vm_TutCmbMessFree(void);
s32 vm_TutCmbMessLoad(char *SCRIPTS);
s32 vm_ArcFree(char *PATH);
s32 vm_ArcLoad(const char *PATH);
s32 vm__tr(void);
s32 vm__tt(char *KEY);
s32 vm_TutShow(char *KEY);
s32 vm_EndMapHoldCursor(void);
s32 vm_BeginMapHoldCursor(void);
s32 vm__pa(s8 *PRESSES);
s32 vm_GameUnbind(void);
s32 vm_GameBind(void);
s32 vm__bmsini(void);
s32 vm__seqini(void);
u8 vm_QueryLesson(char *NAME);
s32 vm_TutorialCall(char *NAME);
void vm_Tut3SArrowCAAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE);
void vm_Tut3SArrowBCAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE);
void vm_Tut3SArrowABAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE);
void vm_Tut3SArrowDAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE);
void vm_Tut3SArrowUAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE);
PORT_C_END

// the script calls of the lessons
void LessonAddCalls(void) {
  VmAddBuiltin("GameBind", (sptr)vm_GameBind, 0);
  VmAddBuiltin("GameUnbind", (sptr)vm_GameUnbind, 0);
  VmAddBuiltin("TutorialCall", (sptr)vm_TutorialCall, 1);
  VmAddBuiltin("QueryLesson", (sptr)vm_QueryLesson, 1);
  VmAddBuiltin("BeginMapHoldCursor", (sptr)vm_BeginMapHoldCursor, 0);
  VmAddBuiltin("EndMapHoldCursor", (sptr)vm_EndMapHoldCursor, 0);
  VmAddBuiltin("_pa", (sptr)vm__pa, 1);
  VmAddBuiltin("_tt", (sptr)vm__tt, 1);
  VmAddBuiltin("_tr", (sptr)vm__tr, 0);
  VmAddBuiltin("Config_Tutorial", (sptr)vm_Config_Tutorial, 0);
  VmAddBuiltin("Config_TutSet_unitInfo", (sptr)vm_Config_TutSet_unitInfo, 1);
  VmAddBuiltin("Config_TutSet_terInfo", (sptr)vm_Config_TutSet_terInfo, 1);
  VmAddBuiltin("Config_TutSet_otheridoshowing", (sptr)vm_Config_TutSet_otheridoshowing, 1);
  VmAddBuiltin("Config_TutSet_XinfoPage", (sptr)vm_Config_TutSet_XinfoPage, 1);
  VmAddBuiltin("Config_TutGet_sfx_vol", (sptr)vm_Config_TutGet_sfx_vol, 0);
  VmAddBuiltin("Config_TutSet_sfx_vol", (sptr)vm_Config_TutSet_sfx_vol, 1);
  VmAddBuiltin("GetTutorial", (sptr)vm_GetTutorial, 0);
  VmAddBuiltin("CmLoadScript", (sptr)vm_CmLoadScript, 1);
  VmAddBuiltin("CmFreeScript", (sptr)vm_CmFreeScript, 0);
  VmAddBuiltin("CmSleepScript", (sptr)vm_CmSleepScript, 1);
  VmAddBuiltin("CmWakeupScripts", (sptr)vm_CmWakeupScripts, 0);
  VmAddBuiltin("_seqini", (sptr)vm__seqini, 0);
  VmAddBuiltin("_bmsini", (sptr)vm__bmsini, 0);
  VmAddBuiltin("ArcLoad", (sptr)vm_ArcLoad, 1);
  VmAddBuiltin("ArcFree", (sptr)vm_ArcFree, 1);
  VmAddBuiltin("TutCmbMessLoad", (sptr)vm_TutCmbMessLoad, 1);
  VmAddBuiltin("TutCmbMessFree", (sptr)vm_TutCmbMessFree, 0);
  VmAddBuiltin("TutorialInitialize", (sptr)vm_TutorialInitialize, 0);
  VmAddBuiltin("TutorialSallyCreate", (sptr)vm_TutorialSallyCreate, 0);
  VmAddBuiltin("TutorialSallyDelete", (sptr)vm_TutorialSallyDelete, 0);
  VmAddBuiltin("TutorialBasesCreate", (sptr)vm_TutorialBasesCreate, 0);
  VmAddBuiltin("TutorialBasesDelete", (sptr)vm_TutorialBasesDelete, 0);
  VmAddBuiltin("TutorialUnlock", (sptr)vm_TutorialUnlock, 1);
  VmAddBuiltin("TutorialLock", (sptr)vm_TutorialLock, 1);
  VmAddBuiltin("TutorialLearn", (sptr)vm_TutorialLearn, 1);
  VmAddBuiltin("TutorialForget", (sptr)vm_TutorialForget, 1);
  VmAddBuiltin("taikitk", (sptr)vm_taikitk, 0);
  VmAddBuiltin("turntk", (sptr)vm_turntk, 0);
  VmAddBuiltin("turnatk", (sptr)vm_turnatk, 0);
  VmAddBuiltin("TutShow", (sptr)vm_TutShow, 1);
  VmAddBuiltin("CreateNoticeFrame", (sptr)vm_CreateNoticeFrame, 4);
  VmAddBuiltin("CreateNoticeLFrame", (sptr)vm_CreateNoticeLFrame, 7);
  VmAddBuiltin("DeleteNoticeFrame", (sptr)vm_DeleteNoticeFrame, 0);
  VmAddBuiltin("Tut3SArrowUAnim", (sptr)vm_Tut3SArrowUAnim, 3);
  VmAddBuiltin("Tut3SArrowDAnim", (sptr)vm_Tut3SArrowDAnim, 3);
  VmAddBuiltin("Tut3SArrowABAnim", (sptr)vm_Tut3SArrowABAnim, 3);
  VmAddBuiltin("Tut3SArrowBCAnim", (sptr)vm_Tut3SArrowBCAnim, 3);
  VmAddBuiltin("Tut3SArrowCAAnim", (sptr)vm_Tut3SArrowCAAnim, 3);
}

// script call GetTutorial: whether the player wants the lessons
PORT_C_ENTRY u8 vm_GetTutorial(void) {
  return lbl_8033A708.OPT.F.LESSONS_OFF == 0;
}

// script call Config_TutSet_sfx_vol
PORT_C_ENTRY void vm_Config_TutSet_sfx_vol(u8 LEVEL) {
  lbl_8033A708.EFFECT_VOLUME = LEVEL;
  SettingsApply(&lbl_8033A708.SETTINGS);
}

// script call Config_TutGet_sfx_vol
PORT_C_ENTRY u8 vm_Config_TutGet_sfx_vol(void) {
  return lbl_8033A708.EFFECT_VOLUME;
}

// script call Config_TutSet_XinfoPage: the page the status screen opens with
PORT_C_ENTRY void vm_Config_TutSet_XinfoPage(u8 PAGE) {
  lbl_8033A708.STATUS_PAGE = PAGE;
}

// script call Config_TutSet_otheridoshowing
PORT_C_ENTRY void vm_Config_TutSet_otheridoshowing(s32 ON) {
  Glb8033A708 *STATE = &lbl_8033A708;
  if (ON == 1) {
    STATE->OPT.F.REACH_AT_CURSOR_OFF = 1;
  } else {
    STATE->OPT.F.REACH_AT_CURSOR_OFF = 0;
  }
}

// script call Config_TutSet_terInfo: the panel with the terrain
PORT_C_ENTRY void vm_Config_TutSet_terInfo(s32 ON) {
  Glb8033A708 *STATE = &lbl_8033A708;
  if (ON == 1) {
    STATE->OPT.F.TERRAIN_WINDOW_OFF = 1;
  } else {
    STATE->OPT.F.TERRAIN_WINDOW_OFF = 0;
  }
}

// script call Config_TutSet_unitInfo: the panel with the unit under the cursor
PORT_C_ENTRY void vm_Config_TutSet_unitInfo(s32 ON) {
  Glb8033A708 *STATE = &lbl_8033A708;
  if (ON == 1) {
    STATE->OPT.F.UNIT_WINDOW_OFF = 1;
  } else {
    STATE->OPT.F.UNIT_WINDOW_OFF = 0;
  }
}

// script call Config_Tutorial: the options every lesson is played with, whatever the player has set
PORT_C_ENTRY void vm_Config_Tutorial(void) {
  Glb8033A708 *const STATE = &lbl_8033A708;
  STATE->OPT.F.ANIMATION = 1;
  STATE->OPT.F.GAME_SPEED = 0;
  STATE->OPT.F.TEXT_SPEED = 1;
  STATE->OPT.F.TERRAIN_WINDOW_OFF = 0;
  STATE->OPT.F.UNIT_WINDOW_OFF = 0;
  STATE->OPT.F.OPT_F = 0;
  STATE->OPT.F.COMBAT_WINDOW = COMBAT_WINDOW_SIMPLE;
  STATE->OPT.F.OPT_H = 0;
  STATE->OPT.F.OPT_I = 0;
  STATE->OPT.F.CONTROL_INFO = 2;
  STATE->OPT.F.LESSONS_OFF = 0;
  STATE->OPT.F.CAMERA_UP_DOWN_SWAPPED = 0;
  STATE->OPT.F.CAMERA_LEFT_RIGHT_SWAPPED = 0;
  STATE->OPT.F.AUTO_CURSOR_OFF = 0;
  STATE->OPT.F.AUTO_TURN_END_OFF = 1;
  STATE->OPT.F.UNITS_KEEP_DIRECTION = 1;
  STATE->OPT.F.ARCHIVES_OFF = 0;
  STATE->GRID_ALPHA = 0x14;
  STATE->STATUS_PAGE = 0;
  STATE->STATUS_UNIT = 0;
  STATE->LIST_PAGE = 0;
  STATE->LIST_SORT = 0;
  STATE->LIST_UNIT = 0;
  STATE->DIFFICULTY = DIFFICULTY_HARD;
}

// script call TutorialInitialize
PORT_C_ENTRY s32 vm_TutorialInitialize(void) {
  ProcStartBlocking(TUT_INITIALIZE_SCRIPT, EventGetParent());
  VmYield();
  return 1;
}

// the answer to the question about the lessons. without them the hero says what the player misses
void TutInitializeUpdate(Proc802B0BB8 *PROCESS) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    lbl_8033A708.OPT.F.LESSONS_OFF = 0;
    TalkContinueForScript("MESS_NEED_TUTORIAL");
    break;
  case PROMPT_NO:
    lbl_8033A708.OPT.F.LESSONS_OFF = 1;
    TalkResume();
    break;
  }
  ProcWake(PROCESS);
}

// "yes" and "no" below the question, in the middle of the screen
#pragma push
#pragma cplusplus on
#include "game/menu/menu_prompts.h"
extern "C" void TutInitializeAsk(Proc802B0BB8 *PROCESS) {
#ifdef __MWERKS__
  PromptMenu8013CABC *PROMPT;
  s32 i;
  Item8029BBF4 *ANSWER;

  PROMPT = (PromptMenu8013CABC *)PromptNewSmall("MT_NEED", "MT_NNEED");
  PROMPT->WIDTH = 0x160;
  PROMPT->HEIGHT = 0x20;
  PROMPT->ROW_HEIGHT = 0x20;
  PROMPT->X = 0x80;
  PROMPT->Y = 0xF0;
  PROMPT->DEPTH = 10.0f;
  PROMPT->SHOW_PANEL = 1;
  for (i = 0; ((Menu8028E500 *)PROMPT)->v15(i) != NULL; i++) {
    ANSWER = (Item8029BBF4 *)((Menu8028E500 *)PROMPT)->v15(i);
    ANSWER->set_color(2);
    ANSWER->clear_flags(PROMPT_TEXT_SHADOW | PROMPT_TEXT_OUTLINE);
  }
  MenuOpen(PROMPT, PROCESS, 0);
#else
  port_tutorial_choices_start(PROCESS);
#endif
}
#pragma pop

void TutInitializeKill(void) {
  lbl_803753B0 &= ~TALK_NOT_LOGGED;
}

void TutInitializeStart(Proc802B0BB8 *PROCESS) {
  lbl_803753B0 |= TALK_NOT_LOGGED;
  TalkOpen("MESS_INITIALIZE_TUTORIAL", PROCESS);
}

// script call TutorialBasesDelete
PORT_C_ENTRY s32 vm_TutorialBasesDelete(void) {
  BasesEnd(UNUSED_ARGUMENT);
  return 1;
}

// script call TutorialBasesCreate
PORT_C_ENTRY s32 vm_TutorialBasesCreate(void) {
  BasesOpen(ProcFindByName("E_BMapPlph"));
  return 1;
}

// script call TutorialSallyDelete
PORT_C_ENTRY s32 vm_TutorialSallyDelete(void) {
  SallyClose();
  return 1;
}

// script call TutorialSallyCreate
PORT_C_ENTRY s32 vm_TutorialSallyCreate(void) {
  SallyOpen(ProcFindByName("E_BMapPlph"));
  return 1;
}

// script call TutorialForget: the lesson counts as not yet played
PORT_C_ENTRY s32 vm_TutorialForget(s32 LESSON) {
  UnitClrSkill((u32 *)lbl_8033A708.LESSONS_READ, LESSON);
  return 1;
}

// script call TutorialLearn: the lesson has been played
PORT_C_ENTRY s32 vm_TutorialLearn(s32 LESSON) {
  SkillSetAdd((u32 *)lbl_8033A708.LESSONS_READ, LESSON);
  return 1;
}

// script call TutorialLock: the guide doesn't show the lesson
PORT_C_ENTRY s32 vm_TutorialLock(s32 LESSON) {
  UnitClrSkill((u32 *)lbl_8033A708.LESSONS_LISTED, LESSON);
  return 1;
}

// script call TutorialUnlock
PORT_C_ENTRY s32 vm_TutorialUnlock(s32 LESSON) {
  SkillSetAdd((u32 *)lbl_8033A708.LESSONS_LISTED, LESSON);
  return 1;
}

// script call turnatk
PORT_C_ENTRY s32 vm_turnatk(void) {
  ProcStart(TURN_A_TOKEN_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  return 1;
}

// script call turntk
PORT_C_ENTRY s32 vm_turntk(void) {
  ProcStart(TURN_TOKEN_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  return 1;
}

// script call taikitk
PORT_C_ENTRY s32 vm_taikitk(void) {
  ProcStart(TAIKI_TOKEN_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  return 1;
}

// script call TutCmbMessFree
PORT_C_ENTRY s32 vm_TutCmbMessFree(void) {
  CacheReleasePath((char *)LESSON_TEXT_PATHS[(u8)SYSTEM_RECORD.langS]);
  vm_CmFreeScript();
  return 1;
}

// script call TutCmbMessLoad: the scripts of the lessons and their texts, in the last heap
PORT_C_ENTRY s32 vm_TutCmbMessLoad(char *SCRIPTS) {
  s32 HEAP = CacheGetHeap(UNUSED_ARGUMENT);
  CacheSetHeap((s8)ArenaGetHeap());
  vm_CmLoadScript(SCRIPTS);
  CacheAddFlags(SCRIPTS, 4);
  ModuleLoad(LESSON_TEXT_PATHS[(u8)SYSTEM_RECORD.langS]);
  CacheAddFlags((char *)LESSON_TEXT_PATHS[(u8)SYSTEM_RECORD.langS], 4);
  CacheSetHeap(HEAP);
  return 1;
}

// script call ArcFree
PORT_C_ENTRY s32 vm_ArcFree(char *PATH) {
  CacheReleasePath(PATH);
  return 1;
}

// script call ArcLoad
PORT_C_ENTRY s32 vm_ArcLoad(const char *PATH) {
  ModuleLoad(PATH);
  return 1;
}

// script call _tr
PORT_C_ENTRY s32 vm__tr(void) {
  TalkResumeAtOnce();
  return 1;
}

// script call _tt: says a message, in the talk that runs or in a new one
PORT_C_ENTRY s32 vm__tt(char *KEY) {
  if (ProcFindByName("E_Talk") != NULL) {
    TalkContinue(KEY);
    return 1;
  }
  TalkOpen(KEY, 0);
  return 1;
}

// script call TutShow
PORT_C_ENTRY s32 vm_TutShow(char *KEY) {
  PopupOpen(KEY, 0);
  return 1;
}

// script call EndMapHoldCursor
PORT_C_ENTRY s32 vm_EndMapHoldCursor(void) {
  ProcWakeScript(MAP_HOLD_CURSOR_SCRIPT);
  return 0;
}

// script call BeginMapHoldCursor
PORT_C_ENTRY s32 vm_BeginMapHoldCursor(void) {
  ProcStart(MAP_HOLD_CURSOR_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_LOW);
  return 0;
}

void MapHoldCursorUpdate(void) {
  MapCursorDraw();
}

PORT_C_BEGIN
extern Proc802B0BB8 *PROC_TOP;
PORT_C_END
void ProcKeepTop(Proc802B0BB8 *PROCESS);

// the process that holds what a script starts: the last one below the map, a phase of the computer or the game that nothing holds
Proc802B0BB8 *ProcFindTop(void) {
  Proc802B0BB8 *TOP;

  PROC_TOP = 0;
  if ((TOP = ProcFindByName("E_BMapPlph")) == 0 &&
      (TOP = ProcFindByName("E_CP_PhaseMain")) == 0 &&
      (TOP = ProcFindByName("E_BMapMain")) == 0) {
    TOP = ProcFindByName("GameController");
  }
  ProcForTree(TOP, ProcKeepTop);
  return PROC_TOP != 0 ? PROC_TOP : TOP;
}

// keeps PROCESS when nothing holds it and each one above it is held by the one below
void ProcKeepTop(Proc802B0BB8 *PROCESS) {
  Proc802B0BB8 *FOUND;
  if (PROCESS->HOLD != 0) {
    return;
  }
  FOUND = PROCESS;
  for (;;) {
    // below 8 it is a priority and no process
    if ((uptr)PROCESS->PARENT < 0x400) {
      break;
    }
    if (!(PROCESS->FLAGS & PROC_HOLDS_PARENT)) {
      return;
    }
    PROCESS = PROCESS->PARENT;
  }
  PROC_TOP = FOUND;
}

// a test in the debug menu: a picture of the pad
void PadTestOpen(void *PARENT) {
  RectOpen((sptr)"RID_TUT", ProcStartBlocking(PAD_TEST_SCRIPT, (Proc802B0BB8 *)PARENT));
}

// a picture that runs, by its name
static inline Proc802B0BB8 *find_picture(const char *NAME) {
  return (Proc802B0BB8 *)RectFind((char *)NAME);
}

static inline void show_button(Proc802B0BB8 *PROCESS, const char *PICTURE) {
  ButtonActProc *PROC = PROC_VIEW_OF(ButtonActProc, ProcStart(BUTTON_ACT_SCRIPT, PROCESS));
  PROC->W.RECT = (struct T_80109490 *)RectOpen((sptr)PICTURE, PROC);
  RectFadeIn((u8 *)PROC->W.RECT, 5);
}

// shows each button that is pressed on the picture of the pad. l, r and a end it
void PadTestUpdate(Proc802B0BB8 *PROCESS) {
  u32 PRESSED;

  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((PRESSED & PAD_ANY_UP) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_U");
  }
  if ((PRESSED & PAD_ANY_DOWN) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_D");
  }
  if ((PRESSED & PAD_ANY_LEFT) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_L");
  }
  if ((PRESSED & PAD_ANY_RIGHT) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_R");
  }
  if ((PRESSED & PAD_KEY_A) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_A");
  }
  if ((PRESSED & PAD_KEY_B) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_B");
  }
  if ((PRESSED & PAD_KEY_X) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_X");
  }
  if ((PRESSED & PAD_KEY_Y) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_Y");
  }
  if ((PRESSED & PAD_KEY_Z) && find_picture("RID_TUT") != NULL) {
    show_button(PROCESS, "RID_PAD_Z");
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 0.0f, 1.0f);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  // "l+r+a ends it"
  TextQueue(0x32, 0x154, 1, "\202k\201{\202q\201{\202`\202\305\217I\227\271\202\265\202\334\202\267");
  if (PLAYER_PAD->held == (PAD_KEY_L | PAD_KEY_R | PAD_KEY_A)) {
    ProcWake(PROCESS);
  }
}

void ButtonActFadeOut(ButtonActProc *PROC) {
  RectFadeOut((u8 *)PROC->W.RECT, 5);
}

static inline void release_buttons(s32 NONE) {
  PLAYER_PAD->prev = NONE;
  PLAYER_PAD->held = NONE;
  PLAYER_PAD->trig = NONE;
  PLAYER_PAD->rep = NONE;
  PLAYER_PAD->status->stickX = NONE;
  PLAYER_PAD->status->stickY = NONE;
  PLAYER_PAD->status->substickX = NONE;
  PLAYER_PAD->status->substickY = NONE;
  PLAYER_PAD->status->triggerLeft = NONE;
  PLAYER_PAD->status->triggerRight = NONE;
}

// script call _pa: plays recorded presses, a character for each
PORT_C_ENTRY s32 vm__pa(s8 *PRESSES) {
  PadActorProc *PROC = PROC_VIEW_OF(PadActorProc, ProcStart(PAD_ACTOR_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_HIGH));
  PROC->W.NEXT = PRESSES;
  PROC->W.F34 = 0;
  PROC->W.TICKS = 16;
  PROC->W.WAIT = 1;
  release_buttons(0);
  return 1;
}

void PadActorKill(void) {
  lbl_803753B0 &= ~EVENT_PLAYER_PAD;
  lbl_803753B0 |= EVENT_RECORDED_PAD;
  release_buttons(0);
}

static inline void press_buttons(s32 BUTTONS) {
  PLAYER_PAD->prev = 0;
  PLAYER_PAD->held = BUTTONS;
  PLAYER_PAD->trig = BUTTONS;
  PLAYER_PAD->rep = BUTTONS;
}

// the next press when the last one had its ticks. the directions are the digits around the 5 of a number pad
#pragma push
#pragma opt_propagation off
void PadActorUpdate(PadActorProc *PROC) {
  s32 BUTTONS = 0;

  lbl_803753B0 |= EVENT_PLAYER_PAD;
  lbl_803753B0 &= ~EVENT_RECORDED_PAD;
  PROC->W.WAIT--;
  release_buttons(BUTTONS);
  if (PROC->W.WAIT == 0) {
    for (;;) {
      switch (*PROC->W.NEXT++) {
      case '1':
        BUTTONS = PAD_ANY_DOWN | PAD_ANY_LEFT;
        break;
      case '2':
        BUTTONS = PAD_ANY_DOWN;
        break;
      case '3':
        BUTTONS = PAD_ANY_DOWN | PAD_ANY_RIGHT;
        break;
      case '4':
        BUTTONS = PAD_ANY_LEFT;
        break;
      case '6':
        BUTTONS = PAD_ANY_RIGHT;
        break;
      case '7':
        BUTTONS = PAD_ANY_UP | PAD_ANY_LEFT;
        break;
      case '8':
        BUTTONS = PAD_ANY_UP;
        break;
      case '9':
        BUTTONS = PAD_ANY_UP | PAD_ANY_RIGHT;
        break;
      case 'A':
        BUTTONS = PAD_KEY_A;
        break;
      case 'B':
        BUTTONS = PAD_KEY_B;
        break;
      case 'X':
        BUTTONS = PAD_KEY_X;
        break;
      case 'Y':
        BUTTONS = PAD_KEY_Y;
        break;
      case 'Z':
        BUTTONS = PAD_KEY_Z;
        break;
      case 'L':
        BUTTONS = PAD_KEY_L;
        break;
      case 'R':
        BUTTONS = PAD_KEY_R;
        break;
      case 'S':
        BUTTONS = PAD_KEY_START;
        break;
      // from here on twice the ticks for a press, and half of them
      case '>':
        PROC->W.TICKS <<= 1;
        continue;
      case '<':
        PROC->W.TICKS >>= 1;
        continue;
      case '_':
        break;
      case '\0':
        BUTTONS = PAD_KEY_LEFT | PAD_KEY_RIGHT | PAD_KEY_DOWN | PAD_KEY_UP;
        break;
      }
      break;
    }
    PROC->W.WAIT = PROC->W.TICKS;
    press_buttons(BUTTONS);
    if (*PROC->W.NEXT == 0) {
      ProcWake(PROC_OF(PROC));
    }
  }
}
#pragma pop

// script call GameUnbind
PORT_C_ENTRY s32 vm_GameUnbind(void) {
  ProcEndScript(GAME_BIND_SCRIPT);
  return 1;
}

// script call GameBind: holds the game until GameUnbind
PORT_C_ENTRY s32 vm_GameBind(void) {
  Proc802B0BB8 *TOP;

  PROC_TOP = NULL;
  TOP = ProcFindByName("E_BMapPlph");
  if (TOP == NULL) {
    TOP = ProcFindByName("E_CP_PhaseMain");
    if (TOP == NULL) {
      TOP = ProcFindByName("E_BMapMain");
      if (TOP == NULL) {
        TOP = ProcFindByName("GameController");
      }
    }
  }
  ProcForTree(TOP, ProcKeepTop);
  ProcStartBlocking(GAME_BIND_SCRIPT, PROC_TOP ? PROC_TOP : TOP);
  return 1;
}

// script call _bmsini
PORT_C_ENTRY s32 vm__bmsini(void) {
  BMInitLesson((u8 *)&lbl_8033A708);
  return 1;
}

// ends whatever a lesson has started
static inline void end_lesson_processes(void) {
  ProcEndByName("E_Talk");
  ProcEndByName("E_Rect");
  ProcEndByName("E_PadActor");
  ProcEndByName("E_BMapPlph");
  ProcEndByName("E_CP_PhaseMain");
  ProcEndByName("E_PhaseChange");
  vm_DeleteNoticeFrame();
  MoveLimitViewClose();
  CommandPlatesClear();
  UnitsFreeModels();
}

// script call _seqini: the map is ready for the next step of a lesson
PORT_C_ENTRY s32 vm__seqini(void) {
  Proc802B0BB8 *MAP_PROC;

  lbl_803753B0 |= TALK_NOT_LOGGED | EVENT_RECORDED_PAD | EVENT_SUSPENDED;
  lbl_803753B0 &= ~EVENT_PLAYER_PAD;
  MAP_PROC = ProcFindByName("E_BMapMain");
  if (MAP_PROC != NULL) {
    ProcGoto(MAP_PROC, 4);
  }
  end_lesson_processes();
  return 1;
}

void LessonEndProcesses(void) {
  end_lesson_processes();
}

// script call QueryLesson: whether this lesson runs
PORT_C_ENTRY u8 vm_QueryLesson(char *NAME) {
  ProcVm *PROC;

  PROC = PROC_VIEW_OF(ProcVm, ProcFind(TUT_EVENT_SCRIPT));
  if (PROC == NULL) {
    return 0;
  }
  return strcmp(NAME, PROC->W.NAME) == 0;
}

// script call TutorialCall: starts a lesson
PORT_C_ENTRY s32 vm_TutorialCall(char *NAME) {
  ProcEndByName("E_CP_PhaseMain");
  if (IdentFind(NAME) == 0) {
    return 0;
  }
#ifndef __MWERKS__
  // a lesson that is played again has taken its map and units away, and the player had the pad for a tick before that. what was opened then
  // would look for them, so the phase and all below it stand still until the new lesson ends them with its first call (_seqini)
  Proc802B0BB8 *PHASE = ProcFindByName("E_BMapPlph");
  if (PHASE != NULL) {
    ProcFreeze(PHASE);
  }
#endif
  start_lesson(NAME);
  return 1;
}

Proc802B0BB8 *LessonFind(void) {
  return ProcFind(TUT_EVENT_SCRIPT);
}

void TutEventKill(void) {

}

void TutEventInit(void) {

}

void TutEventRun(ProcVm *PROC) {
  if (PROC->W.START != 0) {
    PROC->W.START = 0;
    VmEnter(PROC->W.THREAD, PROC->W.FUNC);
  }
  VmResumeThread(PROC->W.THREAD);
  if (VmGetResult() != 6) {
    ProcWake(PROC_OF(PROC));
  }
}

// start opens the menu of the lesson while its script waits and no picture fades
void TutEventUpdate(void) {
  u16 HELD;

  HELD = PLAYER_PAD->status->button;
  if (HELD & (PLAYER_PAD->raw ^ HELD) & PAD_KEY_START) {
    if (!((u16)(FadeGetFlags() | ForceFadeGetFlags()) & (FADE_RUNNING | FADE_IS_BLACK | FADE_IS_WHITE)) && (lbl_803753B0 & EVENT_SUSPENDED) &&
        !(lbl_803753B0 & EVENT_NO_SKIP) && (ProcFindByName("E_TI") == NULL)) {
      Proc802B0BB8 *MENU = ProcStart(LESSON_MENU_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_HIGH);
      MENU->LAYER = 0x7B;
    }
  }
}

#ifdef __MWERKS__
extern void *lbl_8028FF14[21];
extern void *lbl_80290010[35];
extern void *lbl_8029A810[35];
extern void *lbl_8029A89C[21];
extern void *lbl_8029A8F0[21];
extern void *lbl_8029A944[21];
extern void *lbl_8029A998[22];

// the static objects of the menu: every class of the chain sets its own table
static inline void make_choice(Obj80375D20 *CHOICE, void *TABLE) {
  CHOICE->vt = lbl_8028E4B4;
  CHOICE->vt = lbl_802905A8;
  CHOICE->vt = lbl_80290240;
  CHOICE->vt = lbl_8028FF14;
  CHOICE->vt = lbl_8029A998;
  CHOICE->vt = TABLE;
}

static inline void make_menu(Obj80339E48 *MENU) {
  MENU->vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  MENU->f0 = LESSON_MENU_CHOICES;
  MENU->vt = lbl_802905FC;
  MENU->vt = lbl_80290324;
  MENU->vt = lbl_80290010;
  MENU->fE = 0;
  MENU->f10 = 0x46;
  MENU->vt = lbl_8029A810;
}
#endif

PORT_C_ENTRY void LessonMenuInitStatics(void) {
#ifdef __MWERKS__
  make_choice(&LESSON_GO_ON_CHOICE, lbl_8029A944);
  make_choice(&LESSON_QUIT_CHOICE, lbl_8029A8F0);
  make_choice(&LESSON_REPLAY_CHOICE, lbl_8029A89C);
  make_menu(&LESSON_MENU);
#else
  LESSON_MENU.LIST = LESSON_MENU_CHOICES;
  LESSON_MENU.CHOICES_X = 0;
  LESSON_MENU.CHOICES_Y = 0x46;
#endif
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const LessonMenuInitStatics__ctor = (void *)LessonMenuInitStatics;

#pragma push
#pragma cplusplus on
extern "C" {
// start closes the menu as b does
s32 LessonMenuStart(Menu8028E500 *MENU, MenuProc *CONTROL, MenuItemProc *CHOICE) {
  return MENU->v6(CONTROL, CHOICE);
}

s32 LessonMenuCancel(void) {
  SFXPlay("SFX_SYS_CANCEL1", 100);
  return MENU_SOUND_CANCEL | MENU_CLOSE;
}

#pragma push
#pragma force_active off
static void tu_pool_lbl_8027E420_5CB(const char **P) {
  P[0] = "SFX_SYS_ATT_WINDOW_OPEN1";
  P[1] = "SFX_SYS_ATT_WINDOW_CLOSE1";
  P[2] = "SFX_SYS_SELECT3";
  P[3] = "DefaultMenu";
  P[4] = "SFX_SYS_MISS1";
  P[5] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
}
#pragma pop

char *LessonReplayGetText(void) {
  return MessageGet("MTI_REPLAY");
}

#pragma push
#pragma force_active off
static void tu_pool_lbl_8027E420_64F(const char **P) {
  P[0] = "SFX_SYS_SELECT1";
  P[1] = "N/A";
  P[2] = "DefaultMenuItem";
  P[3] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
}
#pragma pop

// a on a choice: the process of the menu goes on at its label
s32 LessonChoicePick(void *CHOICE, MenuProc *MENU, MenuItemProc *ITEM) {
  LESSON_CHOICE = ITEM->W.SOURCE_INDEX;
  if (MENU->W.MODEL->v30() != NULL) {
    SFXPlay(MENU->W.MODEL->v30(), 100);
  }
  return MENU_SOUND_SELECT | MENU_CLOSE;
}

static inline s32 row_width(Menu8028E500 *MENU) { return MENU->v18(); }
static inline s16 row_height(Menu8028E500 *MENU) { return MENU->v20(); }

// draws a choice in the middle of its row
#pragma push
#pragma opt_dead_assignments off
void LessonChoiceDraw(Item802905A8 *CHOICE, MenuProc *MENU, MenuItemProc *ITEM) {
  s16 SIZE;
  s16 Y;
  f32 X;

  SIZE = row_height(MENU->W.MODEL);
  Y = ITEM->W.Y + ((SIZE - TextLineHeight(-1, 1.0f)) >> 1);
  SIZE = row_width(MENU->W.MODEL);
  X = (SIZE - TextWidth(CHOICE->v1(), -1, 1.0f)) / 2;
  CHOICE->v17(MENU);
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DSetText(CHOICE->v1());
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(1.0f);
  Gfx2DStateEnd();
}
#pragma pop

char *LessonQuitGetText(void) {
  return MessageGet("MTI_QUIT");
}

char *LessonGoOnGetText(void) {
  return MessageGet("MTI_CONT");
}
}
#pragma pop

// an arrow of the triangle of weapons that swings along its own direction
static inline void swing_arrow(char *NAME, s32 PERIOD, s32 AMPLITUDE, f32 X, f32 Y) {
  Proc802B0BB8 *PICTURE = find_picture(NAME);
  if (PICTURE != NULL) {
    TutorialArrowProc *PROC = PROC_VIEW_OF(TutorialArrowProc, ProcStart(ARROW_SWING_SCRIPT, PICTURE));
    PROC->W.PERIOD = PERIOD;
    PROC->W.AMPLITUDE = AMPLITUDE;
    PROC->W.DIR_X = X;
    PROC->W.DIR_Y = Y;
  }
}

// one that goes up and down
static inline void bounce_arrow(char *NAME, s32 PERIOD, s32 AMPLITUDE) {
  Proc802B0BB8 *PICTURE = find_picture(NAME);
  if (PICTURE != NULL) {
    TutorialArrowProc *PROC = PROC_VIEW_OF(TutorialArrowProc, ProcStart(ARROW_BOUNCE_SCRIPT, PICTURE));
    PROC->W.PERIOD = PERIOD;
    PROC->W.AMPLITUDE = AMPLITUDE;
  }
}

// script call Tut3SArrowCAAnim
PORT_C_ENTRY void vm_Tut3SArrowCAAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE) {
  swing_arrow(NAME, PERIOD, AMPLITUDE, 3.0f, -3.0f);
}

// script call Tut3SArrowBCAnim
PORT_C_ENTRY void vm_Tut3SArrowBCAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE) {
  swing_arrow(NAME, PERIOD, AMPLITUDE, -1.0f, 0.0f);
}

// script call Tut3SArrowABAnim
PORT_C_ENTRY void vm_Tut3SArrowABAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE) {
  swing_arrow(NAME, PERIOD, AMPLITUDE, 3.0f, 3.0f);
}

// script call Tut3SArrowDAnim
PORT_C_ENTRY void vm_Tut3SArrowDAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE) {
  bounce_arrow(NAME, PERIOD, AMPLITUDE);
}

// script call Tut3SArrowUAnim
PORT_C_ENTRY void vm_Tut3SArrowUAnim(char *NAME, s32 PERIOD, s32 AMPLITUDE) {
  bounce_arrow(NAME, PERIOD, -AMPLITUDE);
}

// the kinds of floats of fpclassify
static inline s32 float_kind(f32 X) {
  switch ((*(s32 *)&X) & 0x7F800000) {
  case 0x7F800000:
    if ((*(s32 *)&X) & 0x7FFFFF) {
      return 1;
    }
    return 2;
  case 0:
    if ((*(s32 *)&X) & 0x7FFFFF) {
      return 5;
    }
    return 3;
  }
  return 4;
}

static inline f32 square_root(f32 X) {
  if (X > 0.0f) {
    f64 VALUE = X;
    f64 GUESS = __frsqrte(VALUE);
    GUESS = 0.5 * GUESS * (3.0 - GUESS * GUESS * VALUE);
    GUESS = 0.5 * GUESS * (3.0 - GUESS * GUESS * VALUE);
    GUESS = 0.5 * GUESS * (3.0 - GUESS * GUESS * VALUE);
    return VALUE * GUESS;
  } else if (X < 0.0) {
    return __float_nan[0];
  } else if (float_kind(X) == 1) {
    return __float_nan[0];
  }
  return X;
}

#define PI 3.14159274f

static inline u32 milliseconds(void) {
  return OSGetTick() / ((BUS_CLOCK / 4) / 1000);
}

// swings around the place of the picture, half of AMPLITUDE to each side in the direction of the arrow
void ArrowSwing(TutorialArrowProc *PROC) {
  TutorialRectProc *PICTURE = PROC_VIEW_OF(TutorialRectProc, (PROC_OF(PROC))->PARENT);
  f32 LENGTH;
  f32 X;
  f32 Y;
  u32 NOW;
  f32 WAVE;
  f32 AT;
  f32 AMPLITUDE;

  LENGTH = square_root(PROC->W.DIR_X * PROC->W.DIR_X + PROC->W.DIR_Y * PROC->W.DIR_Y);
  X = PROC->W.DIR_X / LENGTH;
  Y = PROC->W.DIR_Y / LENGTH;
  NOW = milliseconds();
  AT = (f32)(NOW % PROC->W.PERIOD);
  WAVE = sin(PI * (AT / (f32)PROC->W.PERIOD));
  AMPLITUDE = PROC->W.AMPLITUDE;
  AT = AMPLITUDE * WAVE - 0.5f * AMPLITUDE;
  Y = AT * Y + PROC->W.Y;
  X = AT * X + PROC->W.X;
  PICTURE->W.X = X;
  PICTURE->W.Y = Y;
}

// keeps the place of the picture, which it gets back at the end
void ArrowInit(TutorialArrowProc *PROC) {
  Proc802B0BB8 *PICTURE = PROC_OF(PROC)->PARENT;
  PROC->W.X = RectGet((struct T_80109490 *)PICTURE, 0);
  PROC->W.Y = RectGet((struct T_80109490 *)PICTURE, 1);
}

void ArrowKill(TutorialArrowProc *PROC) {
  TutorialRectProc *PICTURE = PROC_VIEW_OF(TutorialRectProc, PROC_OF(PROC)->PARENT);
  f32 Y = PROC->W.Y;
  f32 X = PROC->W.X;
  PICTURE->W.X = X;
  PICTURE->W.Y = Y;
}

// from the place of the picture up to AMPLITUDE and back
void ArrowBounce(TutorialArrowProc *PROC) {
  TutorialRectProc *PICTURE;
  u32 NOW;
  f32 WAVE;
  f32 Y;

  PICTURE = PROC_VIEW_OF(TutorialRectProc, (PROC_OF(PROC))->PARENT);
  NOW = milliseconds();
  Y = (f32)(NOW % PROC->W.PERIOD);
  WAVE = (f32)sin(PI * (Y / (f32)PROC->W.PERIOD));
  WAVE = PROC->W.AMPLITUDE * WAVE;
  Y = PROC->W.Y;
  PICTURE->W.X = PROC->W.X;
  PICTURE->W.Y = Y + WAVE;
}

void AnswerClearFlags(Prompt80339EF0 *ANSWER, s32 FLAGS) {
  ANSWER->FLAGS = (u8)(ANSWER->FLAGS & ~FLAGS);
}

void AnswerSetColor(Prompt80339EF0 *ANSWER, s8 COLOR) {
  ANSWER->COLOR = COLOR;
}

#pragma push
#pragma force_active off
// the strings between the last one above and the ids of the items: this is where the next file of the original began
static void tu_pool_lbl_8027E420_69A(const char **P) {
  P[0] = "\000\000\000\000\000";
  P[1] = "-\000C\000B\000A\000\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o";
}
#pragma pop

// torch: the computer never uses it
u8 AiItemJackLight(Unit802BB9C4 *UNIT, s32 BAG_SLOT) {
  return 0;
}

// antitoxin: drinks it when poisoned, on the least dangerous tile the unit can move to
u8 AiItemDetoxDrug(Unit802BB9C4 *UNIT, s32 BAG_SLOT) {
  s16 X;
  s16 Y;
  if (UNIT->ST.POISON == 0) {
    return 0;
  }
  if (AiFindSafeTile(UNIT, &X, &Y)) {
    AiSetDecision(MIND_USE, X, Y, UNIT, X, Y, BAG_SLOT + 4, 0, 0);
  }
  return lbl_803353C0.done;
}

// holy water: the computer never uses it
u8 AiItemHolyWater(Unit802BB9C4 *UNIT, s32 BAG_SLOT) {
  return 0;
}

// door key: walks to the nearest door and opens it if it gets there. KEY_SLOT is the place in the bag, below 0 the unit
// opens it without a key
u8 AiItemDoorKey(Unit802BB9C4 *UNIT, s32 KEY_SLOT) {
  s16 X;
  s16 Y;
  s32 DOOR_X;
  s32 DOOR_Y;

  if (!(UNIT->FLAGS2 & UNIT_AI_OPENS_DOORS)) {
    return 0;
  }
  if (!(u8)AiFindDoor(UNIT, 0, &X, &Y)) {
    return 0;
  }
  AiMoveToward(UNIT, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 0, 0, -1);
  if (lbl_803353C0.done != 0 && X == lbl_802F99A8.X && Y == lbl_802F99A8.Y) {
    DOOR_X = KouhoListGet(&lbl_802F99C0, 0)->x;
    DOOR_Y = KouhoListGet(&lbl_802F99C0, 0)->y;
    AiSetDecision(MIND_OPEN_DOOR, lbl_802F99A8.X, lbl_802F99A8.Y, (void *)lbl_802F99A8.TARGET, DOOR_X, DOOR_Y, (s8)(KEY_SLOT < 0 ? KEY_SLOT : KEY_SLOT + 4), 0, 0);
  }
  return lbl_803353C0.done;
}

#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on

#ifdef __MWERKS__
extern "C" {
void *__nw__FUl(u32);
void __dl__FPv(void *);
}
#endif

static inline bool outside_map(s16 X, s16 Y) {
  return X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y;
}

// the first door on a unit's way
static inline u8 door_on_way(u8 *STEP, Unit802BB9C4 *UNIT, s16 *OUT_X, s16 *OUT_Y) {
  s16 AT_X = UNIT->X;
  s16 AT_Y = UNIT->Y;

  for (; *STEP != STEP_END; STEP++) {
    switch (*STEP) {
    case STEP_LEFT:
      AT_X--;
      break;
    case STEP_RIGHT:
      AT_X++;
      break;
    case STEP_UP:
      AT_Y--;
      break;
    case STEP_DOWN:
      AT_Y++;
      break;
    }
    if (!outside_map(AT_X, AT_Y) && EventHasPoke(MIND_OPEN_DOOR, AT_X, AT_Y)) {
      *OUT_X = AT_X;
      *OUT_Y = AT_Y;
      return 1;
    }
  }
  return 0;
}

#pragma opt_propagation off
// chest key: walks to the nearest chest and opens it if it gets there. a unit that needs no key also goes for chests behind
// doors and opens the first door on the way
extern "C" u8 AiItemTreasureKey(Unit802BB9C4 *UNIT, s32 KEY_SLOT) {
  s16 X;
  s16 Y;
  u8 *volatile ROUTE;
  u8 *STEPS;
  Pos802F99C0 *CHEST;
  u8 DONE;

  if (!(UNIT->FLAGS2 & UNIT_AI_OPENS_CHESTS)) {
    return 0;
  }
  if (UnitTstSkill(UNIT->SKILLW, SID_KEY0)) {
    if (!(u8)AiFindChest(UNIT, 0x100, &X, &Y)) {
      return 0;
    }
    ROUTE = (u8 *)__nw__FUl(lbl_802D49F8.W * lbl_802D49F8.H);
    // rooms with a closed roof count as open while the way is planned
    MapRoofOpen(0, 3);
    STEPS = MapRouteWrite(&lbl_802D49F8, ROUTE, X, Y, lbl_802D49F8.W * lbl_802D49F8.H);
    MapRoofClose();
    if (door_on_way(STEPS, UNIT, &X, &Y)) {
      AiMoveToward(UNIT, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 0, 0, -1);
      if (lbl_803353C0.done && AiSideIsOpen(X, Y, lbl_802F99A8.X, lbl_802F99A8.Y)) {
        AiSetDecision(MIND_OPEN_DOOR, lbl_802F99A8.X, lbl_802F99A8.Y, lbl_802F99A8.TARGET, X, Y, KEY_SLOT < 0 ? KEY_SLOT : KEY_SLOT + 4, 0, 0);
      }
      DONE = lbl_803353C0.done;
      __dl__FPv(ROUTE);
      return DONE;
    }
    __dl__FPv(ROUTE);
  } else if (!(u8)AiFindChest(UNIT, 0, &X, &Y)) {
    return 0;
  }
  CHEST = 0;
  {
    s32 i;
    for (i = 0; i < lbl_802F99C0.count; i++) {
      CHEST = (Pos802F99C0 *)KouhoListGet(&lbl_802F99C0, i);
      break;
    }
  }
  if (CHEST == NULL) {
    return 0;
  }
  AiMoveToward(UNIT, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 0, 0, -1);
  if (lbl_803353C0.done && X == lbl_802F99A8.X && Y == lbl_802F99A8.Y) {
    AiSetDecision(MIND_OPEN_CHEST, lbl_802F99A8.X, lbl_802F99A8.Y, lbl_802F99A8.TARGET, CHEST->x, CHEST->y, KEY_SLOT < 0 ? KEY_SLOT : KEY_SLOT + 4, 0, 0);
  }
  return lbl_803353C0.done;
}
#pragma pop

// an item the computer knows how to use and what it does with it
typedef struct AiItemUse {
  const char *IID;
  ItemRec *ITEM;
  // gets the unit and the place of the item in its bag, 1 when the unit has decided
  u8 (*USE)(Unit802BB9C4 *, s32);
} AiItemUse;
PORT_C_BEGIN
u8 AiItemTreasureKey(Unit802BB9C4 *UNIT, s32 KEY_SLOT);
extern AiItemUse AI_ITEMS[6];
PORT_C_END

static inline AiItemUse *use_of(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  AiItemUse *ENTRY;
  if ((u8)ItemIsConsumable(UNIT, ITEM)) {
    for (ENTRY = AI_ITEMS; ENTRY->ITEM != 0; ENTRY++) {
      if (ITEM == ENTRY->ITEM && ENTRY->USE != NULL) return ENTRY;
    }
  }
  return NULL;
}

// tries the keys in the bag, the slots 4 to 7
static inline void use_keys(Unit802BB9C4 *UNIT) {
  s32 i;
  AiItemUse *ENTRY;
  ItemRec *KEY;
  for (i = 0; i < 4; i++) {
    s32 OPENS;
    if (UNIT->ITEMS[4 + i].ITEM == NULL) break;
    OPENS = AiGetKeyKind((uptr)UNIT->ITEMS[4 + i].ITEM);
    if ((u8)OPENS && i == UnitFindKeyFor(UNIT, OPENS)) {
      KEY = UNIT->ITEMS[4 + i].ITEM;
      ENTRY = use_of(UNIT, KEY);
      if (ENTRY != NULL && ENTRY->USE(UNIT, i)) break;
    }
  }
}

static inline u32 flags2_of(const Unit802BB9C4 *UNIT) {
  return UNIT->FLAGS2;
}

// the unit has decided to open the door at this tile from where it stands, without a key
static inline void open_door(s32 X, s32 Y) {
  AiSetDecision(MIND_OPEN_DOOR, lbl_802F99A8.X, lbl_802F99A8.Y, lbl_802F99A8.TARGET, X, Y, -1, 0, 0);
}

// lets a unit open a chest or a door: at once when it needs no key, otherwise with a key from its bag
u8 AiOpenOrUseKeys(Unit802BB9C4 *UNIT) {
  s32 FLAGS;
  s16 Y;
  s16 X;
  u8 DONE;
  u8 DOOR_X;
  u8 *DOOR;

  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    return 0;
  }
  if (!UnitTstSkill(UNIT->SKILLW, SID_KEY0)) {
    DONE = 0;
  } else {
    FLAGS = flags2_of(UNIT);
    UNIT->FLAGS2 |= (UNIT_AI_OPENS_DOORS | UNIT_AI_OPENS_CHESTS);
    if (!AiItemTreasureKey(UNIT, -1) && (UNIT->FLAGS2 & UNIT_AI_OPENS_DOORS)) {
      if ((u8)AiFindDoor(UNIT, 0, &X, &Y)) {
        AiMoveToward(UNIT, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 0, 0, -1);
        if (lbl_803353C0.done != 0 && X == lbl_802F99A8.X && Y == lbl_802F99A8.Y) {
          DOOR_X = *(u8 *)KouhoListGet(&lbl_802F99C0, 0);
          DOOR = (u8 *)KouhoListGet(&lbl_802F99C0, 0);
          open_door((s8)DOOR_X, (s8)DOOR[1]);
        }
      }
    }
    UNIT->FLAGS2 = FLAGS;
    DONE = lbl_803353C0.done;
  }
  if (!DONE) {
    use_keys(UNIT);
  }
  return lbl_803353C0.done;
}

// use_keys for every item in the table, a key or not
static inline void use_items(Unit802BB9C4 *UNIT) {
  s32 i;
  AiItemUse *ENTRY;
  ItemRec *KEY;
  for (i = 0; i < 4; i++) {
    s32 OPENS;
    if (UNIT->ITEMS[4 + i].ITEM == NULL) break;
    OPENS = AiGetKeyKind((uptr)UNIT->ITEMS[4 + i].ITEM);
    if (!(u8)OPENS || i == UnitFindKeyFor(UNIT, OPENS)) {
      KEY = UNIT->ITEMS[4 + i].ITEM;
      ENTRY = use_of(UNIT, KEY);
      if (ENTRY != NULL && ENTRY->USE(UNIT, i)) break;
    }
  }
}

// the same, and any other item in the bag that the table knows is tried as well
u8 AiOpenOrUseItems(Unit802BB9C4 *UNIT) {
  s32 FLAGS;
  s16 Y;
  s16 X;
  u8 DONE;
  u8 DOOR_X;
  u8 *DOOR;

  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    return 0;
  }
  if (!UnitTstSkill(UNIT->SKILLW, SID_KEY0)) {
    DONE = 0;
  } else {
    FLAGS = flags2_of(UNIT);
    UNIT->FLAGS2 |= (UNIT_AI_OPENS_DOORS | UNIT_AI_OPENS_CHESTS);
    if (!AiItemTreasureKey(UNIT, -1) && (UNIT->FLAGS2 & UNIT_AI_OPENS_DOORS)) {
      if ((u8)AiFindDoor(UNIT, 0, &X, &Y)) {
        AiMoveToward(UNIT, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 0, 0, -1);
        if (lbl_803353C0.done != 0 && X == lbl_802F99A8.X && Y == lbl_802F99A8.Y) {
          DOOR_X = *(u8 *)KouhoListGet(&lbl_802F99C0, 0);
          DOOR = (u8 *)KouhoListGet(&lbl_802F99C0, 0);
          open_door((s8)DOOR_X, (s8)DOOR[1]);
        }
      }
    }
    UNIT->FLAGS2 = FLAGS;
    DONE = lbl_803353C0.done;
  }
  if (!DONE) {
    use_items(UNIT);
  }
  return lbl_803353C0.done;
}

// looks up the items of the table by their ids
void AiItemsInit(void) {
  AiItemUse *ENTRY;
  const char *IID;
  for (ENTRY = AI_ITEMS; (IID = ENTRY->IID) != NULL; ENTRY++) {
    ENTRY->ITEM = (ItemRec *)ItemGetByIID(IID);
  }
}

// ends what moves on a map: a chest, doors, roofs, rocks and what falls down (building_events.c)
#pragma push
// copy propagation off keeps the base address in r31 instead of rematerialising it per call
#pragma opt_propagation off
void BuildEndAll(void) {
#ifdef __MWERKS__
  // the same scripts by their place behind the first one
  ProcWord *SCRIPTS;
  SCRIPTS = (ProcWord *)BUILD_EVENT_SKIP_SCRIPT;
  ProcEndScript(SCRIPTS + 111);
  ProcEndScript(SCRIPTS + 100);
  ProcEndScript(SCRIPTS + 89);
  ProcEndScript(SCRIPTS + 76);
  ProcEndScript(SCRIPTS + 63);
  ProcEndScript(SCRIPTS + 40);
  ProcEndScript(SCRIPTS + 6);
  ProcEndScript(SCRIPTS + 24);
#else
  ProcEndScript(BUILD_TBOX_SCRIPT);
  ProcEndScript(BUILD_DOOR_CLOSE_SCRIPT);
  ProcEndScript(BUILD_DOOR_OPEN_SCRIPT);
  ProcEndScript(BUILD_ROOF_CLOSE_SCRIPT);
  ProcEndScript(BUILD_ROOF_OPEN_SCRIPT);
  ProcEndScript(BUILD_ROCK_SCRIPT);
  ProcEndScript(BUILD_DESTRUCTION_SCRIPT);
  ProcEndScript(BUILD_PIT_FALL_SCRIPT);
#endif
}
#pragma pop

// opens a chest
void BuildTBoxOpen(void *CHEST, Proc802B0BB8 *PARENT) {
  PROC_VIEW_OF(BuildTBoxProc, ProcStartBlocking(BUILD_TBOX_SCRIPT, PARENT))->W.POSITION = (struct Ent8037554C *)CHEST;
}

// the native tables of the menu and its choices
PORT_SECTION(".data") void *lbl_8029A810[35] = {
  NULL, NULL, &MenuTitleDefault, &MenuOpensWithoutCursor, &ChoiceMenuDraw, &CommandMenuOpened, &DialogClosed, &ChoiceMenuPlaceItems, &LessonMenuCancel,
  &DialogHelpNop, &MenuPressZNop, &LessonMenuStart, &ChoiceMenuDrawCursor, &ChoiceMenuMoveCursor, &MenuPassLeftRight, &MenuShowCursorOnInput, &MenuHandleButtons,
  &MenuGetItem, &ChoiceMenuItemsX, &ChoiceMenuItemsY, &DialogWidth, &DialogHeight, &LabelMenuRowHeight, &DialogX, &DialogY,
  &LabelMenuOpenTicks, &LabelMenuCloseTicks, &DialogDepth, &DialogOpenSound, &DialogCloseSound, &MenuCancelSoundDefault, &MenuErrorSoundDefault, &DialogSelectSound,
  &MenuCursorSoundDefault, &LabelMenuTransform
};

PORT_SECTION(".data") void *lbl_8029A89C[21] = {
  NULL, NULL, &MenuItemMessageDefault, &LessonReplayGetText, &MenuItemHelpDefault, &MenuItemHelpMessage, &MenuItemTextDefault, &MenuItemIconDefault, &MenuItemStateDefault,
  &DialogDefaultState, &LessonChoiceDraw, &LessonChoicePick, &MenuItemPressXNop, &ChoiceOpenTalkLog, &MenuItemLeftRightNop, &MenuItemIdleNop,
  &MenuItemEnterNop, &MenuItemLeaveNop, &MenuItemSlotDefault, &LabelMenuItemBegin, &LabelMenuItemColour
};

PORT_SECTION(".data") void *lbl_8029A8F0[21] = {
  NULL, NULL, &MenuItemMessageDefault, &LessonQuitGetText, &MenuItemHelpDefault, &MenuItemHelpMessage, &MenuItemTextDefault, &MenuItemIconDefault, &MenuItemStateDefault,
  &DialogDefaultState, &LessonChoiceDraw, &LessonChoicePick, &MenuItemPressXNop, &ChoiceOpenTalkLog, &MenuItemLeftRightNop, &MenuItemIdleNop,
  &MenuItemEnterNop, &MenuItemLeaveNop, &MenuItemSlotDefault, &LabelMenuItemBegin, &LabelMenuItemColour
};

PORT_SECTION(".data") void *lbl_8029A944[21] = {
  NULL, NULL, &MenuItemMessageDefault, &LessonGoOnGetText, &MenuItemHelpDefault, &MenuItemHelpMessage, &MenuItemTextDefault, &MenuItemIconDefault, &MenuItemStateDefault,
  &DialogDefaultState, &LessonChoiceDraw, &LessonChoicePick, &MenuItemPressXNop, &ChoiceOpenTalkLog, &MenuItemLeftRightNop, &MenuItemIdleNop,
  &MenuItemEnterNop, &MenuItemLeaveNop, &MenuItemSlotDefault, &LabelMenuItemBegin, &LabelMenuItemColour
};

PORT_SECTION(".data") void *lbl_8029A998[22] = {
  NULL, NULL, &MenuItemMessageDefault, &ChoiceText, &MenuItemHelpDefault, &MenuItemHelpMessage, &MenuItemTextDefault, &MenuItemIconDefault, &MenuItemStateDefault,
  &DialogDefaultState, &LessonChoiceDraw, &LessonChoicePick, &MenuItemPressXNop, &ChoiceOpenTalkLog, &MenuItemLeftRightNop, &MenuItemIdleNop,
  &MenuItemEnterNop, &MenuItemLeaveNop, &MenuItemSlotDefault, &LabelMenuItemBegin, &LabelMenuItemColour, NULL
};

// the items the computer uses, looked up by AiItemsInit
PORT_SECTION(".data") AiItemUse AI_ITEMS[6] = {
  {"IID_TREASUREKEY", NULL, AiItemTreasureKey},
  {"IID_DOORKEY", NULL, AiItemDoorKey},
  {"IID_HOLYWATER", NULL, AiItemHolyWater},
  {"IID_DETOXDRUG", NULL, AiItemDetoxDrug},
  {"IID_JACKLIGHT", NULL, AiItemJackLight},
  {NULL, NULL, NULL}
};

#ifndef __MWERKS__
s32 Menu8029A810::v6(MenuProc *, MenuItemProc *) { return LessonMenuCancel(); }
char *Item8029A944::v1() { return LessonGoOnGetText(); }
char *Item8029A8F0::v1() { return LessonQuitGetText(); }
char *Item8029A89C::v1() { return LessonReplayGetText(); }

void Item8029A998::v8(MenuProc *MENU, MenuItemProc *ITEM) { LessonChoiceDraw(this, MENU, ITEM); }
s32 Item8029A998::v9(MenuProc *MENU, MenuItemProc *ITEM) { return LessonChoicePick(this, MENU, ITEM); }
#endif
