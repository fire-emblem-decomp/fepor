#include "m2c/m2c_prelude.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#include "game/port_file_menu.h"
#include "game/system/cache_flags.h"
#include "game/system/ease_types.h"
#include "game/system/game_scenes.h"
#include "game/port_os_clock.h"
#include "game/text/text_colors.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/xinfo_pictures.h"
#include "game/save/card_manager.h"
#include "game/save/system_record.h"
#include "game/menu/card_prompt_work.h"
#include "game/save/chapter_titles.h"
#include "game/save/load_chapter_titles_script.h"
#include "game/save/file_menu_wait_work.h"
#include "game/save/file_menu_message_work.h"
#include "game/save/file_menu_script.h"
#include "game/save/file_menu_work.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_settings.h"
#include "game/system/game_flags.h"
#include "game/menu/xinfo_texture.h"
#include "game/gfx/texture_palette.h"
#include "game/gfx/fade_modes.h"
#include "game/map/game_state.h"
#include "game/save/message_box.h"
#include "game/save/save_slot.h"
#ifndef __MWERKS__
#include "game/gfx/auto_call_work.h"
#endif
PORT_C_BEGIN
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/save_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/file_cache.h"
#include "game/proto/unit_status.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/arena.h"
#include "game/proto/battle_scene.h"
#include "game/proto/card_jobs.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bm_state.h"
#include "game/proto/bases_draw.h"
#include "game/proto/text_color_get.h"
#include "game/proto/file_menu.h"
#include "game/proto/memory_card.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
#pragma always_inline on
#pragma use_lmw_stmw on
#pragma opt_dead_assignments off

// the strings in the order the original has them
static void tu_pool_strings(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "\223\372\226{\214\352";
  P[4] = "English";
  P[5] = "German";
  P[6] = "French";
  P[7] = "Spanish";
  P[8] = "Italian";
  P[9] = "Dutch";
  P[10] = "";
  P[11] = "D_";
  P[12] = "F_";
  P[13] = "S_";
  P[14] = "I_";
  P[15] = "_D";
  P[16] = "_F";
  P[17] = "_S";
  P[18] = "_I";
  P[19] = "-";
  P[20] = "C";
  P[21] = "B";
  P[22] = "A";
  P[23] = "chap1.cms";
  P[24] = "chap2.cms";
  P[25] = "chap3.cms";
  P[26] = "chap4.cms";
  P[27] = "chap5.cms";
  P[28] = "chap6.cms";
  P[29] = "chap7.cms";
  P[30] = "chap8.cms";
  P[31] = "chap9.cms";
  P[32] = "chap10.cms";
  P[33] = "chap11.cms";
  P[34] = "chap12.cms";
  P[35] = "chap13.cms";
  P[36] = "chap14.cms";
  P[37] = "chap15.cms";
  P[38] = "chap16.cms";
  P[39] = "chap17.cms";
  P[40] = "chap18.cms";
  P[41] = "chap19.cms";
  P[42] = "chap20.cms";
  P[43] = "chap21.cms";
  P[44] = "chap22.cms";
  P[45] = "chap23.cms";
  P[46] = "chap24.cms";
  P[47] = "chap25.cms";
  P[48] = "chap26.cms";
  P[49] = "chap27.cms";
  P[50] = "chap28.cms";
  P[51] = "chap30.cms";
  P[52] = "chap31.cms";
  P[53] = "chap_nodata.cms";
  P[54] = "chap_tut.cms";
  P[55] = "chap_epi.cms";
  P[56] = "chap_trial.cms";
  P[57] = "E_LoadChapTex";
  P[58] = "E_FileMenuWait";
  P[59] = "FM_START";
  P[60] = "FM_LOAD";
  P[61] = "FM_CONTINUE";
  P[62] = "FM_COPY";
  P[63] = "FM_DELETE";
  P[64] = "FM_SAVE";
  P[65] = "FM_EXTRA";
  P[66] = "FM_SOUNDROOM";
  P[67] = "FM_EXTRAMAP";
  P[68] = "FM_ILLUST";
  P[69] = "FM_MOVIE";
  P[70] = "FM_CONNECT";
  P[71] = "E_FileMenuMessWin";
  P[72] = "E_FileMenu";
  P[73] = "window/";
  P[74] = "filemenu.cms";
  P[75] = "SFX_SYS_SAVE_ERROR1";
  P[76] = "FM_ERR_NOCARD";
  P[77] = "#P027%s\201@#P028%s";
  P[78] = "FM_remain";
  P[79] = "FM_END";
  P[80] = "SFX_SYS_SELECT1";
  P[81] = "SFX_SYS_CANCEL1";
  P[82] = "FM_Q_START_NO_CARD";
  P[83] = "FM_Q_SELECT_RANK";
  P[84] = "SFX_SYS_SELECT3";
  P[85] = "SFX_SYS_CURSOR_WINDOW_MOVE2";
  P[86] = "FM_ERR_N8192";
  P[87] = "FM_ERR_WRONG";
  P[88] = "FM_ERR_BROKEN3";
  P[89] = "FM_ERR_BROKEN";
  P[90] = "FM_Q_INIT_CARD";
  P[91] = "FM_INITING_CARD";
  P[92] = "FM_INIT_CARD_END";
  P[93] = "FM_ERR_INIT_CARD";
  P[94] = "FM_ERR_BROKEN2";
  P[95] = "FM_ERR_IO";
  P[96] = "FM_ERR_NOFILE";
  P[97] = "FM_CREATING";
  P[98] = "FM_CREATE_END";
  P[99] = "FM_ERR_CREATE";
  P[100] = "FM_WRED_RPT";
  P[101] = "FM_ERR_OTHERCARD";
  P[102] = "FM_ERR_FATAL";
  P[103] = "FM_CHECK";
  P[104] = "FM_END2";
  P[105] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[106] = "FM_Q_INTR_DELETE";
  P[107] = "SFX_SYS_FILE_SELECT1";
  P[108] = "FM_ERR_DELETE_INTR";
  P[109] = "FM_Q_SELECT_EXP";
  P[110] = "FM_SAVING";
  P[111] = "FM_ERR_SAVE";
  P[112] = "SFX_SYS_SAVE_OK1";
  P[113] = "FM_ERR_START";
  P[114] = "FM_ERR_LOAD";
  P[115] = "FM_ERR_CONTINUE";
  P[116] = "FM_COPYING";
  P[117] = "FM_ERR_COPY";
  P[118] = "FM_Q_SURE_DELETE";
  P[119] = "FM_DELETING";
  P[120] = "SFX_SYS_SAVE_DELETE1";
  P[121] = "FM_ERR_DELETE";
  P[122] = "FM_Q_SURE_SAVE";
  P[123] = "Please Select Chapter";
  P[124] = "SFX_SYS_MISS1";
  P[125] = "FM_BASES";
  P[126] = "FM_SALLY";
  P[127] = "FM_PART2";
  P[128] = "FM_PART3";
  P[129] = "FM_PART4";
  P[130] = "FM_CLEAR";
  P[131] = "#F03";
  P[132] = "%02d";
  P[133] = ":";
  P[134] = "FM_YES";
  P[135] = "FM_NO";
  P[136] = "FM_NORMAL";
  P[137] = "FM_HARD";
  P[138] = "FM_MANIAC";
  P[139] = "FM_RND";
  P[140] = "FM_HASUU";
  P[141] = "Prologue";
  P[142] = "Chapter9";
  P[143] = "Chapter13";
  P[144] = "Chapter16";
  P[145] = "FM_NORMAL_EX";
  P[146] = "FM_HARD_EX";
  P[147] = "FM_MANIAC_EX";
  P[148] = "FM_RND_EX";
  P[149] = "FM_HASUU_EX";
  P[150] = "window/chapter2/";
}
#ifdef PORT_GAME_SDK
s32 CARDProbeEx(s32 CHANNEL, s32 *SIZE, s32 *SECTOR);
s64 OSGetTime(void);
void *memcpy(void *DEST, const void *SRC, u32 SIZE);
void *memset(void *DEST, s32 VALUE, u32 SIZE);
double sin(double ANGLE);
int sprintf(char *DEST, const char *FORMAT, ...);
char *strcat(char *DEST, const char *SRC);
char *strcpy(char *DEST, const char *SRC);
#endif
#ifdef __MWERKS__
void *AutoCall(void (*FUNCTION)(void), void *PARENT);
#endif

// the pictures of window/filemenu.cms
extern struct ResFixHdr *FILE_MENU_PICTURES;
// the chapter a test begins at, and whether it was set to 1 at the start
extern s32 FILE_MENU_TEST_CHAPTER;
extern s8 FILE_MENU_TEST_CHAPTER_IS_SET;
// the keys of the names of the entries, in the order of FileMenuType
extern char *FILE_MENU_KEYS[12];

#define PICTURE_HEADER(TEXTURES, PICTURE) PORT_PTR(ResFixA, TexturesGet(TEXTURES, PICTURE)->a)

typedef enum FileMenuPicture {
  PICTURE_ENTRY,
  PICTURE_ENTRY_FRAME,
  PICTURE_FILE_GREEN,
  PICTURE_FILE_BLUE,
  PICTURE_FILE_RED,
  PICTURE_FILE_FRAME,
  PICTURE_PLAY_TIME,
  PICTURE_DRAGON,
  // 30 pictures of a scroll with a moving quill, in two rows
  PICTURE_SUSPEND_MARK
} FileMenuPicture;

// where an entry stands, and where it waits out of sight
#define ENTRY_X 158
#define ENTRY_LEFT_OUT -342
#define ENTRY_RIGHT_OUT 658
// the same for a file
#define FILE_X 46
#define FILE_LEFT_OUT -754
#define FILE_RIGHT_OUT 846

// how much further down the text of the box is below a warning sign, and the height of a line
#define WARNING_HEIGHT 40
#define LINE_HEIGHT 24

// the backgrounds of a message
static const GXColor WARNING_COLOR = {33, 23, 13, 205};
static const GXColor MESSAGE_COLOR = {25, 30, 40, 205};

void FileMenuUpdate(FileMenuProc *PROC);
u8 FileIsFinishedGame(FileMenuSlot *FILE);
void FileFlash(FileMenuSlot *FILE, char *SOUND);
void FileMenuSetShadeDepth(FileMenuShade *SHADE, s16 DEPTH);
void FileMenuRemoveMark(FileMenuMark *MARK);
void FileMenuSetShade(FileMenuShade *SHADE, s8 ALPHA);
void FileRefresh(FileMenuSlot *FILE, FileMenuState *MENU, u8 FADES);
void FileInit(FileMenuSlot *FILE, s32 FILE_ID);
void FileMenuEntryInit(FileMenuItem *ENTRY, s16 ROW, s16 TYPE);
void FileClear(FileMenuSlot *FILE);
void FileMenuEntryClear(FileMenuItem *ENTRY);
void FileMenuCursorMove(FileMenuCursor *CURSOR, s16 X, s16 Y, u8 IS_DRAGON, u8 IS_HAND);
void FileMenuCursorHide(FileMenuCursor *CURSOR);
void FileMenuCursorShow(FileMenuCursor *CURSOR, s16 X, s16 Y, u8 IS_DRAGON, u8 IS_HAND);
void FileMenuDraw(Proc802B0BB8 *PROC);
void FileDraw(FileMenuSlot *FILE);
void FileUpdate(FileMenuSlot *FILE, FileMenuState *MENU);
void FileMenuReset(FileMenuProc *PROC);
void FileMenuSetTitle(FileMenuState *MENU, s32 TYPE);
s32 FileMenuCountSaves(void);
SaveSlot801E4640 *CardFindFinishedGame(s32 FILE_ID);
SaveSlot801E4640 *CardGetSuspend(void);
SaveSlot801E4640 *CardGetFile(s32 FILE_ID);
void FileMenuAsk(char *KEY, u8 ASKS, u8 ANSWER, s32 CURSOR, char *SOUND, u8 WARNS, FileMenuProc *PARENT);
void FileMenuAskEnd(FileMenuMessageProc *PROC);
void FileMenuAskUpdate(FileMenuMessageProc *PROC);
void FileMenuAskInit(FileMenuMessageProc *PROC);
void MessageBoxPlaceAnswers(MessageBox *BOX);
void MessageBoxOpen(MessageBox *BOX, char *KEY, u8 ASKS, u8 WARNS, s16 TYPE);
void FileMenuWait(s32 TICKS, FileMenuProc *PARENT);
void FileMenuWaitUpdate(FileMenuWaitProc *PROC);
void ChapterTitlesTake(void);
#pragma force_active on

// the script goes from here to FileMenuReset, and then FileMenuUpdate runs every tick
void FileMenuInit(FileMenuProc *PROC) {
  char PATH[0x40];
  FileMenuState *MENU;

  MENU = (FileMenuState *)ArenaAlloc(sizeof(*MENU), "", 0);
  PROC->W.MENU = MENU;
  MENU->DRAW = NULL;
  MENU->RESOURCE = NULL;
  MENU->HAS_LAYOUT = 0;
  MENU->MODE = PROC->W.MODE;
  LanguagePath(PATH, "window/", "filemenu.cms");
  TexturesLoadSlot(&MENU->RESOURCE, PATH);
  FILE_MENU_PICTURES = MENU->RESOURCE;
  BasesPicturesLoad();
  MENU->HAS_LAYOUT = 1;
  BGMQuietOn();
#ifdef __MWERKS__
  MENU->DRAW = AutoCall((void (*)())FileMenuDraw, PROC);
#else
  MENU->DRAW = (Proc802B0BB8 *)port_start_auto_call(PROC_OF(PROC), FileMenuDraw);
#endif
  FadeStart(FADE_FROM_BLACK, 250);
}

PORT_SECTION(".data") Chap802A3CF0 CHAPTER_TITLES_TABLE[CHAPTER_TITLES] = {
  {1, "chap1.cms", NULL}, {2, "chap2.cms", NULL}, {3, "chap3.cms", NULL}, {4, "chap4.cms", NULL}, {5, "chap5.cms", NULL},
  {6, "chap6.cms", NULL}, {7, "chap7.cms", NULL}, {8, "chap8.cms", NULL}, {9, "chap9.cms", NULL}, {10, "chap10.cms", NULL},
  {11, "chap11.cms", NULL}, {12, "chap12.cms", NULL}, {13, "chap13.cms", NULL}, {14, "chap14.cms", NULL},
  {15, "chap15.cms", NULL}, {16, "chap16.cms", NULL}, {17, "chap17.cms", NULL}, {18, "chap18.cms", NULL},
  {19, "chap19.cms", NULL}, {20, "chap20.cms", NULL}, {21, "chap21.cms", NULL}, {22, "chap22.cms", NULL},
  {23, "chap23.cms", NULL}, {24, "chap24.cms", NULL}, {25, "chap25.cms", NULL}, {26, "chap26.cms", NULL},
  {27, "chap27.cms", NULL}, {28, "chap28.cms", NULL}, {29, "chap28.cms", NULL}, {30, "chap30.cms", NULL},
  {31, "chap31.cms", NULL}, {CHAPTER_TITLE_NO_DATA, "chap_nodata.cms", NULL}, {CHAPTER_TITLE_TUTORIAL, "chap_tut.cms", NULL},
  {CHAPTER_EPILOGUE, "chap_epi.cms", NULL}, {91, "chap_trial.cms", NULL}, {92, "chap_trial.cms", NULL},
  {93, "chap_trial.cms", NULL}, {94, "chap_trial.cms", NULL}, {95, "chap_trial.cms", NULL}, {96, "chap_trial.cms", NULL}
};

// loads the pictures of the chapters in the background
PORT_SECTION(".data") ProcWord LOAD_CHAPTER_TITLES_SCRIPT[7] = {
  0x00002003, (ProcWord)"E_LoadChapTex",
  0x0000201A, (ProcWord)&ChapterTitlesWait,
  0x0000200F, (ProcWord)&ChapterTitlesTake,
  0x00000000
};

PORT_SECTION(".data") ProcWord FILE_MENU_WAIT_SCRIPT[5] = {
  0x00002003, (ProcWord)"E_FileMenuWait",
  0x0000201A, (ProcWord)&FileMenuWaitUpdate,
  0x00000000
};

// opens the message, waits for a button and closes it
PORT_SECTION(".data") ProcWord FILE_MENU_MESSAGE_SCRIPT[15] = {
  0x00002003, (ProcWord)"E_FileMenuMessWin",
  0x54911001,
  0x00002004, (ProcWord)&FileMenuAskEnd,
  0x0000100A,
  0x0000200F, (ProcWord)&FileMenuAskInit,
  0x0005100A,
  0x0000201A, (ProcWord)&FileMenuAskUpdate,
  0x0000200F, (ProcWord)&FileMenuAskEnd,
  0x0005100A,
  0x00000000
};

// lets the menu run until it wakes the script, over a map that waits
PORT_SECTION(".data") ProcWord FILE_MENU_SCRIPT[23] = {
  0x00002003, (ProcWord)"E_FileMenu",
  0x0000100A,
  0x00032102, 0x00000001,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0001100A,
  0x00001104,
  0x00002004, (ProcWord)&FileMenuEnd,
  0x0000200F, (ProcWord)&FileMenuInit,
  0x0000200F, (ProcWord)&FileMenuReset,
  0x0000200F, (ProcWord)&MenuBackdropOpen2,
  0x0000201A, (ProcWord)&FileMenuUpdate,
  0x00001104,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x00000000
};

#define PLAY(SOUND) SFXPlay(SOUND, 100)

// the sound of an error and its message, which stays there
static inline void show_error(FileMenuState *MENU, char *KEY) {
  PLAY("SFX_SYS_SAVE_ERROR1");
  MessageBoxOpen(&MENU->BOX, KEY, 0, 1, ANSWERS_YES_NO);
}

// the same as a process of its own. the menu goes on once the player has pressed a
static inline void report_error(FileMenuProc *PROC, char *KEY) {
  PLAY("SFX_SYS_SAVE_ERROR1");
  FileMenuAsk(KEY, 0, 0, 0, NULL, 1, PROC);
}

// ends the menu. SCENE comes next
static inline void leave(FileMenuProc *PROC, s32 SCENE) {
  GameSetNextScene(SCENE);
  ProcWake(PROC_OF(PROC));
  CardClose(&MEMORY_CARD);
}

// ends the menu for the title, or for what comes after the save of a chapter
static inline void leave_for(FileMenuProc *PROC, FileMenuState *MENU, s32 SCENE) {
  FadeStart(FADE_TO_BLACK, 250);
  if (MENU->MODE != FILE_MENU_SAVES) {
    GameSetNextScene(SCENE);
  }
  ProcWake(PROC_OF(PROC));
  CardClose(&MEMORY_CARD);
}

// the hand goes to the first answer
static inline void begin_answers(FileMenuState *MENU) {
  MENU->ANSWER = 0;
  MessageBoxSetAnswer(&MENU->BOX, MENU->ANSWER);
  FileMenuCursorShow(&MENU->CURSORS[1], MENU->BOX.ANSWERS[0].X, MENU->BOX.ANSWERS[0].Y, 0, 1);
}

static inline void close_answers(FileMenuProc *PROC, FileMenuState *MENU) {
  MessageBoxClose(&MENU->BOX);
  FileMenuCursorHide(&MENU->CURSORS[1]);
  FileMenuWait(5, PROC);
}

// the steps of FileMenuUpdate share the macros, they use its locals. first left and right in the box, up to the answer LAST
#define MOVE_ANSWER(LAST) \
  if (TRIGGER & PAD_ANY_LEFT) { \
    MENU->ANSWER--; \
    if (MENU->ANSWER < 0) { \
      MENU->ANSWER = 0; \
    } \
    if (OLD_CURSOR != MENU->ANSWER) { \
      HAS_MOVED = 1; \
    } \
  } \
  if (TRIGGER & PAD_ANY_RIGHT) { \
    MENU->ANSWER++; \
    if (MENU->ANSWER > LAST) { \
      MENU->ANSWER = LAST; \
    } \
    if (OLD_CURSOR != MENU->ANSWER) { \
      HAS_MOVED = 1; \
    } \
  }

// the hand and the box follow when HAS_MOVED is set. OTHERS are the cases of more answers than three
#define SHOW_ANSWER(LEFT, TOP, OTHERS) \
  if (HAS_MOVED == 1) { \
    PLAY("SFX_SYS_CURSOR_WINDOW_MOVE2"); \
    switch (MENU->ANSWER) { \
    case 0: \
      LEFT = MENU->BOX.ANSWERS[0].X; \
      TOP = MENU->BOX.ANSWERS[0].Y; \
      break; \
    case 1: \
      LEFT = MENU->BOX.ANSWERS[1].X; \
      TOP = MENU->BOX.ANSWERS[1].Y; \
      break; \
    case 2: \
      LEFT = MENU->BOX.ANSWERS[2].X; \
      TOP = MENU->BOX.ANSWERS[2].Y; \
      break; \
    OTHERS \
    } \
    FileMenuCursorMove(&MENU->CURSORS[1], LEFT, TOP, 0, 1); \
    MessageBoxSetAnswer(&MENU->BOX, MENU->ANSWER); \
  }

#define FOURTH_ANSWER(LEFT, TOP) \
  case 3: \
    LEFT = MENU->BOX.ANSWERS[3].X; \
    TOP = MENU->BOX.ANSWERS[3].Y; \
    break;

// the dragon stands beside a row of a list, an entry or a file, or moves to it
#define SHOW_DRAGON(CURSOR, ROW) FileMenuCursorShow(CURSOR, (ROW).X, (ROW).Y, 1, 0)
#define MOVE_DRAGON(CURSOR, ROW) FileMenuCursorMove(CURSOR, (ROW).X, (ROW).Y, 1, 0)

// up and down in a list. ROW is a local for the row the cursor leaves, ROWS are the entries or the files, CURSOR is where the
// menu keeps the place and SHOWN the dragon there, and SKIPS says which rows the cursor doesn't stop at
#define MOVE_CURSOR(ROW, ROWS, CURSOR, SHOWN, LAST, SKIPS, SOUND, DONE) \
  if (TRIGGER & PAD_ANY_UP) { \
    ROW = MENU->CURSOR; \
    OLD_CURSOR = ROW; \
    MENU->ROWS[OLD_CURSOR].FLAGS &= ~PART_CHOSEN; \
    do { \
      MENU->CURSOR--; \
      if (MENU->CURSOR < 0) { \
        MENU->CURSOR = LAST; \
      } \
    } while (SKIPS); \
    MENU->ROWS[MENU->CURSOR].FLAGS |= PART_CHOSEN; \
    MOVE_DRAGON(SHOWN, MENU->ROWS[MENU->CURSOR]); \
    if (OLD_CURSOR != MENU->CURSOR) { \
      PLAY(SOUND); \
    } \
    DONE \
  } \
  if (TRIGGER & PAD_ANY_DOWN) { \
    ROW = MENU->CURSOR; \
    OLD_CURSOR = ROW; \
    MENU->ROWS[OLD_CURSOR].FLAGS &= ~PART_CHOSEN; \
    do { \
      MENU->CURSOR++; \
      if (MENU->CURSOR > LAST) { \
        MENU->CURSOR = 0; \
      } \
    } while (SKIPS); \
    MENU->ROWS[MENU->CURSOR].FLAGS |= PART_CHOSEN; \
    MOVE_DRAGON(SHOWN, MENU->ROWS[MENU->CURSOR]); \
    if (OLD_CURSOR != MENU->CURSOR) { \
      PLAY(SOUND); \
    } \
    DONE \
  }

#define MOVE_IN_ENTRIES(ROW, CURSOR, DONE) \
  MOVE_CURSOR(ROW, ITEMS, CURSOR, &MENU->CURSORS[0], MENU->LIST_COUNT - 1, 0, "SFX_SYS_CURSOR_WINDOW_MOVE1", DONE)
#define MOVE_IN_FILES(ROW, CURSOR, SHOWN, SKIPS) \
  MOVE_CURSOR(ROW, SLOTS, CURSOR, SHOWN, SAVE_FILES - 1, SKIPS, "SFX_SYS_FILE_SELECT1", ;)
#define HAS_SAVE(FILE) (MENU->SLOTS[FILE].FLAGS & FILE_HAS_SAVE)

#define CLEAR_ENTRIES \
  for (i = 0; i < FILE_MENU_ITEMS; i++) { \
    FileMenuEntryClear(&MENU->ITEMS[i]); \
  }

#define CLEAR_FILES \
  for (i = 0; i < SAVE_FILES; i++) { \
    FileClear(&MENU->SLOTS[i]); \
  }

// lets the five files come in
#define BEGIN_FILES \
  for (i = 0; i < SAVE_FILES; i++) { \
    FileClear(&MENU->SLOTS[i]); \
    FileInit(&MENU->SLOTS[i], i); \
  }

static inline void add_entry(FileMenuState *MENU, s16 TYPE) {
  s8 ROW = MENU->LIST_COUNT;

  FileMenuEntryInit(&MENU->ITEMS[ROW], ROW, TYPE);
  MENU->LIST_COUNT++;
}

// the entries go out to the side
#define CLOSE_ENTRIES \
  for (i = 0; i < MENU->LIST_COUNT; i++) { \
    MENU->ITEMS[i].STATE = PART_LEAVES; \
  } \
  FileMenuCursorHide(&MENU->CURSORS[0]); \
  FileMenuCursorHide(&MENU->CURSORS[1]);

// the title and the files go out to the side
static inline void close_files(FileMenuState *MENU) {
  MENU->ITEMS[0].STATE = PART_TITLE_LEAVES;
  MENU->SLOTS[0].STATE = PART_LEAVES;
  MENU->SLOTS[1].STATE = PART_LEAVES;
  MENU->SLOTS[2].STATE = PART_LEAVES;
  MENU->SLOTS[3].STATE = PART_LEAVES;
  MENU->SLOTS[4].STATE = PART_LEAVES;
  FileMenuCursorHide(&MENU->CURSORS[0]);
  FileMenuCursorHide(&MENU->CURSORS[1]);
}

// the difficulty the player has chosen. in japanese the three are normal, hard and maniac, elsewhere easy, normal and hard
#define CHOOSE_DIFFICULTY(DIFFICULTY, IS_JAPANESE) \
  IS_JAPANESE = SystemGetLanguage(&SYSTEM_RECORD) == LANGUAGE_JAPANESE; \
  switch (MENU->DIFFICULTY_ANSWER) { \
  case 0: \
    DIFFICULTY = (u8)IS_JAPANESE ? DIFFICULTY_NORMAL : DIFFICULTY_EASY; \
    break; \
  case 1: \
    DIFFICULTY = (u8)IS_JAPANESE ? DIFFICULTY_HARD : DIFFICULTY_NORMAL; \
    break; \
  case 2: \
    DIFFICULTY = (u8)IS_JAPANESE ? DIFFICULTY_MANIAC : DIFFICULTY_HARD; \
    break; \
  }

// the file the suspend was made from
static inline u8 suspended_file(void) {
  if (CardGetSuspend() != NULL) {
    return SaveGetSuspendedFile(CardGetSuspend());
  }
  return 0xFF;
}

// loads the pictures with the names of the CHAPTERS and of the two that a file can always show. LAST is the last one in the list
static inline void load_titles(FileMenuProc *PROC, s32 *CHAPTERS, s32 LAST) {
  CHAPTERS[(u32)(LAST + 1)] = CHAPTER_EPILOGUE;
  CHAPTERS[(u32)(LAST + 2)] = CHAPTER_TITLE_NO_DATA;
  CHAPTERS[(u32)(LAST + 3)] = -1;
  ChapterTitlesLoad(CHAPTERS, (sptr)PROC);
}

// loads the pictures with the names of the chapters that the files can show after a chapter: those of the saves, the chapter that
// is over and the two before it
static inline void load_titles_to_save(FileMenuProc *PROC) {
  s32 CHAPTERS[10];
  s32 i;
  s32 COUNT = 0;
  s32 *NEXT = CHAPTERS;

  for (i = 0; i < SAVE_FILES; i++) {
    if (CardGetFile(i) != NULL) {
      *NEXT++ = SaveGetChapter(CardGetFile(i));
      COUNT++;
    }
  }
  if (BMGetChapter(&lbl_8033A708) - 2 >= 1) {
    CHAPTERS[COUNT++] = BMGetChapter(&lbl_8033A708) - 2;
  }
  if (BMGetChapter(&lbl_8033A708) - 1 >= 1) {
    CHAPTERS[COUNT++] = BMGetChapter(&lbl_8033A708) - 1;
  }
  CHAPTERS[COUNT] = BMGetChapter(&lbl_8033A708);
  load_titles(PROC, CHAPTERS, COUNT);
}

// the file menu. what it does at the moment is in STATE, and FileMenuWait holds it for some ticks where something has to move
// first. the question boxes run as processes of their own, so the next step finds the answer in ANSWER
void FileMenuUpdate(FileMenuProc *PROC) {
  s16 X;
  s16 Y;
  u8 HAS_MOVED;
  s32 DIFFICULTY;
  s32 IS_JAPANESE;
  s8 ROW;
  s32 OLD_CURSOR;
  s32 *NEXT;
  s32 i;
  s32 COUNT;
  u32 PRESSED;
  u32 TRIGGER;
  s32 CHAPTERS[10];
  FileMenuState *MENU;

  MENU = PROC->W.MENU;
  PRESSED = PadGetPressed(PLAYER_PAD);
  TRIGGER = PadGetTrigger(PLAYER_PAD);
  if (FILE_MENU_TEST_CHAPTER_IS_SET == 0) {
    FILE_MENU_TEST_CHAPTER = 1;
    FILE_MENU_TEST_CHAPTER_IS_SET = 1;
  }
  switch (MENU->STATE) {
  // back here the menu begins again, with the cursor where it was
  case STEP_OPEN_CARD:
    OLD_CURSOR = MENU->LIST_CURSOR;
    FileMenuReset(PROC);
    MENU->LIST_CURSOR = OLD_CURSOR;
    CardClose(&MEMORY_CARD);
    CardOpen(&MEMORY_CARD, PROC, MENU->MODE == FILE_MENU_SAVES);
    MENU->STATE = STEP_CARD_OPENED;
    return;
  case STEP_CARD_OPENED:
    switch (vm_MCResult()) {
    case CARD_STATUS_BUSY:
      MENU->STATE = STEP_OPEN_CARD;
      return;
    case CARD_STATUS_NO_CARD:
      MENU->STATE = STEP_NO_CARD;
      return;
    case CARD_STATUS_SECTOR_SIZE:
      MENU->STATE = STEP_SECTOR_SIZE;
      return;
    case CARD_STATUS_WRONG_DEVICE:
      MENU->STATE = STEP_WRONG_DEVICE;
      return;
    case CARD_STATUS_BROKEN:
    case CARD_STATUS_OTHER_ENCODING:
      MENU->STATE = STEP_BROKEN;
      return;
    case CARD_STATUS_IO_ERROR:
      MENU->STATE = STEP_IO_ERROR;
      return;
    case CARD_STATUS_NO_FILE:
      MENU->STATE = STEP_NO_FILE;
      return;
    case CARD_STATUS_SAVE_LOST:
      MENU->STATE = STEP_SAVE_LOST;
      return;
    case CARD_STATUS_OK:
      if (MENU->MODE != FILE_MENU_SAVES) {
        // the pictures with the names of the chapters that the files can show
        NEXT = CHAPTERS;
        COUNT = 0;
        for (i = 0; i < SAVE_FILES; i++) {
          if (CardGetFile(i) != NULL) {
            *NEXT++ = SaveGetChapter(CardGetFile(i));
            COUNT++;
          }
        }
        CHAPTERS[COUNT] = 1;
        load_titles(PROC, CHAPTERS, COUNT);
      } else {
        load_titles_to_save(PROC);
      }
      switch (MENU->MODE) {
      case FILE_MENU_FROM_TITLE:
        MENU->STATE = STEP_LIST_OPEN;
        return;
      case FILE_MENU_SAVES:
        MENU->STATE = STEP_SAVE_OPEN;
        return;
      case FILE_MENU_FROM_EXTRAS:
        MENU->MODE = FILE_MENU_FROM_TITLE;
        if (SystemIsFinished(&SYSTEM_RECORD)) {
          MENU->STATE = STEP_EXTRAS_OPEN;
          return;
        }
        MENU->STATE = STEP_LIST_OPEN;
        return;
      }
      break;
    case CARD_STATUS_OTHER_CARD:
      MENU->STATE = STEP_OTHER_CARD;
      return;
    case CARD_STATUS_FATAL:
      MENU->STATE = STEP_FATAL;
      return;
    default:
      MENU->STATE = STEP_NO_CARD;
      return;
    }
    break;

  // no card. a goes on without one, b leaves
  case STEP_NO_CARD:
    show_error(MENU, "FM_ERR_NOCARD");
    MENU->STATE = STEP_ERROR_HINT;
    return;
  case STEP_ERROR_HINT:
    if (MENU->MODE == FILE_MENU_SAVES) {
      MENU->STATE = STEP_RETRY_HINT;
      return;
    }
    sprintf(MENU->HINT, "#P027%s\201@#P028%s", MessageGet("FM_remain"), MessageGet("FM_END"));
    MENU->STATE = STEP_ERROR;
    // fall through
  case STEP_ERROR:
    if (PRESSED & PAD_KEY_A) {
      MessageBoxClose(&MENU->BOX);
      MENU->STATE = STEP_ASK_NO_CARD;
      PLAY("SFX_SYS_SELECT1");
      MENU->HINT[0] = 0;
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      leave_for(PROC, MENU, SCENE_BACK_TO_TITLE);
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    break;
  case STEP_ASK_NO_CARD:
    FileMenuAsk("FM_Q_START_NO_CARD", 1, 1, 0, "SFX_SYS_SELECT1", 0, PROC);
    MENU->STATE = STEP_NO_CARD_ANSWER;
    return;
  case STEP_NO_CARD_ANSWER:
    if (MENU->ANSWER == 0) {
      MENU->STATE = STEP_NO_CARD_DIFFICULTY;
      MessageBoxOpen(&MENU->BOX, MessageGet("FM_Q_SELECT_RANK"), 1, 0, ANSWERS_DIFFICULTY);
      begin_answers(MENU);
      return;
    }
    leave_for(PROC, MENU, SCENE_BACK_TO_TITLE);
    return;
  case STEP_NO_CARD_DIFFICULTY:
    OLD_CURSOR = MENU->ANSWER;
    HAS_MOVED = 0;
    if (PRESSED & PAD_KEY_A) {
      PLAY("SFX_SYS_SELECT3");
      MENU->DIFFICULTY_ANSWER = MENU->ANSWER;
      MENU->STATE = STEP_NO_CARD_START;
      MENU->FIXED_GROWTH = 0;
      close_answers(PROC, MENU);
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      PLAY("SFX_SYS_CANCEL1");
      leave_for(PROC, MENU, SCENE_BACK_TO_TITLE);
    }
    MOVE_ANSWER(2)
    SHOW_ANSWER(X, Y, ;)
    break;
  case STEP_NO_CARD_START:
    CHOOSE_DIFFICULTY(DIFFICULTY, IS_JAPANESE)
    NewGameWithoutCard(&MEMORY_CARD, DIFFICULTY, MENU->FIXED_GROWTH != 0);
    leave_for(PROC, MENU, SCENE_CLEAR_UNITS);
    return;

  // a card the game can't use
  case STEP_SECTOR_SIZE:
    show_error(MENU, "FM_ERR_N8192");
    MENU->STATE = STEP_ERROR_HINT;
    return;
  case STEP_WRONG_DEVICE:
    show_error(MENU, "FM_ERR_WRONG");
    MENU->STATE = STEP_ERROR_HINT;
    return;

  // a damaged card. the game asks twice before it formats it
  case STEP_BROKEN:
    if (MENU->MODE == FILE_MENU_SAVES) {
      show_error(MENU, "FM_ERR_BROKEN3");
      MENU->STATE = STEP_RETRY_HINT;
      return;
    }
    PLAY("SFX_SYS_SAVE_ERROR1");
    FileMenuAsk("FM_ERR_BROKEN", 1, 1, 0, "SFX_SYS_SELECT1", 1, PROC);
    MENU->STATE = STEP_FORMAT_ANSWER;
    return;
  case STEP_FORMAT_ANSWER:
    if (MENU->ANSWER == 0) {
      FileMenuAsk("FM_Q_INIT_CARD", 1, 1, 0, "SFX_SYS_SELECT1", 0, PROC);
      MENU->STATE = STEP_FORMAT_ANSWER_2;
      return;
    }
    MENU->STATE = STEP_NOT_FORMATTED;
    return;
  case STEP_FORMAT_ANSWER_2:
    if (MENU->ANSWER == 0) {
      MCFormat((sptr)PROC);
      MessageBoxOpen(&MENU->BOX, "FM_INITING_CARD", 0, 0, ANSWERS_YES_NO);
      MENU->STATE = STEP_FORMATTING;
      return;
    }
    MENU->STATE = STEP_NOT_FORMATTED;
    return;
  case STEP_FORMATTING:
    MessageBoxClose(&MENU->BOX);
    MENU->STATE = STEP_FORMATTED;
    FileMenuWait(5, PROC);
    return;
  case STEP_FORMATTED:
    if (vm_MCResult() == CARD_STATUS_OK) {
      FileMenuAsk("FM_INIT_CARD_END", 0, 0, 0, NULL, 0, PROC);
      MENU->STATE = STEP_OPEN_CARD;
      return;
    }
    show_error(MENU, "FM_ERR_INIT_CARD");
    MENU->STATE = STEP_ERROR_HINT;
    return;
  case STEP_NOT_FORMATTED:
    show_error(MENU, "FM_ERR_BROKEN2");
    MENU->STATE = STEP_ERROR_HINT;
    return;

  case STEP_IO_ERROR:
    show_error(MENU, "FM_ERR_IO");
    MENU->STATE = STEP_ERROR_HINT;
    return;

  // a card without the file of the game
  case STEP_NO_FILE:
    if (MENU->MODE == FILE_MENU_SAVES) {
      MENU->STATE = STEP_OTHER_CARD;
      return;
    }
    FileMenuAsk("FM_ERR_NOFILE", 1, 0, 0, "SFX_SYS_SELECT1", 0, PROC);
    MENU->STATE = STEP_CREATE_ANSWER;
    return;
  case STEP_CREATE_ANSWER:
    if (MENU->ANSWER == 0) {
      CardCreate(&MEMORY_CARD, (sptr)PROC);
      MessageBoxOpen(&MENU->BOX, "FM_CREATING", 0, 0, ANSWERS_YES_NO);
      MENU->STATE = STEP_CREATING;
      return;
    }
    MENU->STATE = STEP_ASK_NO_CARD;
    return;
  case STEP_CREATING:
    MessageBoxClose(&MENU->BOX);
    MENU->STATE = STEP_CREATED;
    FileMenuWait(5, PROC);
    return;
  case STEP_CREATED:
    if (vm_MCResult() == CARD_STATUS_OK) {
      FileMenuAsk("FM_CREATE_END", 0, 0, 0, NULL, 0, PROC);
      MENU->STATE = STEP_OPEN_CARD;
      return;
    }
    PLAY("SFX_SYS_SAVE_ERROR1");
    if (vm_MCResult() == CARD_STATUS_IO_ERROR) {
      MessageBoxOpen(&MENU->BOX, "FM_ERR_IO", 0, 1, ANSWERS_YES_NO);
    } else {
      MessageBoxOpen(&MENU->BOX, "FM_ERR_CREATE", 0, 1, ANSWERS_YES_NO);
    }
    MENU->STATE = STEP_ERROR_HINT;
    return;

  // a save was damaged and is gone
  case STEP_SAVE_LOST:
    PLAY("SFX_SYS_SAVE_ERROR1");
    CardSweep(&MEMORY_CARD, PROC);
    MessageBoxOpen(&MENU->BOX, "FM_WRED_RPT", 0, 1, ANSWERS_YES_NO);
    MENU->STATE = STEP_SAVE_LOST_WAIT;
    return;
  case STEP_SAVE_LOST_WAIT:
    if (PRESSED & PAD_KEY_A) {
      MessageBoxClose(&MENU->BOX);
      MENU->STATE = STEP_OPEN_CARD;
      PLAY("SFX_SYS_SELECT1");
      MENU->HINT[0] = 0;
      return;
    }
    break;

  // another card than the game was loaded from
  case STEP_OTHER_CARD:
    show_error(MENU, "FM_ERR_OTHERCARD");
    MENU->STATE = STEP_RETRY_HINT;
    return;
  case STEP_FATAL:
    PLAY("SFX_SYS_SAVE_ERROR1");
    MessageBoxClear(&MENU->BOX);
    MessageBoxOpen(&MENU->BOX, "FM_ERR_FATAL", 1, 1, ANSWERS_YES_NO);
    MENU->STATE = STEP_ERROR_HINT;
    return;

  // a looks at the card again, b leaves
  case STEP_RETRY_HINT:
    if (MENU->MODE == FILE_MENU_SAVES) {
      sprintf(MENU->HINT, "#P027%s\201@#P028%s", MessageGet("FM_CHECK"), MessageGet("FM_END2"));
    } else {
      sprintf(MENU->HINT, "#P027%s\201@#P028%s", MessageGet("FM_CHECK"), MessageGet("FM_END"));
    }
    MENU->STATE = STEP_RETRY;
    // fall through
  case STEP_RETRY:
    if (PRESSED & PAD_KEY_A) {
      MessageBoxClose(&MENU->BOX);
      MENU->STATE = STEP_OPEN_CARD;
      PLAY("SFX_SYS_SELECT1");
      MENU->HINT[0] = 0;
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      leave_for(PROC, MENU, SCENE_BACK_TO_TITLE);
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    break;

  // the main list. it has only what can be done with the saves that are there
  case STEP_LIST_OPEN:
    CLEAR_ENTRIES
    CLEAR_FILES
    MENU->LIST_COUNT = 0;
    COUNT = FileMenuCountSaves();
    if (CardGetSuspend() != NULL) {
      add_entry(MENU, FILE_MENU_CONTINUE);
    }
    if (COUNT >= 1) {
      add_entry(MENU, FILE_MENU_LOAD);
    }
    if (COUNT >= 1 && COUNT < SAVE_FILES) {
      add_entry(MENU, FILE_MENU_COPY);
    }
    if (COUNT >= 1) {
      add_entry(MENU, FILE_MENU_DELETE);
    }
    if (COUNT != SAVE_FILES) {
      add_entry(MENU, FILE_MENU_NEW_GAME);
    }
    if (SystemIsFinished(&SYSTEM_RECORD)) {
      add_entry(MENU, FILE_MENU_EXTRAS);
    }
    PORT_FILE_MENU_ADD(MENU)
    if (MENU->LIST_CURSOR < 0 || MENU->LIST_CURSOR >= MENU->LIST_COUNT) {
      MENU->LIST_CURSOR = 0;
    }
    MENU->ITEMS[MENU->LIST_CURSOR].FLAGS |= PART_CHOSEN;
    MENU->STATE = STEP_LIST_CURSOR;
    MENU->UNUSED = 0;
    FileMenuWait(15, PROC);
    return;
  case STEP_LIST_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->ITEMS[MENU->LIST_CURSOR]);
    MENU->STATE = STEP_LIST;
    // fall through
  case STEP_LIST:
    if (PRESSED & PAD_KEY_A) {
      MENU->STATE = STEP_LIST_CLOSE;
      PLAY("SFX_SYS_SELECT1");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_TO_TITLE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_ENTRIES(ROW, LIST_CURSOR, ;)
    break;

  // a new game: first a file that is free
  case STEP_NEW_OPEN:
    FileMenuSetTitle(MENU, FILE_MENU_NEW_GAME);
    MENU->CURSOR = -1;
    BEGIN_FILES
    for (i = 0; i < SAVE_FILES; i++) {
      FileRefresh(&MENU->SLOTS[i], MENU, 0);
      if (!(MENU->SLOTS[i].FLAGS & FILE_HAS_SAVE) && MENU->CURSOR == -1) {
        MENU->CURSOR = i;
      }
    }
    MENU->SLOTS[MENU->CURSOR].FLAGS |= PART_CHOSEN;
    MENU->STATE = STEP_NEW_CURSOR;
    FileMenuWait(20, PROC);
    return;
  case STEP_NEW_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->SLOTS[MENU->CURSOR]);
    FileMenuSetShade(&MENU->SHADE, 0);
    MENU->STATE = STEP_NEW_FILES;
    // fall through
  case STEP_NEW_FILES:
    if (PRESSED & PAD_KEY_A) {
      if (CardGetSuspend() != NULL) {
        FileMenuAsk("FM_Q_INTR_DELETE", 1, 1, 1, "SFX_SYS_SELECT1", 0, PROC);
        MENU->STATE = STEP_NEW_ANSWER;
        PLAY("SFX_SYS_SELECT1");
        return;
      }
      MENU->STATE = STEP_NEW_ASK_DIFFICULTY;
      PLAY("SFX_SYS_SELECT1");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_FILES_CLOSE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_FILES(ROW, CURSOR, &MENU->CURSORS[0], HAS_SAVE(MENU->CURSOR))
    break;
  // the suspend goes when another game begins
  case STEP_NEW_ANSWER:
    if (MENU->ANSWER == 0) {
      CardEraseSuspend(&MEMORY_CARD, PROC);
      MENU->STATE = STEP_NEW_SUSPEND_GONE;
      return;
    }
    MENU->STATE = STEP_NEW_CURSOR;
    return;
  case STEP_NEW_SUSPEND_GONE:
    if (vm_MCResult() == CARD_STATUS_OK) {
      MENU->STATE = STEP_NEW_ASK_DIFFICULTY;
      FileMenuRemoveMark(&MENU->MARK);
      return;
    }
    report_error(PROC, "FM_ERR_DELETE_INTR");
    MENU->STATE = STEP_NEW_CURSOR;
    return;
  case STEP_NEW_ASK_DIFFICULTY:
    MessageBoxOpen(&MENU->BOX, MessageGet("FM_Q_SELECT_RANK"), 1, 0, ANSWERS_DIFFICULTY);
    begin_answers(MENU);
    FileMenuSetShade(&MENU->SHADE, 102);
    FileMenuSetShadeDepth(&MENU->SHADE, -9);
    MENU->STATE = STEP_NEW_DIFFICULTY;
    // fall through
  case STEP_NEW_DIFFICULTY:
    OLD_CURSOR = MENU->ANSWER;
    HAS_MOVED = 0;
    if (PRESSED & PAD_KEY_A) {
      MENU->DIFFICULTY_ANSWER = MENU->ANSWER;
      if (SystemIsFinished(&SYSTEM_RECORD)) {
        PLAY("SFX_SYS_SELECT1");
        MENU->STATE = STEP_NEW_ASK_GROWTH;
      } else {
        PLAY("SFX_SYS_SELECT3");
        MENU->STATE = STEP_NEW_SAVE;
        MENU->FIXED_GROWTH = 0;
      }
      close_answers(PROC, MENU);
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      PLAY("SFX_SYS_CANCEL1");
      MENU->STATE = STEP_NEW_CURSOR;
      close_answers(PROC, MENU);
    }
    MOVE_ANSWER(2)
    SHOW_ANSWER(X, Y, ;)
    break;
  // after the game was finished once: whether levels bring what luck gives, or the same every time
  case STEP_NEW_ASK_GROWTH:
    MessageBoxOpen(&MENU->BOX, MessageGet("FM_Q_SELECT_EXP"), 1, 0, ANSWERS_GROWTH);
    begin_answers(MENU);
    MENU->STATE = STEP_NEW_GROWTH;
    // fall through
  case STEP_NEW_GROWTH:
    OLD_CURSOR = MENU->ANSWER;
    HAS_MOVED = 0;
    if (PRESSED & PAD_KEY_A) {
      PLAY("SFX_SYS_SELECT3");
      MENU->STATE = STEP_NEW_SAVE;
      MENU->FIXED_GROWTH = MENU->ANSWER;
      close_answers(PROC, MENU);
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      if (SystemIsFinished(&SYSTEM_RECORD)) {
        MENU->STATE = STEP_NEW_ASK_DIFFICULTY;
      } else {
        MENU->STATE = STEP_NEW_CURSOR;
      }
      PLAY("SFX_SYS_CANCEL1");
      close_answers(PROC, MENU);
    }
    MOVE_ANSWER(1)
    SHOW_ANSWER(X, Y, ;)
    break;
  case STEP_NEW_SAVE:
    FileMenuSetShade(&MENU->SHADE, 0);
    CHOOSE_DIFFICULTY(DIFFICULTY, IS_JAPANESE)
    CardNewGame(&MEMORY_CARD, MENU->CURSOR, DIFFICULTY, MENU->FIXED_GROWTH != 0, (sptr)PROC);
    MessageBoxOpen(&MENU->BOX, "FM_SAVING", 0, 0, ANSWERS_YES_NO);
    MENU->STATE = STEP_NEW_SAVING;
    return;
  case STEP_NEW_SAVING:
    MessageBoxClose(&MENU->BOX);
    MENU->STATE = STEP_NEW_SAVED;
    FileMenuWait(5, PROC);
    // fall through
  case STEP_NEW_SAVED:
    if (vm_MCResult() == CARD_STATUS_OK) {
      CardSelectFile(&MEMORY_CARD, MENU->CURSOR);
      MENU->STATE = STEP_NEW_SELECTED;
      return;
    }
    report_error(PROC, "FM_ERR_SAVE");
    MENU->STATE = STEP_NEW_CURSOR;
    return;
  case STEP_NEW_SELECTED:
    if (vm_MCResult() == CARD_STATUS_OK) {
      FileFlash(&MENU->SLOTS[MENU->CURSOR], "SFX_SYS_SAVE_OK1");
      MENU->STATE = STEP_NEW_START;
      FileMenuWait(100, PROC);
      return;
    }
    report_error(PROC, "FM_ERR_START");
    MENU->STATE = STEP_NEW_CURSOR;
    return;
  case STEP_NEW_START:
#ifdef FEPOR_RUNTIME
    fepor_new_game_started();
#endif
    FadeStart(FADE_TO_BLACK, 250);
    GameSetNextScene(SCENE_NEW_GAME);
    GameSetTrialMap(MENU->CURSOR);
    ProcWake(PROC_OF(PROC));
    return;

  // loads a save
  case STEP_LOAD_OPEN:
    FileMenuSetTitle(MENU, FILE_MENU_LOAD);
    MENU->CURSOR = -1;
    BEGIN_FILES
    for (i = 0; i < SAVE_FILES; i++) {
      FileRefresh(&MENU->SLOTS[i], MENU, 0);
      if ((MENU->SLOTS[i].FLAGS & FILE_HAS_SAVE) && (MENU->CURSOR == -1 || i == SystemGetLastFile(&SYSTEM_RECORD))) {
        MENU->CURSOR = i;
      }
    }
    MENU->SLOTS[MENU->CURSOR].FLAGS |= PART_CHOSEN;
    MENU->STATE = STEP_LOAD_CURSOR;
    FileMenuWait(20, PROC);
    return;
  case STEP_LOAD_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->SLOTS[MENU->CURSOR]);
    MENU->STATE = STEP_LOAD_FILES;
    // fall through
  case STEP_LOAD_FILES:
    if (PRESSED & PAD_KEY_A) {
      if (CardGetSuspend() != NULL) {
        FileMenuAsk("FM_Q_INTR_DELETE", 1, 1, 1, "SFX_SYS_SELECT3", 0, PROC);
        MENU->STATE = STEP_LOAD_ANSWER;
        PLAY("SFX_SYS_SELECT1");
        return;
      }
      MENU->STATE = STEP_LOAD_SELECT;
      PLAY("SFX_SYS_SELECT3");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_FILES_CLOSE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_FILES(ROW, CURSOR, &MENU->CURSORS[0], !HAS_SAVE(MENU->CURSOR))
    break;
  case STEP_LOAD_ANSWER:
    if (MENU->ANSWER == 0) {
      CardEraseSuspend(&MEMORY_CARD, PROC);
      MENU->STATE = STEP_LOAD_SUSPEND_GONE;
      return;
    }
    MENU->STATE = STEP_LOAD_CURSOR;
    return;
  case STEP_LOAD_SUSPEND_GONE:
    if (vm_MCResult() == CARD_STATUS_OK) {
      MENU->STATE = STEP_LOAD_SELECT;
      FileMenuRemoveMark(&MENU->MARK);
      return;
    }
    report_error(PROC, "FM_ERR_DELETE_INTR");
    MENU->STATE = STEP_LOAD_CURSOR;
    return;
  case STEP_LOAD_SELECT:
    CardSelectFile(&MEMORY_CARD, MENU->CURSOR);
    MENU->STATE = STEP_LOAD_START;
    FileMenuWait(10, PROC);
    return;
  case STEP_LOAD_START:
    if (vm_MCResult() == CARD_STATUS_OK) {
      FadeStart(FADE_TO_BLACK, 250);
      GameSetNextScene(SCENE_NEW_GAME);
      GameSetTrialMap(MENU->CURSOR);
      ProcWake(PROC_OF(PROC));
      return;
    }
    report_error(PROC, "FM_ERR_LOAD");
    MENU->STATE = STEP_LOAD_CURSOR;
    return;

  // goes on from the suspend, which is erased then. there is nothing to choose, only a and b
  case STEP_CONTINUE_OPEN:
    FileMenuSetTitle(MENU, FILE_MENU_CONTINUE);
    MENU->CURSOR = -1;
    BEGIN_FILES
    for (i = 0; i < SAVE_FILES; i++) {
      FileRefresh(&MENU->SLOTS[i], MENU, 0);
      if ((MENU->SLOTS[i].FLAGS & FILE_HAS_SUSPEND) && MENU->CURSOR == -1) {
        MENU->CURSOR = i;
      }
    }
    MENU->SLOTS[MENU->CURSOR].FLAGS |= PART_CHOSEN;
    MENU->STATE = STEP_CONTINUE_CURSOR;
    FileMenuWait(20, PROC);
    return;
  case STEP_CONTINUE_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->SLOTS[MENU->CURSOR]);
    MENU->STATE = STEP_CONTINUE_FILES;
    // fall through
  case STEP_CONTINUE_FILES:
    if (PRESSED & PAD_KEY_A) {
      MENU->STATE = STEP_CONTINUE_SELECT;
      PLAY("SFX_SYS_SELECT3");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_FILES_CLOSE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    break;
  case STEP_CONTINUE_SELECT:
    CardSelectSuspend(&MEMORY_CARD);
    MENU->STATE = STEP_CONTINUE_SELECTED;
    FileMenuWait(10, PROC);
    return;
  case STEP_CONTINUE_SELECTED:
    if (vm_MCResult() == CARD_STATUS_OK) {
      MENU->STATE = STEP_CONTINUE_ERASE;
      return;
    }
    report_error(PROC, "FM_ERR_CONTINUE");
    MENU->STATE = STEP_CONTINUE_CURSOR;
    return;
  case STEP_CONTINUE_ERASE:
    CardEraseSuspend(&MEMORY_CARD, PROC);
    MENU->STATE = STEP_CONTINUE_START;
    return;
  case STEP_CONTINUE_START:
    if (vm_MCResult() == CARD_STATUS_OK) {
      FileMenuRemoveMark(&MENU->MARK);
      FadeStart(FADE_TO_BLACK, 250);
      GameSetNextScene(SCENE_LOADED_SAVE);
      GameSetTrialMap(MENU->CURSOR);
      ProcWake(PROC_OF(PROC));
      return;
    }
    report_error(PROC, "FM_ERR_DELETE_INTR");
    MENU->STATE = STEP_CONTINUE_CURSOR;
    return;

  // copies a save to a file that is free
  case STEP_COPY_OPEN:
    FileMenuSetTitle(MENU, FILE_MENU_COPY);
    MENU->CURSOR = -1;
    BEGIN_FILES
    FileMenuWait(20, PROC);
    MENU->STATE = STEP_COPY_FILL;
    // fall through
  case STEP_COPY_FILL:
    for (i = 0; i < SAVE_FILES; i++) {
      FileRefresh(&MENU->SLOTS[i], MENU, 0);
      if ((MENU->SLOTS[i].FLAGS & FILE_HAS_SAVE) && MENU->CURSOR == -1) {
        MENU->CURSOR = i;
      }
    }
    MENU->SLOTS[MENU->CURSOR].FLAGS |= PART_CHOSEN;
    FileMenuCursorHide(&MENU->CURSORS[1]);
    MENU->STATE = STEP_COPY_CURSOR;
    return;
  case STEP_COPY_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->SLOTS[MENU->CURSOR]);
    MENU->STATE = STEP_COPY_FROM;
    // fall through
  case STEP_COPY_FROM:
    if (PRESSED & PAD_KEY_A) {
      MENU->TARGET = -1;
      for (i = 0; i < SAVE_FILES; i++) {
        if (CardGetFile(i) != NULL) {
          MENU->SLOTS[i].FLAGS |= FILE_HAS_SAVE;
        } else if (MENU->TARGET == -1) {
          MENU->TARGET = i;
        }
      }
      MENU->SLOTS[MENU->TARGET].FLAGS |= PART_CHOSEN;
      SHOW_DRAGON(&MENU->CURSORS[1], MENU->SLOTS[MENU->TARGET]);
      MENU->STATE = STEP_COPY_TO;
      PLAY("SFX_SYS_SELECT1");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_FILES_CLOSE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_FILES(ROW, CURSOR, &MENU->CURSORS[0], !HAS_SAVE(MENU->CURSOR))
    break;
  case STEP_COPY_TO:
    if (PRESSED & PAD_KEY_A) {
      MENU->STATE = STEP_COPY_WRITE;
      PLAY("SFX_SYS_SELECT1");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_COPY_FILL;
      FileMenuCursorHide(&MENU->CURSORS[1]);
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_FILES(ROW, TARGET, &MENU->CURSORS[1], HAS_SAVE(MENU->TARGET))
    break;
  case STEP_COPY_WRITE:
    CardCopyFile(&MEMORY_CARD, MENU->CURSOR, MENU->TARGET, (sptr)PROC);
    MessageBoxOpen(&MENU->BOX, "FM_COPYING", 0, 0, ANSWERS_YES_NO);
    MENU->STATE = STEP_COPY_WRITTEN;
    return;
  case STEP_COPY_WRITTEN:
    MessageBoxClose(&MENU->BOX);
    MENU->STATE = STEP_COPY_DONE;
    if (vm_MCResult() == CARD_STATUS_OK) {
      FileFlash(&MENU->SLOTS[MENU->TARGET], "SFX_SYS_SAVE_OK1");
      FileMenuWait(100, PROC);
      return;
    }
    FileMenuWait(5, PROC);
    return;
  case STEP_COPY_DONE:
    if (vm_MCResult() == CARD_STATUS_OK) {
      COUNT = FileMenuCountSaves();
      if (COUNT >= 1 && COUNT < SAVE_FILES) {
        MENU->CURSOR = -1;
        MENU->STATE = STEP_COPY_FILL;
        return;
      }
      MENU->STATE = STEP_FILES_CLOSE;
      return;
    }
    report_error(PROC, "FM_ERR_COPY");
    MENU->STATE = STEP_COPY_FILL;
    return;

  // deletes a save, and the suspend that was made from it
  case STEP_DELETE_OPEN:
    FileMenuSetTitle(MENU, FILE_MENU_DELETE);
    MENU->CURSOR = -1;
    BEGIN_FILES
    MENU->STATE = STEP_DELETE_FILL;
    FileMenuWait(20, PROC);
    // fall through
  case STEP_DELETE_FILL:
    for (i = 0; i < SAVE_FILES; i++) {
      FileRefresh(&MENU->SLOTS[i], MENU, 0);
      if ((MENU->SLOTS[i].FLAGS & FILE_HAS_SAVE) && MENU->CURSOR == -1) {
        MENU->CURSOR = i;
      }
    }
    MENU->SLOTS[MENU->CURSOR].FLAGS |= PART_CHOSEN;
    MENU->STATE = STEP_DELETE_CURSOR;
    return;
  case STEP_DELETE_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->SLOTS[MENU->CURSOR]);
    MENU->STATE = STEP_DELETE_FILES;
    // fall through
  case STEP_DELETE_FILES:
    if (PRESSED & PAD_KEY_A) {
      FileMenuAsk("FM_Q_SURE_DELETE", 1, 1, 1, "SFX_SYS_SELECT1", 0, PROC);
      MENU->STATE = STEP_DELETE_ANSWER;
      PLAY("SFX_SYS_SELECT1");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_FILES_CLOSE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_FILES(ROW, CURSOR, &MENU->CURSORS[0], !HAS_SAVE(MENU->CURSOR))
    break;
  case STEP_DELETE_ANSWER:
    if (MENU->ANSWER == 0) {
      if (MENU->CURSOR == suspended_file()) {
        MENU->STATE = STEP_DELETE_SUSPEND;
        return;
      }
      MENU->STATE = STEP_DELETE_ERASE;
      return;
    }
    MENU->STATE = STEP_DELETE_FILL;
    return;
  case STEP_DELETE_SUSPEND:
    CardEraseSuspend(&MEMORY_CARD, PROC);
    MENU->STATE = STEP_DELETE_SUSPEND_GONE;
    return;
  case STEP_DELETE_SUSPEND_GONE:
    if (vm_MCResult() == CARD_STATUS_OK) {
      MENU->STATE = STEP_DELETE_ERASE;
      FileMenuRemoveMark(&MENU->MARK);
      return;
    }
    report_error(PROC, "FM_ERR_DELETE_INTR");
    MENU->STATE = STEP_DELETE_FILL;
    return;
  case STEP_DELETE_ERASE:
    MessageBoxOpen(&MENU->BOX, "FM_DELETING", 0, 0, ANSWERS_YES_NO);
    CardEraseFile(&MEMORY_CARD, MENU->CURSOR, (sptr)PROC);
    MENU->STATE = STEP_DELETE_ERASING;
    return;
  case STEP_DELETE_ERASING:
    MessageBoxClose(&MENU->BOX);
    MENU->STATE = STEP_DELETE_ERASED;
    FileMenuWait(5, PROC);
    return;
  case STEP_DELETE_ERASED:
    FileMenuCursorHide(&MENU->CURSORS[0]);
    MENU->STATE = STEP_DELETE_DONE;
    if (vm_MCResult() == CARD_STATUS_OK) {
      FileFlash(&MENU->SLOTS[MENU->CURSOR], "SFX_SYS_SAVE_DELETE1");
      FileMenuWait(100, PROC);
      return;
    }
    FileMenuWait(5, PROC);
    return;
  case STEP_DELETE_DONE:
    if (vm_MCResult() == CARD_STATUS_OK) {
      if (FileMenuCountSaves() >= 1) {
        MENU->CURSOR = -1;
        MENU->STATE = STEP_DELETE_FILL;
        return;
      }
      MENU->STATE = STEP_FILES_CLOSE;
      return;
    }
    report_error(PROC, "FM_ERR_DELETE");
    if (FileMenuCountSaves() >= 1) {
      MENU->CURSOR = -1;
      MENU->STATE = STEP_DELETE_FILL;
      return;
    }
    MENU->STATE = STEP_FILES_CLOSE;
    return;
  case STEP_DELETE_MESSAGE:
    if (PRESSED & PAD_KEY_A) {
      MessageBoxClose(&MENU->BOX);
      MENU->STATE = STEP_DELETE_FILL;
      return;
    }
    break;

  // the save at the end of a chapter. any file will do, the one used last comes first
  case STEP_SAVE_OPEN:
    FileMenuSetTitle(MENU, FILE_MENU_SAVE);
    MENU->CURSOR = SystemGetLastFile(&SYSTEM_RECORD);
    BEGIN_FILES
    for (i = 0; i < SAVE_FILES; i++) {
      FileRefresh(&MENU->SLOTS[i], MENU, 0);
    }
    MENU->SLOTS[MENU->CURSOR].FLAGS |= PART_CHOSEN;
    MENU->STATE = STEP_SAVE_CURSOR;
    FileMenuWait(20, PROC);
    return;
  case STEP_SAVE_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->SLOTS[MENU->CURSOR]);
#ifdef FEPOR_RUNTIME
    fepor_chapter_save_selection(0);
#endif
    MENU->STATE = STEP_SAVE_FILES;
    // fall through
  case STEP_SAVE_FILES:
    if (PRESSED & PAD_KEY_A) {
      FileMenuAsk("FM_Q_SURE_SAVE", 1, 1, 1, "SFX_SYS_SELECT3", 0, PROC);
#ifdef FEPOR_RUNTIME
      fepor_chapter_save_selection(1);
#endif
      MENU->STATE = STEP_SAVE_ANSWER;
      PLAY("SFX_SYS_SELECT1");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_SAVE_LEAVE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_FILES(ROW, CURSOR, &MENU->CURSORS[0], 0)
    break;
  case STEP_SAVE_ANSWER:
    if (MENU->ANSWER == 0) {
      MENU->STATE = STEP_SAVE_WRITE;
      return;
    }
    MENU->STATE = STEP_SAVE_CURSOR;
    return;
  case STEP_SAVE_WRITE:
    CardSaveGame(&MEMORY_CARD, MENU->CURSOR, (sptr)PROC);
    MessageBoxOpen(&MENU->BOX, "FM_SAVING", 0, 0, ANSWERS_YES_NO);
    MENU->STATE = STEP_SAVE_WRITTEN;
    return;
  case STEP_SAVE_WRITTEN:
    switch (vm_MCResult()) {
    case CARD_STATUS_OK:
      MENU->STATE = STEP_SAVE_WAIT;
      return;
    case CARD_STATUS_OTHER_CARD:
      report_error(PROC, "FM_ERR_OTHERCARD");
      MENU->STATE = STEP_SAVE_CURSOR;
      return;
    default:
      report_error(PROC, "FM_ERR_SAVE");
      MENU->STATE = STEP_SAVE_CURSOR;
      return;
    }
    break;
  case STEP_SAVE_WAIT:
    MENU->STATE = STEP_SAVE_CLOSE_MESSAGE;
    return;
  case STEP_SAVE_CLOSE_MESSAGE:
    MessageBoxClose(&MENU->BOX);
    MENU->STATE = STEP_SAVE_DONE;
    FileMenuWait(5, PROC);
    return;
  case STEP_SAVE_DONE:
    FileFlash(&MENU->SLOTS[MENU->CURSOR], "SFX_SYS_SAVE_OK1");
    MENU->STATE = STEP_SAVE_LEAVE;
    FileMenuWait(100, PROC);
    return;
  case STEP_SAVE_LEAVE:
    FadeStart(FADE_TO_BLACK, 250);
    CardClose(&MEMORY_CARD);
    ProcWake(PROC_OF(PROC));
    return;

  // the extras
  case STEP_EXTRAS_OPEN:
    CLEAR_ENTRIES
    CLEAR_FILES
    MENU->LIST_COUNT = 0;
    for (i = 0; i < SAVE_FILES; i++) {
      if (CardFindFinishedGame(i) != NULL) {
        add_entry(MENU, FILE_MENU_TRIAL_MAPS);
        break;
      }
    }
    if (SystemIsFinished(&SYSTEM_RECORD)) {
      add_entry(MENU, FILE_MENU_ILLUSTRATIONS);
      add_entry(MENU, FILE_MENU_SOUND_ROOM);
      add_entry(MENU, FILE_MENU_THEATER);
      add_entry(MENU, FILE_MENU_LINK);
    }
    if (FILE_MENU_EXTRAS_CURSOR < 0) {
      FILE_MENU_EXTRAS_CURSOR = 0;
    }
    if (FILE_MENU_EXTRAS_CURSOR > MENU->LIST_COUNT) {
      FILE_MENU_EXTRAS_CURSOR = MENU->LIST_COUNT - 1;
    }
    MENU->CURSOR = FILE_MENU_EXTRAS_CURSOR;
    MENU->ITEMS[MENU->CURSOR].FLAGS |= PART_CHOSEN;
    MENU->STATE = STEP_EXTRAS_CURSOR;
    MENU->UNUSED = 0;
    FileMenuWait(15, PROC);
    return;
  case STEP_EXTRAS_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->ITEMS[MENU->CURSOR]);
    MENU->STATE = STEP_EXTRAS;
    // fall through
  case STEP_EXTRAS:
    if (PRESSED & PAD_KEY_A) {
      switch (MENU->ITEMS[MENU->CURSOR].TYPE) {
      case FILE_MENU_TRIAL_MAPS:
        MENU->STATE = STEP_TRIAL_MAPS;
        break;
      case FILE_MENU_ILLUSTRATIONS:
        MENU->STATE = STEP_ILLUSTRATIONS;
        break;
      case FILE_MENU_SOUND_ROOM:
        MENU->STATE = STEP_SOUND_ROOM;
        break;
      case FILE_MENU_THEATER:
        MENU->STATE = STEP_THEATER;
        break;
      case FILE_MENU_LINK:
        MENU->STATE = STEP_LINK;
        break;
      }
      PLAY("SFX_SYS_SELECT1");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_EXTRAS_CLOSE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_ENTRIES(ROW, CURSOR, FILE_MENU_EXTRAS_CURSOR = MENU->CURSOR;)
    break;
  case STEP_SOUND_ROOM:
    FadeStart(FADE_TO_BLACK, 250);
    MENU->STATE = STEP_SOUND_ROOM_START;
    // fall through
  case STEP_SOUND_ROOM_START:
    leave(PROC, SCENE_SOUND_ROOM);
    return;
  case STEP_ILLUSTRATIONS:
    FadeStart(FADE_TO_BLACK, 250);
    MENU->STATE = STEP_ILLUSTRATIONS_START;
    // fall through
  case STEP_ILLUSTRATIONS_START:
    leave(PROC, SCENE_ILLUSTRATIONS);
    return;
  case STEP_THEATER:
    FadeStart(FADE_TO_BLACK, 250);
    MENU->STATE = STEP_THEATER_START;
    // fall through
  case STEP_THEATER_START:
    leave(PROC, SCENE_THEATER);
    return;
  case STEP_LINK:
    FadeStart(FADE_TO_BLACK, 250);
    MENU->STATE = STEP_LINK_START;
    // fall through
  case STEP_LINK_START:
    leave(PROC, SCENE_GBA_LINK);
    return;

  // the trial maps are played with the units of a finished game
  case STEP_TRIAL_MAPS:
    CLOSE_ENTRIES
    MENU->STATE = STEP_TRIAL_MAPS_OPEN;
    FileMenuWait(15, PROC);
    return;
  case STEP_TRIAL_MAPS_OPEN:
    FileMenuSetTitle(MENU, FILE_MENU_TRIAL_MAPS);
    MENU->TARGET = -1;
    BEGIN_FILES
    for (i = 0; i < SAVE_FILES; i++) {
      FileRefresh(&MENU->SLOTS[i], MENU, 0);
      if ((MENU->SLOTS[i].FLAGS & FILE_HAS_SAVE) && FileIsFinishedGame(&MENU->SLOTS[i]) && MENU->TARGET == -1) {
        MENU->TARGET = i;
      }
    }
    MENU->SLOTS[MENU->TARGET].FLAGS |= PART_CHOSEN;
    MENU->STATE = STEP_TRIAL_MAPS_CURSOR;
    FileMenuWait(20, PROC);
    return;
  case STEP_TRIAL_MAPS_CURSOR:
    SHOW_DRAGON(&MENU->CURSORS[0], MENU->SLOTS[MENU->TARGET]);
    MENU->STATE = STEP_TRIAL_MAPS_FILES;
    // fall through
  case STEP_TRIAL_MAPS_FILES:
    if (PRESSED & PAD_KEY_A) {
      if (CardGetSuspend() != NULL) {
        FileMenuAsk("FM_Q_INTR_DELETE", 1, 1, 1, "SFX_SYS_SELECT3", 0, PROC);
        MENU->STATE = STEP_TRIAL_MAPS_ANSWER;
        PLAY("SFX_SYS_SELECT1");
        return;
      }
      MENU->STATE = STEP_TRIAL_MAPS_SELECT;
      PLAY("SFX_SYS_SELECT3");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      MENU->STATE = STEP_TRIAL_MAPS_CLOSE;
      PLAY("SFX_SYS_CANCEL1");
      return;
    }
    MOVE_IN_FILES(ROW, TARGET, &MENU->CURSORS[0], !HAS_SAVE(MENU->TARGET) || !FileIsFinishedGame(&MENU->SLOTS[MENU->TARGET]))
    break;
  case STEP_TRIAL_MAPS_ANSWER:
    if (MENU->ANSWER == 0) {
      CardEraseSuspend(&MEMORY_CARD, PROC);
      MENU->STATE = STEP_TRIAL_MAPS_SUSPEND_GONE;
      return;
    }
    MENU->STATE = STEP_TRIAL_MAPS_CURSOR;
    return;
  case STEP_TRIAL_MAPS_SUSPEND_GONE:
    if (vm_MCResult() == CARD_STATUS_OK) {
      MENU->STATE = STEP_TRIAL_MAPS_SELECT;
      FileMenuRemoveMark(&MENU->MARK);
      return;
    }
    report_error(PROC, "FM_ERR_DELETE_INTR");
    MENU->STATE = STEP_TRIAL_MAPS_CURSOR;
    return;
  case STEP_TRIAL_MAPS_SELECT:
    CardSelectFile(&MEMORY_CARD, MENU->TARGET);
    MENU->STATE = STEP_TRIAL_MAPS_START;
    FileMenuWait(10, PROC);
    return;
  case STEP_TRIAL_MAPS_START:
    if (vm_MCResult() == CARD_STATUS_OK) {
      FadeStart(FADE_TO_BLACK, 250);
      leave(PROC, SCENE_TRIAL_MAPS);
      return;
    }
    report_error(PROC, "FM_ERR_LOAD");
    MENU->STATE = STEP_TRIAL_MAPS_CURSOR;
    return;
  case STEP_TRIAL_MAPS_CLOSE:
    close_files(MENU);
    MENU->STATE = STEP_TRIAL_MAPS_CLOSED;
    FileMenuWait(20, PROC);
    // fall through
  case STEP_TRIAL_MAPS_CLOSED:
    MENU->STATE = STEP_EXTRAS_OPEN;
    return;

  case STEP_TO_TITLE:
    CLOSE_ENTRIES
    FadeStart(FADE_TO_BLACK, 250);
    MENU->STATE = STEP_TO_TITLE_START;
    // fall through
  case STEP_TO_TITLE_START:
    leave(PROC, SCENE_BACK_TO_TITLE);
    return;
  case STEP_EXTRAS_CLOSE:
    CLOSE_ENTRIES
    MENU->STATE = STEP_EXTRAS_CLOSED;
    FileMenuWait(30, PROC);
    // fall through
  case STEP_EXTRAS_CLOSED:
    MENU->STATE = STEP_OPEN_CARD;
    return;
  case STEP_FILES_CLOSE:
    close_files(MENU);
    MENU->STATE = STEP_FILES_CLOSED;
    FileMenuWait(20, PROC);
    // fall through
  case STEP_FILES_CLOSED:
    MENU->STATE = STEP_OPEN_CARD;
    return;
  case STEP_LIST_CLOSE:
    CLOSE_ENTRIES
    MENU->STATE = STEP_LIST_CLOSED;
    FileMenuWait(15, PROC);
    return;
  case STEP_LIST_CLOSED: {
    s16 TYPE = MENU->ITEMS[MENU->LIST_CURSOR].TYPE;

    PORT_FILE_MENU_OPEN(PROC, MENU, TYPE)
    switch (TYPE) {
    case FILE_MENU_NEW_GAME:
      MENU->STATE = STEP_NEW_OPEN;
      return;
    case FILE_MENU_LOAD:
      MENU->STATE = STEP_LOAD_OPEN;
      return;
    case FILE_MENU_CONTINUE:
      MENU->STATE = STEP_CONTINUE_OPEN;
      return;
    case FILE_MENU_COPY:
      MENU->STATE = STEP_COPY_OPEN;
      return;
    case FILE_MENU_DELETE:
      MENU->STATE = STEP_DELETE_OPEN;
      return;
    case FILE_MENU_EXTRAS:
      MENU->STATE = STEP_EXTRAS_OPEN;
      return;
    }
    break;
  }

  // a new game at the prologue or at chapter 9, 13 or 16
  case STEP_TEST_ASK_CHAPTER:
    MENU->STATE = STEP_TEST_CHAPTER;
    MessageBoxOpen(&MENU->BOX, MessageGet("Please Select Chapter"), 1, 0, ANSWERS_TEST_CHAPTER);
    begin_answers(MENU);
    return;
  case STEP_TEST_CHAPTER:
    OLD_CURSOR = MENU->ANSWER;
    HAS_MOVED = 0;
    if (PRESSED & PAD_KEY_A) {
      PLAY("SFX_SYS_SELECT1");
      switch (MENU->ANSWER) {
      case 0:
        FILE_MENU_TEST_CHAPTER = 1;
        break;
      case 1:
        FILE_MENU_TEST_CHAPTER = 10;
        break;
      case 2:
        FILE_MENU_TEST_CHAPTER = 14;
        break;
      case 3:
        FILE_MENU_TEST_CHAPTER = 17;
        break;
      }
      MENU->STATE = STEP_TEST_DIFFICULTY;
      MessageBoxOpen(&MENU->BOX, MessageGet("FM_Q_SELECT_RANK"), 1, 0, ANSWERS_DIFFICULTY);
      begin_answers(MENU);
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      PLAY("SFX_SYS_CANCEL1");
      leave_for(PROC, MENU, SCENE_BACK_TO_TITLE);
    }
    MOVE_ANSWER(3)
    SHOW_ANSWER(X, Y, FOURTH_ANSWER(X, Y))
    break;
  case STEP_TEST_DIFFICULTY:
    OLD_CURSOR = MENU->ANSWER;
    HAS_MOVED = 0;
    if (PRESSED & PAD_KEY_A) {
      if (MENU->BOX.ANSWER == 0) {
        PLAY("SFX_SYS_SELECT3");
        MENU->STATE = STEP_TEST_START;
        close_answers(PROC, MENU);
        return;
      }
      PLAY("SFX_SYS_MISS1");
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      PLAY("SFX_SYS_CANCEL1");
      MENU->STATE = STEP_TEST_ASK_CHAPTER;
    }
    MOVE_ANSWER(2)
    SHOW_ANSWER(X, Y, ;)
    break;
  case STEP_TEST_START:
    SystemMakeInvalid(&SYSTEM_RECORD);
    NewGameWithoutCard(&MEMORY_CARD, DIFFICULTY_NORMAL, 0);
    BMSetChapter(&lbl_8033A708, FILE_MENU_TEST_CHAPTER);
    GameSetNextScene(SCENE_CHAPTER);
    FadeStart(FADE_TO_BLACK, 250);
    ProcWake(PROC_OF(PROC));
    CardClose(&MEMORY_CARD);
    break;
  }
}

// whether the save is a finished game, which the trial maps need
u8 FileIsFinishedGame(FileMenuSlot *FILE) {
  return FILE->CHAPTER == CHAPTER_EPILOGUE;
}

// lets a file flash and show what is in it now
void FileFlash(FileMenuSlot *FILE, char *SOUND) {
  FILE->STATE = PART_FLASHES;
  if (SOUND != NULL) {
    PLAY(SOUND);
  }
}

void FileMenuSetShadeDepth(FileMenuShade *SHADE, s16 DEPTH) {
  SHADE->DEPTH = DEPTH;
}

// the suspend is erased, so its mark spins away
void FileMenuRemoveMark(FileMenuMark *MARK) {
  MARK->STATE = PART_FLASHES;
  MARK->TIMER = 0;
  MARK->DURATION = 24;
}

void FileMenuSetShade(FileMenuShade *SHADE, s8 ALPHA) {
  SHADE->ALPHA = ALPHA;
}

static inline SaveSlot801E4640 *find_suspend(void) {
  SaveSlot801E4640 *SAVE = CardFindSuspend(&MEMORY_CARD);

  if (SAVE != NULL && SAVE->STATE == SAVE_SUSPEND) {
    return SAVE;
  }
  return NULL;
}

static inline SaveSlot801E4640 *find_save(s32 FILE_ID) {
  SaveSlot801E4640 *SAVE = CardFindFile(&MEMORY_CARD, FILE_ID);

  if (SAVE != NULL && SAVE->STATE == SAVE_FILE) {
    return SAVE;
  }
  return NULL;
}

// takes over from the card what a file shows. FADES lets the new content fade in over the old one
inline void FileRefresh(FileMenuSlot *FILE, FileMenuState *MENU, u8 FADES) {
  u8 SUSPENDED;
  SaveSlot801E4640 *SAVE;

  if (FILE->FLAGS & FILE_WAS_FILLED) {
    FILE->OLD_PICTURE = FILE->PICTURE;
    FILE->OLD_CHAPTER = FILE->CHAPTER;
    strcpy(FILE->OLD_NAME, FILE->NAME);
    if (FADES) {
      FILE->ALPHA = 0;
    }
    if (FILE->FLAGS & FILE_HAS_SAVE) {
      FILE->FLAGS |= FILE_HAD_SAVE;
    } else {
      FILE->FLAGS &= ~FILE_HAD_SAVE;
    }
  } else {
    FILE->FLAGS |= FILE_WAS_FILLED;
  }
  if (find_suspend() != NULL) {
    SUSPENDED = find_suspend()->SUSPENDED_FILE;
  } else {
    SUSPENDED = 0xFF;
  }
  FILE->FLAGS |= PART_SHOWN;
  FILE->FLAGS &= ~FILE_HAS_SAVE;
  FILE->FLAGS &= ~FILE_HAS_SUSPEND;
  FILE->FLAGS &= ~PART_CHOSEN;
  if (find_save(FILE->FILE_ID) != NULL) {
    SAVE = find_save(FILE->FILE_ID);
    FILE->FLAGS |= FILE_HAS_SAVE;
    FILE->CHAPTER = SAVE->CHAPTER;
    if (FILE->FILE_ID == SUSPENDED) {
      FILE->FLAGS |= FILE_HAS_SUSPEND;
      MENU->MARK.FLAGS |= PART_SHOWN;
      MENU->MARK.STATE = PART_COMES;
      MENU->MARK.BRIGHTNESS = 0x80;
    }
    SaveGetPlayTime(SAVE, &FILE->HOURS, &FILE->MINUTES, &FILE->SECONDS);
    if (FILE->HOURS >= 99) {
      FILE->HOURS = 99;
      FILE->MINUTES = 59;
      FILE->SECONDS = 59;
    }
    switch (SAVE->DIFFICULTY) {
    case DIFFICULTY_NORMAL:
      FILE->PICTURE = PICTURE_FILE_GREEN;
      break;
    case DIFFICULTY_HARD:
      FILE->PICTURE = PICTURE_FILE_BLUE;
      break;
    case DIFFICULTY_MANIAC:
    case DIFFICULTY_EASY:
      FILE->PICTURE = PICTURE_FILE_RED;
      break;
    }
    switch (SAVE->KIND) {
    case SAVE_IN_BASES:
      strcpy(FILE->NAME, MessageGet("FM_BASES"));
      break;
    case SAVE_AT_DEPLOYMENT:
      strcpy(FILE->NAME, MessageGet("FM_SALLY"));
      break;
    case SAVE_PART_2:
      strcpy(FILE->NAME, MessageGet("FM_PART2"));
      break;
    case SAVE_PART_3:
      strcpy(FILE->NAME, MessageGet("FM_PART3"));
      break;
    case SAVE_PART_4:
      strcpy(FILE->NAME, MessageGet("FM_PART4"));
      break;
    case SAVE_CHAPTER_CLEARED:
      strcpy(FILE->NAME, MessageGet("FM_CLEAR"));
      break;
    default:
      FILE->NAME[0] = 0;
      break;
    }
  } else {
    FILE->PICTURE = PICTURE_FILE_GREEN;
  }
}

// lets a file come in
void FileInit(FileMenuSlot *FILE, s32 FILE_ID) {
  memset(FILE, 0, sizeof(*FILE));
  FILE->STATE = 0;
  FILE->FLAGS = 0;
  FILE->FILE_ID = FILE_ID;
  FILE->STATE = PART_COMES;
}

typedef struct FileMenuKeys {
  char *KEYS[12];
} FileMenuKeys;

// "#F03" is the font of the name
static inline void begin_entry(FileMenuItem *ENTRY, s16 ROW, s16 TYPE) {
#ifdef __MWERKS__
  FileMenuKeys NAMES = *(FileMenuKeys *)FILE_MENU_KEYS;
#endif

  memset(ENTRY, 0, sizeof(*ENTRY));
  ENTRY->STATE = 0;
  ENTRY->FLAGS = 0;
  ENTRY->ROW = ROW;
  ENTRY->TYPE = TYPE;
  ENTRY->STATE = PART_COMES;
  strcpy(ENTRY->NAME, "#F03");
#ifdef __MWERKS__
  strcat(ENTRY->NAME, MessageGet(NAMES.KEYS[ENTRY->TYPE]));
#else
  strcat(ENTRY->NAME, PORT_FILE_MENU_NAME(ENTRY->TYPE));
#endif
}

// lets an entry come in
void FileMenuEntryInit(FileMenuItem *ENTRY, s16 ROW, s16 TYPE) {
  begin_entry(ENTRY, ROW, TYPE);
}

void FileClear(FileMenuSlot *FILE) {
  FILE->STATE = 0;
  FILE->FLAGS = 0;
}

void FileMenuEntryClear(FileMenuItem *ENTRY) {
  ENTRY->STATE = 0;
  ENTRY->FLAGS = 0;
}

// moves a cursor from where it is, in four ticks
void FileMenuCursorMove(FileMenuCursor *CURSOR, s16 X, s16 Y, u8 IS_DRAGON, u8 IS_HAND) {
  s16 FROM_Y = CURSOR->Y;
  s16 FROM_X = CURSOR->X;

  CURSOR->FLAGS |= PART_SHOWN;
  if (IS_DRAGON) {
    CURSOR->FLAGS |= CURSOR_IS_DRAGON;
  } else {
    CURSOR->FLAGS &= ~CURSOR_IS_DRAGON;
  }
  if (IS_HAND) {
    CURSOR->FLAGS |= CURSOR_IS_HAND;
  } else {
    CURSOR->FLAGS &= ~CURSOR_IS_HAND;
  }
  CURSOR->STATE = CURSOR_MOVES;
  CURSOR->X = CURSOR->FROM_X = FROM_X;
  CURSOR->Y = CURSOR->FROM_Y = FROM_Y;
  CURSOR->TO_X = X;
  CURSOR->TO_Y = Y;
  CURSOR->TIMER = 0;
  CURSOR->DURATION = 4;
}

void FileMenuCursorHide(FileMenuCursor *CURSOR) {
  CURSOR->FLAGS &= ~PART_SHOWN;
}

// shows a cursor at a place at once
void FileMenuCursorShow(FileMenuCursor *CURSOR, s16 X, s16 Y, u8 IS_DRAGON, u8 IS_HAND) {
  CURSOR->FLAGS |= PART_SHOWN;
  if (IS_DRAGON) {
    CURSOR->FLAGS |= CURSOR_IS_DRAGON;
  } else {
    CURSOR->FLAGS &= ~CURSOR_IS_DRAGON;
  }
  if (IS_HAND) {
    CURSOR->FLAGS |= CURSOR_IS_HAND;
  } else {
    CURSOR->FLAGS &= ~CURSOR_IS_HAND;
  }
  CURSOR->STATE = CURSOR_STANDS;
  CURSOR->X = X;
  CURSOR->Y = Y;
}

// the middle of the picture, where the layer begins again for each part
static inline void reset_layer(void) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 120.0f, 1.0f);
  Gfx2DStateEnd();
}

// what comes next is as bright as VALUE, 0x80 is normal
static inline void set_brightness(u8 VALUE) {
  Gfx2DStateBegin();
  Gfx2DStateBrightness(VALUE);
  Gfx2DStateEnd();
}

#define SET_ALPHA(ALPHA) \
  Gfx2DStateBegin(); \
  Gfx2DStateAlpha(ALPHA); \
  Gfx2DStateEnd();

// draws a picture of the menu in its own size. TINT is a TextColor
static inline void draw_tinted_picture(f32 X, f32 Y, u16 PICTURE, u8 TINT, u8 ALPHA) {
  ResFixA *HEADER;
  f32 HEIGHT;
  f32 WIDTH;
  u16 U;
  u16 V;
  GXColor COLOR;

  HEADER = PICTURE_HEADER(FILE_MENU_PICTURES, PICTURE);
  HEIGHT = HEADER->height;
  WIDTH = HEADER->width;
  COLOR = *TextColorGet(TINT);
  HEADER = PICTURE_HEADER(FILE_MENU_PICTURES, PICTURE);
  U = HEADER->width;
  V = HEADER->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(FILE_MENU_PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U, V);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

static inline void draw_menu_picture(f32 X, f32 Y, u16 PICTURE) {
  draw_tinted_picture(X, Y, PICTURE, TEXT_WHITE, 0xFF);
}

// the row's distance from the top
static inline s32 entry_y(s32 COUNT, s32 ROW) {
  s32 Y = (6 - COUNT) * 30 + ROW * 60;

  return Y + 45;
}

// a card that is taken out or put in lets the menu begin again
static inline void watch_card(FileMenuState *MENU) {
  s32 RESULT;

  if (!(lbl_803753B0 & EVENT_SUSPENDED)) {
    RESULT = CARDProbeEx(0, NULL, NULL);
    if (RESULT == CARD_STATUS_FATAL) {
      MENU->STATE = STEP_FATAL;
    }
    if (RESULT != CARD_STATUS_BUSY) {
      if (MENU->CARD_RESULT != 0xFFFF) {
        if (MENU->CARD_RESULT == CARD_STATUS_NO_CARD && (RESULT == CARD_STATUS_WRONG_DEVICE || RESULT == CARD_STATUS_OK)) {
          MENU->STATE = STEP_OPEN_CARD;
          ProcEndScript(FILE_MENU_MESSAGE_SCRIPT);
        }
        if ((MENU->CARD_RESULT == CARD_STATUS_WRONG_DEVICE || MENU->CARD_RESULT == CARD_STATUS_OK) &&
            RESULT == CARD_STATUS_NO_CARD) {
          MENU->STATE = STEP_OPEN_CARD;
          ProcEndScript(FILE_MENU_MESSAGE_SCRIPT);
        }
      }
      MENU->CARD_RESULT = RESULT;
    }
  }
}

static inline void tick_mark(FileMenuMark *MARK) {
  switch (MARK->STATE) {
  case 0:
    MARK->FLAGS = 0;
    break;
  case PART_COMES:
    MARK->FRAME += 0.35f;
    if (MARK->FRAME >= 30.0f) {
      MARK->FRAME -= 30.0f;
    }
    MARK->ANGLE = 0;
    MARK->SCALE = 1.0f;
    break;
  case PART_FLASHES:
    MARK->TIMER++;
    MARK->ANGLE = Ease(EASE_LINEAR, 0.0f, 360.0f, MARK->TIMER, MARK->DURATION);
    MARK->SCALE = Ease(EASE_LINEAR, 1.0f, 0.0f, MARK->TIMER, MARK->DURATION);
    if (MARK->TIMER >= MARK->DURATION) {
      MARK->STATE = 0;
    }
    break;
  }
}

static inline void tick_entry(FileMenuItem *ENTRY, s32 COUNT) {
  switch (ENTRY->STATE) {
  case 0:
    ENTRY->FLAGS = 0;
    break;
  case PART_COMES:
    ENTRY->FLAGS |= PART_SHOWN;
    ENTRY->STATE = PART_COMING;
    ENTRY->Y = PORT_FILE_MENU_Y(COUNT, ENTRY->ROW);
    if (ENTRY->ROW % 2 == 0) {
      ENTRY->X = ENTRY->FROM_X = ENTRY_LEFT_OUT;
      ENTRY->TO_X = ENTRY_X;
    } else {
      ENTRY->X = ENTRY->FROM_X = ENTRY_RIGHT_OUT;
      ENTRY->TO_X = ENTRY_X;
    }
    ENTRY->TIMER = 0;
    ENTRY->DURATION = 15;
    // fall through
  case PART_COMING:
    ENTRY->TIMER++;
    ENTRY->X = Ease(EASE_OUT_2, ENTRY->FROM_X, ENTRY->TO_X, ENTRY->TIMER, ENTRY->DURATION);
    if (ENTRY->TIMER >= ENTRY->DURATION) {
      ENTRY->STATE = PART_THERE;
    }
    break;
  case PART_THERE:
    break;
  case PART_LEAVES:
    ENTRY->FLAGS |= PART_SHOWN;
    ENTRY->STATE = PART_LEAVING;
    ENTRY->Y = PORT_FILE_MENU_Y(COUNT, ENTRY->ROW);
    if (ENTRY->ROW % 2 == 0) {
      ENTRY->X = ENTRY->FROM_X = ENTRY_X;
      ENTRY->TO_X = ENTRY_RIGHT_OUT;
    } else {
      ENTRY->X = ENTRY->FROM_X = ENTRY_X;
      ENTRY->TO_X = ENTRY_LEFT_OUT;
    }
    ENTRY->TIMER = 0;
    ENTRY->DURATION = 15;
    // fall through
  case PART_LEAVING:
    ENTRY->TIMER++;
    ENTRY->X = Ease(EASE_OUT_2, ENTRY->FROM_X, ENTRY->TO_X, ENTRY->TIMER, ENTRY->DURATION);
    if (ENTRY->TIMER >= ENTRY->DURATION) {
      ENTRY->STATE = PART_GONE;
    }
    break;
  case PART_GONE:
    break;
  case PART_IS_TITLE:
    ENTRY->FLAGS |= PART_SHOWN;
    ENTRY->STATE = PART_COMING;
    ENTRY->Y = 40;
    ENTRY->X = ENTRY->FROM_X = ENTRY_RIGHT_OUT;
    ENTRY->TO_X = ENTRY_X;
    ENTRY->TIMER = 0;
    ENTRY->DURATION = 15;
    break;
  case PART_TITLE_LEAVES:
    ENTRY->FLAGS |= PART_SHOWN;
    ENTRY->STATE = PART_LEAVING;
    ENTRY->Y = 40;
    ENTRY->X = ENTRY->FROM_X = ENTRY_X;
    ENTRY->TO_X = ENTRY_LEFT_OUT;
    ENTRY->TIMER = 0;
    ENTRY->DURATION = 15;
    break;
  }
}

static inline void tick_box(MessageBox *BOX) {
  switch (BOX->STATE) {
  case 0:
    BOX->FLAGS = 0;
    break;
  case MESSAGE_BOX_OPEN:
    BOX->FLAGS |= MESSAGE_BOX_SHOWN;
    BOX->STATE = MESSAGE_BOX_OPEN + 10;
    // fall through
  case MESSAGE_BOX_OPEN + 10:
    BOX->TIMER++;
    if (BOX->TIMER >= 5) {
      BOX->TIMER = 5;
    }
    break;
  case MESSAGE_BOX_CLOSE:
    BOX->FLAGS |= MESSAGE_BOX_SHOWN;
    BOX->STATE = MESSAGE_BOX_CLOSE + 10;
    // fall through
  case MESSAGE_BOX_CLOSE + 10:
    BOX->TIMER--;
    if (BOX->TIMER < 1) {
      BOX->TIMER = 0;
      BOX->STATE = 0;
      BOX->FLAGS = 0;
    }
    break;
  }
  MessageBoxPlaceAnswers(BOX);
}

static inline void tick_cursor(FileMenuCursor *CURSOR) {
  switch (CURSOR->STATE) {
  case CURSOR_STANDS:
    break;
  case 0:
    CURSOR->FLAGS = 0;
    break;
  case CURSOR_MOVES:
    CURSOR->TIMER++;
    CURSOR->X = Ease(EASE_OUT_2, CURSOR->FROM_X, CURSOR->TO_X, CURSOR->TIMER, CURSOR->DURATION);
    CURSOR->Y = Ease(EASE_OUT_2, CURSOR->FROM_Y, CURSOR->TO_Y, CURSOR->TIMER, CURSOR->DURATION);
    if (CURSOR->TIMER >= CURSOR->DURATION) {
      CURSOR->STATE = CURSOR_STANDS;
    }
    break;
  }
}

static inline void draw_shade(FileMenuShade *SHADE) {
  if (SHADE->ALPHA != 0) {
    move_depth(SHADE->DEPTH);
    use_plain();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(0.0f, 0.0f, 608.0f, 480.0f);
    Gfx2DSetColor(0, 0, 0, SHADE->ALPHA);
    Gfx2DEndDraw();
  }
}

// how far the corners come in while the mark shrinks
static inline f32 mark_inset(FileMenuMark *MARK) {
  return 20.0f * (1.0f - MARK->SCALE);
}

// 40 by 40 out of two rows of 15 pictures
static inline void draw_mark(FileMenuMark *MARK) {
  u8 FRAME;
  s16 U;
  s16 V;
  f32 INSET;

  if (MARK->FLAGS & PART_SHOWN) {
    move_depth(-5.0f);
    Gfx2DStateBegin();
    Gfx2DStatePicture(FILE_MENU_PICTURES, PICTURE_SUSPEND_MARK, 0x11);
    Gfx2DStateBrightness(MARK->BRIGHTNESS);
    Gfx2DStateEnd();
    FRAME = (s32)MARK->FRAME;
    U = FRAME % 15 * 40;
    V = FRAME / 15 * 40;
    INSET = mark_inset(MARK);
    Gfx2DBeginDraw(2);
    Gfx2DSetCorner1(MARK->X + INSET, MARK->Y + INSET, U, V);
    Gfx2DSetCorner2(MARK->X + 40 - INSET, MARK->Y + 40 - INSET, U + 40, V + 40);
    Gfx2DSetOtherCorners();
    Gfx2DRotate(MARK->X + 20, MARK->Y + 24, MARK->ANGLE);
    Gfx2DEndDraw();
    move_depth(5.0f);
    set_brightness(0x80);
  }
}

static inline void draw_entry(FileMenuItem *ENTRY) {
  f32 WIDTH;

  reset_layer();
  if (ENTRY->FLAGS & PART_SHOWN) {
    if (ENTRY->FLAGS & PART_CHOSEN) {
      set_brightness(0x80);
    } else {
      set_brightness(0x40);
    }
    draw_menu_picture(ENTRY->X, ENTRY->Y, PICTURE_ENTRY);
    move_depth(-1.0f);
    draw_menu_picture(ENTRY->X, ENTRY->Y, PICTURE_ENTRY_FRAME);
    use_text();
    WIDTH = TextWidth(ENTRY->NAME, -1, 1.0f);
    TextQueueStyled((ENTRY->X + 144) - 0.5f * WIDTH, ENTRY->Y + 4, TEXT_WHITE, 1, 0, ENTRY->NAME, 1.0f, 0.0f);
    move_depth(1.0f);
    set_brightness(0x80);
  }
}

// the head of the dragon nods up and down, once in two seconds
static inline void draw_dragon(FileMenuCursor *CURSOR) {
  f32 TIME = (f32)((OSGetTime() / ((GAME_OS_BUS_CLOCK / 4) / 1000)) % 2000) / 2000.0f;
  f32 ANGLE = 3.141592f * (2.0f * TIME);
  f32 SINE = (f32)sin(ANGLE);

  draw_tinted_picture(CURSOR->X - 24, (f32)(CURSOR->Y + 4) + (f32)(4.0f * SINE), PICTURE_DRAGON, TEXT_WHITE, 0xFF);
}

static inline void draw_cursor(FileMenuCursor *CURSOR) {
  reset_layer();
  if (CURSOR->FLAGS & PART_SHOWN) {
    if (CURSOR->FLAGS & CURSOR_IS_DRAGON) {
      move_depth(-5.0f);
      draw_dragon(CURSOR);
      move_depth(5.0f);
    } else {
      move_depth(-20.0f);
      DrawMovingHand(CURSOR->X, CURSOR->Y, 1);
      DrawMenuGlow(CURSOR->X + 30, CURSOR->Y + 18, 108, 24, 25, 75, 1);
      move_depth(20.0f);
    }
  }
}

// moves and draws all parts of the menu, every tick
void FileMenuDraw(Proc802B0BB8 *PROC) {
  FileMenuState *MENU = PROC_VIEW_OF(FileMenuProc, PROC)->W.MENU;
  s32 i;

  watch_card(MENU);
  tick_mark(&MENU->MARK);
  for (i = 0; i < FILE_MENU_ITEMS; i++) {
    tick_entry(&MENU->ITEMS[i], MENU->LIST_COUNT);
  }
  for (i = 0; i < SAVE_FILES; i++) {
    FileUpdate(&MENU->SLOTS[i], MENU);
  }
  tick_box(&MENU->BOX);
  for (i = 0; i < 2; i++) {
    tick_cursor(&MENU->CURSORS[i]);
  }
  reset_layer();
  draw_shade(&MENU->SHADE);
  reset_layer();
  draw_mark(&MENU->MARK);
  for (i = 0; i < FILE_MENU_ITEMS; i++) {
    draw_entry(&MENU->ITEMS[i]);
  }
  for (i = 0; i < SAVE_FILES; i++) {
    FileDraw(&MENU->SLOTS[i]);
  }
  MessageBoxDraw(&MENU->BOX);
  for (i = 0; i < 2; i++) {
    draw_cursor(&MENU->CURSORS[i]);
  }
  if (MENU->HINT[0] != 0) {
    DrawHintLine(MENU->HINT, 0);
  }
}

static inline Chap802A3CF0 *find_in(Chap802A3CF0 *TITLE, s32 CHAPTER) {
  s32 i;

  for (i = 0; i < CHAPTER_TITLES; TITLE++, i++) {
    if (CHAPTER == TITLE->CHAPTER) {
      return TITLE;
    }
  }
  return NULL;
}

static inline Chap802A3CF0 *find_title(s32 CHAPTER) {
  return find_in(CHAPTER_TITLES_TABLE, CHAPTER);
}

static inline ResFixHdr *title_picture(s32 CHAPTER) {
  Chap802A3CF0 *TITLE = find_title(CHAPTER);

  if (TITLE != NULL) {
    return TITLE->TEXTURES;
  }
  return NULL;
}

static inline void set_corners(s32 X, s32 Y, u16 WIDTH, u16 HEIGHT) {
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, WIDTH, HEIGHT);
}

// draws the name of a chapter, which is a picture of its own
static inline void draw_title_picture(s16 X, s16 Y, s32 CHAPTER) {
  ResFixHdr *TEXTURES = title_picture(CHAPTER);
  u16 WIDTH;
  u16 HEIGHT;
  ResFixA *HEADER;

  if (TEXTURES != NULL) {
    HEADER = PICTURE_HEADER(TEXTURES, 0);
    WIDTH = HEADER->width;
    HEIGHT = HEADER->height;
    use_picture(TEXTURES, 0);
    Gfx2DBeginDraw(1);
    set_corners(X, Y, WIDTH, HEIGHT);
    Gfx2DEndDraw();
  }
}

// draws the chapter and what comes next in it, or that the file is empty. OLD_ goes in front of the members for what it held
// before
#define DRAW_FILE_TEXT(LEFT, TOP, WIDTH, SAVE_FLAG, CHAPTER, NAME) \
  LEFT = FILE->X + 97; \
  if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) { \
    TOP = FILE->Y + 10; \
  } else { \
    TOP = FILE->Y + 13; \
  } \
  if (FILE->FLAGS & SAVE_FLAG) { \
    draw_title_picture(LEFT, TOP, FILE->CHAPTER); \
    if (FILE->NAME[0] != 0) { \
      use_text(); \
      WIDTH = TextWidth(FILE->NAME, -1, 1.2f); \
      TextQueueStyled((FILE->X + 446) - 0.5f * WIDTH, FILE->Y + 12, TEXT_YELLOW, 1, 0, FILE->NAME, 1.2f, 0.0f); \
    } \
  } else { \
    draw_title_picture(LEFT, TOP, CHAPTER_TITLE_NO_DATA); \
  }

// adds a picture to what is there
static inline void add_picture(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT, u8 ALPHA, s32 PICTURE) {
  ResFixA *HEADER;
  u16 U;
  u16 V;
  GXColor COLOR;

  COLOR = *TextColorGet(TEXT_WHITE);
  HEADER = PICTURE_HEADER(FILE_MENU_PICTURES, PICTURE);
  U = HEADER->width;
  V = HEADER->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(FILE_MENU_PICTURES, PICTURE, 0x21);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U, V);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// makes a file brighter than it is
#define DRAW_FLASHES(i, PICTURE) \
  for (i = 0; i < 3; i++) { \
    add_picture(FILE->X, FILE->Y, 520.0f, 56.0f, FILE->FLASH_ALPHA, FILE->PICTURE); \
    add_picture(FILE->X, FILE->Y, 520.0f, 56.0f, FILE->FLASH_ALPHA, PICTURE_FILE_FRAME); \
  }

// draws a file. where the old content still fades out it is drawn over the new one
void FileDraw(FileMenuSlot *FILE) {
  s16 OLD_X;
  s16 X;
  s32 i;
  s32 j;
  s16 OLD_Y;
  s32 PAPER_Y;
  s16 Y;
  s32 PAPER_X;
  f32 WIDTH;

  reset_layer();
  if (FILE->FLAGS & PART_SHOWN) {
    if (FILE->FLAGS & PART_CHOSEN) {
      set_brightness(0x80);
    } else {
      set_brightness(0x40);
    }
    SET_ALPHA(FILE->ALPHA)
    draw_menu_picture(FILE->X, FILE->Y, FILE->PICTURE);
    move_depth(-2.0f);
    draw_menu_picture(FILE->X, FILE->Y, PICTURE_FILE_FRAME);
    DRAW_FILE_TEXT(X, Y, WIDTH, FILE_HAS_SAVE, CHAPTER, NAME)
    move_depth(2.0f);
    if (0xFF - FILE->ALPHA != 0) {
      SET_ALPHA(0xFF)
      draw_menu_picture(FILE->X, FILE->Y, FILE->OLD_PICTURE);
      move_depth(-1.0f);
      draw_menu_picture(FILE->X, FILE->Y, PICTURE_FILE_FRAME);
      SET_ALPHA(0xFF - FILE->ALPHA)
      DRAW_FILE_TEXT(OLD_X, OLD_Y, WIDTH, FILE_HAD_SAVE, OLD_CHAPTER, OLD_NAME)
      move_depth(1.0f);
    }
    if (FILE->FLAGS & FILE_FLASHES) {
      SET_ALPHA(FILE->ALPHA)
      move_depth(-2.0f);
      DRAW_FLASHES(i, PICTURE)
      move_depth(2.0f);
    }
    if (0xFF - FILE->ALPHA != 0) {
      SET_ALPHA(0xFF - FILE->ALPHA)
      move_depth(-2.0f);
      if (FILE->FLAGS & FILE_FLASHES) {
        DRAW_FLASHES(j, OLD_PICTURE)
      }
      move_depth(2.0f);
    }
    set_brightness(0x80);
    SET_ALPHA(0xFF)
    // the time played, on a piece of paper
    if ((FILE->FLAGS & FILE_HAS_SAVE) && (FILE->FLAGS & PART_CHOSEN)) {
      PAPER_X = FILE->X + 428;
      PAPER_Y = FILE->Y + 40;
      move_depth(-5.0f);
      draw_menu_picture(PAPER_X, PAPER_Y, PICTURE_PLAY_TIME);
      move_depth(-1.0f);
      use_text();
      TextQueueStyled(PAPER_X + 10, PAPER_Y + 26, TEXT_BLACK, 0, 0, "%02d", 1.0f, 0.0f, FILE->HOURS);
      TextQueueStyled(PAPER_X + 34, PAPER_Y + 24, TEXT_BLACK, 0, 0, ":", 1.0f, 0.0f);
      TextQueueStyled(PAPER_X + 42, PAPER_Y + 26, TEXT_BLACK, 0, 0, "%02d", 1.0f, 0.0f, FILE->MINUTES);
      TextQueueStyled(PAPER_X + 66, PAPER_Y + 24, TEXT_BLACK, 0, 0, ":", 1.0f, 0.0f);
      TextQueueStyled(PAPER_X + 74, PAPER_Y + 26, TEXT_BLACK, 0, 0, "%02d", 1.0f, 0.0f, FILE->SECONDS);
      move_depth(6.0f);
    }
  }
}

// up to white and back
static inline void set_flash(FileMenuSlot *FILE) {
  s32 TIME = FILE->TIMER;
  s32 HALF = FILE->DURATION / 2;

  if (TIME < HALF) {
    FILE->FLASH_ALPHA = (u8)(s32)Ease(EASE_LINEAR, 0.0f, 255.0f, TIME, HALF);
  } else {
    FILE->FLASH_ALPHA = (u8)(s32)Ease(EASE_LINEAR, 255.0f, 0.0f, TIME - HALF, HALF);
  }
}

// moves a file, and lets it flash when it was written: the new content is taken over halfway
void FileUpdate(FileMenuSlot *FILE, FileMenuState *MENU) {
  s16 X;
  s16 Y;

  switch (FILE->STATE) {
  case 0:
    FILE->FLAGS = 0;
    break;
  case PART_COMES:
    FILE->FLAGS |= PART_SHOWN;
    FILE->STATE = PART_COMING;
    FILE->ALPHA = 0xFF;
    FILE->Y = FILE->FILE_ID * 64 + 94;
    if (FILE->FILE_ID % 2 == 0) {
      FILE->X = FILE->FROM_X = FILE_LEFT_OUT;
      FILE->TO_X = FILE_X;
    } else {
      FILE->X = FILE->FROM_X = FILE_RIGHT_OUT;
      FILE->TO_X = FILE_X;
    }
    FILE->TIMER = 0;
    FILE->DURATION = 20;
    // fall through
  case PART_COMING:
    FILE->TIMER++;
    FILE->X = Ease(EASE_OUT_2, FILE->FROM_X, FILE->TO_X, FILE->TIMER, FILE->DURATION);
    if (FILE->TIMER >= FILE->DURATION) {
      FILE->STATE = PART_THERE;
    }
    break;
  case PART_THERE:
    break;
  case PART_LEAVES:
    FILE->FLAGS |= PART_SHOWN;
    FILE->STATE = PART_LEAVING;
    FILE->ALPHA = 0xFF;
    FILE->Y = FILE->FILE_ID * 64 + 94;
    if (FILE->FILE_ID % 2 == 0) {
      FILE->X = FILE->FROM_X = FILE_X;
      FILE->TO_X = FILE_RIGHT_OUT;
    } else {
      FILE->X = FILE->FROM_X = FILE_X;
      FILE->TO_X = FILE_LEFT_OUT;
    }
    FILE->TIMER = 0;
    FILE->DURATION = 20;
    // fall through
  case PART_LEAVING:
    FILE->TIMER++;
    FILE->X = Ease(EASE_OUT_2, FILE->FROM_X, FILE->TO_X, FILE->TIMER, FILE->DURATION);
    if (FILE->TIMER >= FILE->DURATION) {
      FILE->STATE = PART_GONE;
    }
    break;
  case PART_GONE:
    break;
  case PART_FLASHES:
    FILE->FLAGS |= FILE_FLASHES;
    FILE->STATE = PART_FLASHING;
    FILE->ALPHA = 0xFF;
    FILE->TIMER = 0;
    FILE->DURATION = 70;
    // fall through
  case PART_FLASHING:
    FILE->TIMER++;
    set_flash(FILE);
    if (FILE->TIMER == FILE->DURATION / 2) {
      FileRefresh(FILE, MENU, 1);
    }
    if (FILE->TIMER >= FILE->DURATION) {
      FILE->FLAGS &= ~FILE_FLASHES;
      FILE->STATE = PART_THERE;
    }
    FILE->FLAGS |= PART_CHOSEN;
    break;
  }
  FILE->ALPHA += 10;
  if (FILE->ALPHA > 0xFF) {
    FILE->ALPHA = 0xFF;
  }
  // the mark of the suspend goes with its file
  if ((FILE->FLAGS & FILE_HAS_SUSPEND) && (FILE->FLAGS & PART_SHOWN)) {
    X = FILE->X;
    Y = FILE->Y;
    MENU->MARK.X = X + 22;
    MENU->MARK.Y = Y + 2;
    if (FILE->FLAGS & PART_CHOSEN) {
      MENU->MARK.BRIGHTNESS = 0x80;
    } else {
      MENU->MARK.BRIGHTNESS = 0x40;
    }
  }
}

// clears the menu
void FileMenuReset(FileMenuProc *PROC) {
  FileMenuState *MENU;
  s32 i;

  MENU = PROC->W.MENU;
  MENU->STATE = STEP_OPEN_CARD;
  MENU->UNUSED = 0;
  MENU->LIST_CURSOR = 0;
  MENU->LIST_COUNT = 0;
  MENU->CARD_RESULT = -1;
  MENU->HINT[0] = 0;
  MENU->SHADE.ALPHA = 0;
  MENU->SHADE.DEPTH = 0;
  memset(&MENU->MARK, 0, sizeof(MENU->MARK));
  MENU->MARK.STATE = 0;
  MENU->MARK.FLAGS = 0;
  for (i = 0; i < FILE_MENU_ITEMS; i++) {
    memset(&MENU->ITEMS[i], 0, sizeof(MENU->ITEMS[i]));
    MENU->ITEMS[i].STATE = 0;
    MENU->ITEMS[i].FLAGS = 0;
  }
  for (i = 0; i < SAVE_FILES; i++) {
    memset(&MENU->SLOTS[i], 0, sizeof(MENU->SLOTS[i]));
    MENU->SLOTS[i].STATE = 0;
    MENU->SLOTS[i].FLAGS = 0;
  }
  memset(&MENU->BOX, 0, sizeof(MENU->BOX));
  MENU->BOX.STATE = 0;
  MENU->BOX.FLAGS = 0;
  MENU->BOX.TIMER = 0;
  for (i = 0; i < 2; i++) {
    memset(&MENU->CURSORS[i], 0, sizeof(MENU->CURSORS[i]));
    MENU->CURSORS[i].STATE = 0;
    MENU->CURSORS[i].FLAGS = 0;
  }
}

// puts the name of the chosen entry at the top, as the title of the files
void FileMenuSetTitle(FileMenuState *MENU, s32 TYPE) {
  s32 i;

  for (i = 0; i < FILE_MENU_ITEMS; i++) {
    MENU->ITEMS[i].STATE = 0;
    MENU->ITEMS[i].FLAGS = 0;
  }
  begin_entry(&MENU->ITEMS[0], MENU->LIST_COUNT, TYPE);
  MENU->ITEMS[0].STATE = PART_IS_TITLE;
  MENU->ITEMS[0].FLAGS |= PART_CHOSEN;
  MENU->LIST_COUNT = 1;
}

// how many files have a save
s32 FileMenuCountSaves(void) {
  s32 i;
  s32 COUNT = 0;

  for (i = 0; i < SAVE_FILES; i++) {
    if (find_save(i) != NULL) {
      COUNT++;
    }
  }
  return COUNT;
}

// the save in a file if it is a finished game
SaveSlot801E4640 *CardFindFinishedGame(s32 FILE_ID) {
  SaveSlot801E4640 *SAVE = find_save(FILE_ID);

  if (SAVE != NULL && SAVE->CHAPTER != CHAPTER_EPILOGUE) {
    SAVE = NULL;
  }
  return SAVE;
}

SaveSlot801E4640 *CardGetSuspend(void) {
  return find_suspend();
}

SaveSlot801E4640 *CardGetFile(s32 FILE_ID) {
  return find_save(FILE_ID);
}

// shows a message over the menu that waits for a button. with ASKS it has yes and no, and ANSWER is where the hand begins
void FileMenuAsk(char *KEY, u8 ASKS, u8 ANSWER, s32 CURSOR, char *SOUND, u8 WARNS, FileMenuProc *PARENT) {
  FileMenuMessageProc *PROC = PROC_VIEW_OF(FileMenuMessageProc, ProcStartBlocking(FILE_MENU_MESSAGE_SCRIPT, PROC_OF(PARENT)));

  PROC->W.MENU = PARENT->W.MENU;
  PROC->W.MESSAGE_KEY = KEY;
  PROC->W.ASKS = ASKS;
  PROC->W.CURSOR = CURSOR;
  PROC->W.SOUND_KEY = SOUND;
  PROC->W.MENU->ANSWER = ANSWER;
  PROC->W.WARNS = WARNS;
}

static inline void hide_cursor(FileMenuCursor *CURSOR) {
  CURSOR->FLAGS &= ~PART_SHOWN;
}

// closes the message
void FileMenuAskEnd(FileMenuMessageProc *PROC) {
  FileMenuState *MENU = PROC->W.MENU;

  MENU->BOX.STATE = MESSAGE_BOX_CLOSE;
  hide_cursor(&MENU->CURSORS[PROC->W.CURSOR]);
}

static inline s32 box_warns(MessageBox *BOX) {
  return (BOX->FLAGS & MESSAGE_BOX_WARNS) >> 2;
}

static inline void slide_hand(FileMenuCursor *CURSOR, s16 FROM_X, s16 FROM_Y, s16 X, s16 Y) {
  CURSOR->FLAGS |= PART_SHOWN;
  CURSOR->FLAGS &= ~CURSOR_IS_DRAGON;
  CURSOR->FLAGS &= ~CURSOR_IS_HAND;
  CURSOR->STATE = CURSOR_MOVES;
  CURSOR->X = CURSOR->FROM_X = FROM_X;
  CURSOR->Y = CURSOR->FROM_Y = FROM_Y;
  CURSOR->TO_X = X;
  CURSOR->TO_Y = Y;
  CURSOR->TIMER = 0;
  CURSOR->DURATION = 4;
}

// the hand goes to an answer
static inline void move_hand(FileMenuCursor *CURSOR, s16 X, s16 Y) {
  slide_hand(CURSOR, CURSOR->X, CURSOR->Y, X, Y);
}

// the pad while the message is open. b is the same as no
void FileMenuAskUpdate(FileMenuMessageProc *PROC) {
  u32 PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  FileMenuState *MENU = PROC->W.MENU;
  s32 DOWN;

  if (PROC->W.ASKS == 1) {
    DOWN = box_warns(&MENU->BOX) == 1 ? WARNING_HEIGHT : 0;
    if (PRESSED & PAD_KEY_A) {
      if (MENU->ANSWER == 0) {
        PLAY(PROC->W.SOUND_KEY);
      } else {
        PLAY("SFX_SYS_CANCEL1");
      }
      ProcWake(PROC_OF(PROC));
    }
    if (PRESSED & PAD_KEY_B) {
      PLAY("SFX_SYS_CANCEL1");
      MENU->ANSWER = 1;
      ProcWake(PROC_OF(PROC));
    }
    if (PRESSED & PAD_ANY_LEFT) {
      if (MENU->ANSWER == 1) {
        PLAY("SFX_SYS_CURSOR_WINDOW_MOVE2");
      }
      MENU->ANSWER = 0;
      move_hand(&MENU->CURSORS[PROC->W.CURSOR], MENU->BOX.ANSWERS[0].X, MENU->BOX.ANSWERS[0].Y + DOWN);
    }
    if (PRESSED & PAD_ANY_RIGHT) {
      if (MENU->ANSWER == 0) {
        PLAY("SFX_SYS_CURSOR_WINDOW_MOVE2");
      }
      MENU->ANSWER = 1;
      move_hand(&MENU->CURSORS[PROC->W.CURSOR], MENU->BOX.ANSWERS[1].X, MENU->BOX.ANSWERS[1].Y + DOWN);
    }
  } else if (PRESSED & PAD_KEY_A) {
    PLAY("SFX_SYS_SELECT1");
    ProcWake(PROC_OF(PROC));
  }
}

static inline void place_hand(FileMenuCursor *CURSOR, s16 X, s16 Y) {
  CURSOR->FLAGS |= PART_SHOWN;
  CURSOR->FLAGS &= ~CURSOR_IS_DRAGON;
  CURSOR->FLAGS &= ~CURSOR_IS_HAND;
  CURSOR->STATE = CURSOR_STANDS;
  CURSOR->X = X;
  CURSOR->Y = Y;
}

// opens the message
void FileMenuAskInit(FileMenuMessageProc *PROC) {
  FileMenuState *MENU = PROC->W.MENU;
  MessageBox *BOX = &MENU->BOX;
  s32 DOWN;

  MessageBoxOpen(BOX, PROC->W.MESSAGE_KEY, PROC->W.ASKS, PROC->W.WARNS, ANSWERS_YES_NO);
  if (PROC->W.ASKS == 1) {
    DOWN = box_warns(BOX) == 1 ? WARNING_HEIGHT : 0;
    if (MENU->ANSWER == 0) {
      place_hand(&MENU->CURSORS[PROC->W.CURSOR], BOX->ANSWERS[0].X, BOX->ANSWERS[0].Y + DOWN);
    } else {
      place_hand(&MENU->CURSORS[PROC->W.CURSOR], BOX->ANSWERS[1].X, BOX->ANSWERS[1].Y + DOWN);
    }
  }
}

#define ANSWER_WIDTH(KEY) (f32)TextWidth(MessageGet(KEY), -1, 1.0f)

static inline void center_box(MessageBox *BOX, s32 WIDTH) {
  BOX->LEFT = (608 - WIDTH) / 2;
  BOX->TOP = (480 - BOX->HEIGHT) / 2;
}

// puts an answer at X in the row below the text
#define PLACE_ANSWER(NUMBER, LEFT) \
  BOX->ANSWERS[NUMBER].X = LEFT; \
  TEXT_BOTTOM = BOX->TOP + BOX->LINE_COUNT * LINE_HEIGHT; \
  BOX->ANSWERS[NUMBER].Y = TEXT_BOTTOM + 18;

// puts the box in the middle and the answers in a row below the text, with the same gap between all of them
void MessageBoxPlaceAnswers(MessageBox *BOX) {
  s32 TEXT_BOTTOM;
  s32 WIDTH;
  f32 WIDTHS[4];
  f32 GAP;

  switch (BOX->TYPE) {
  case ANSWERS_YES_NO:
    WIDTHS[0] = ANSWER_WIDTH("FM_YES");
    WIDTHS[1] = ANSWER_WIDTH("FM_NO");
    WIDTH = BOX->WIDTH;
    GAP = (WIDTH - WIDTHS[0] - WIDTHS[1]) / 3.0f;
    center_box(BOX, WIDTH);
    PLACE_ANSWER(0, BOX->LEFT + GAP)
    PLACE_ANSWER(1, 2.0f * GAP + (BOX->LEFT + WIDTHS[0]))
    return;
  case ANSWERS_DIFFICULTY:
    WIDTHS[0] = ANSWER_WIDTH("FM_NORMAL");
    WIDTHS[1] = ANSWER_WIDTH("FM_HARD");
    WIDTHS[2] = ANSWER_WIDTH("FM_MANIAC");
    WIDTH = BOX->WIDTH;
    GAP = (WIDTH - WIDTHS[0] - WIDTHS[1] - WIDTHS[2]) / 4.0f;
    center_box(BOX, WIDTH);
    PLACE_ANSWER(0, BOX->LEFT + GAP)
    PLACE_ANSWER(1, 2.0f * GAP + (BOX->LEFT + WIDTHS[0]))
    PLACE_ANSWER(2, 3.0f * GAP + (WIDTHS[1] + (BOX->LEFT + WIDTHS[0])))
    return;
  case ANSWERS_GROWTH:
    WIDTHS[0] = ANSWER_WIDTH("FM_RND");
    WIDTHS[1] = ANSWER_WIDTH("FM_HASUU");
    WIDTH = BOX->WIDTH;
    GAP = (WIDTH - WIDTHS[0] - WIDTHS[1]) / 3.0f;
    center_box(BOX, WIDTH);
    PLACE_ANSWER(0, BOX->LEFT + GAP)
    PLACE_ANSWER(1, 2.0f * GAP + (BOX->LEFT + WIDTHS[0]))
    return;
  case ANSWERS_TEST_CHAPTER:
    WIDTHS[0] = ANSWER_WIDTH("Prologue");
    WIDTHS[1] = ANSWER_WIDTH("Chapter9");
    WIDTHS[2] = ANSWER_WIDTH("Chapter13");
    WIDTHS[3] = ANSWER_WIDTH("Chapter16");
    WIDTH = BOX->WIDTH;
    GAP = (WIDTH - WIDTHS[0] - WIDTHS[1] - WIDTHS[2] - WIDTHS[3]) / 5.0f;
    center_box(BOX, WIDTH);
    PLACE_ANSWER(0, BOX->LEFT + GAP)
    PLACE_ANSWER(1, 2.0f * GAP + (BOX->LEFT + WIDTHS[0]))
    PLACE_ANSWER(2, 3.0f * GAP + (WIDTHS[1] + (BOX->LEFT + WIDTHS[0])))
    PLACE_ANSWER(3, 4.0f * GAP + (WIDTHS[2] + (WIDTHS[1] + (BOX->LEFT + WIDTHS[0]))))
    return;
  }
}

#define DRAW_LINE(LEFT, TOP, WIDTH, HEIGHT) \
  Gfx2DBeginDraw(4); \
  Gfx2DSetRect(LEFT, TOP, WIDTH, HEIGHT); \
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 77); \
  Gfx2DEndDraw();

// draws an answer. the places of the answers are those on the screen, the box is drawn around its middle
#define DRAW_ANSWER(NUMBER, KEY, COLOR) \
  TextQueueStyled(X + BOX->ANSWERS[NUMBER].X - BOX->LEFT, Y + BOX->ANSWERS[NUMBER].Y + DOWN - BOX->TOP, COLOR, 1, 0, \
    MessageGet(KEY), 1.0f, 0.0f)
static inline u8 answer_color(MessageBox *BOX, s32 NUMBER) {
  u8 COLOR = TEXT_WHITE;

  if (BOX->ANSWER == NUMBER) {
    COLOR = TEXT_CYAN;
  }
  return COLOR;
}

#define DRAW_CHOICE(NUMBER, KEY) DRAW_ANSWER(NUMBER, KEY, answer_color(BOX, NUMBER))

static inline void draw_answers(MessageBox *BOX, s16 X, s16 Y, s16 DOWN) {
  switch (BOX->TYPE) {
  case ANSWERS_YES_NO:
    DRAW_ANSWER(0, "FM_YES", TEXT_WHITE);
    DRAW_ANSWER(1, "FM_NO", TEXT_WHITE);
    break;
  case ANSWERS_DIFFICULTY:
    DRAW_CHOICE(0, "FM_NORMAL");
    DRAW_CHOICE(1, "FM_HARD");
    DRAW_CHOICE(2, "FM_MANIAC");
    break;
  case ANSWERS_GROWTH:
    DRAW_CHOICE(0, "FM_RND");
    DRAW_CHOICE(1, "FM_HASUU");
    break;
  case ANSWERS_TEST_CHAPTER:
    DRAW_CHOICE(0, "Prologue");
    DRAW_CHOICE(1, "Chapter9");
    DRAW_CHOICE(2, "Chapter13");
    DRAW_CHOICE(3, "Chapter16");
    break;
  }
}

static inline u8 has_warning(MessageBox *BOX) {
  return (BOX->FLAGS & MESSAGE_BOX_WARNS) != 0;
}

// draws the box: its frame, the warning sign, the text, the answers, and what the chosen one means. it grows from the middle of
// the screen when it opens
void MessageBoxDraw(MessageBox *BOX) {
  char LINES[MESSAGE_BOX_LINES][MESSAGE_LINE_SIZE];
  s32 TEXT_Y;
  char *KEY = NULL;
  s32 i;
  f32 WIDTH;
  GXColor PANEL_COLOR;
  GXColor BROWN;
  GXColor BLUE;
  GXColor *COLOR;
  ResFixHdr *PICTURES;
  ResFixA *HEADER;
  s32 LENGTH;
  char *TEXT;
  char *START;
  s32 COUNT;
  s16 LEFT;
  s16 TOP;
  s16 FRAME_WIDTH;
  s16 FRAME_HEIGHT;
  s32 DOWN;
  u16 SIGN_WIDTH;
  u16 SIGN_HEIGHT;
  f32 SCALE;
  s16 X;
  s16 Y;

  reset_layer();
  if (BOX->FLAGS & MESSAGE_BOX_SHOWN) {
    SCALE = Ease(EASE_LINEAR, 0.0f, 1.0f, BOX->TIMER, 5.0f);
    Gfx2DStateBegin();
    Gfx2DStateTransform(304.0f, 244.0f, 120.0f, SCALE);
    Gfx2DStateEnd();
    X = 0.5f * -BOX->WIDTH;
    Y = 0.5f * -BOX->HEIGHT;
    move_depth(-10.0f);
    if (BOX->TYPE == ANSWERS_YES_NO) {
      if (BOX->FLAGS & MESSAGE_BOX_WARNS) {
        BROWN = WARNING_COLOR;
        COLOR = &BROWN;
      } else {
        BLUE = MESSAGE_COLOR;
        COLOR = &BLUE;
      }
      PANEL_COLOR = *COLOR;
      WindowDrawGreyPanel(&PANEL_COLOR, X, Y, BOX->WIDTH, BOX->HEIGHT);
    } else {
      TrialFrameDraw(X, Y, BOX->WIDTH, BOX->HEIGHT, 0xFF, 0x10);
      if (BOX->TYPE == ANSWERS_DIFFICULTY || BOX->TYPE == ANSWERS_GROWTH) {
        // the darker part, where the chosen answer is explained
        move_depth(-1.0f);
        FRAME_WIDTH = BOX->WIDTH - 48;
        FRAME_HEIGHT = BOX->HEIGHT - 96;
        LEFT = X + 24;
        TOP = Y + 76;
        use_plain();
        DRAW_LINE(LEFT, TOP, FRAME_WIDTH, 0.0f)
        DRAW_LINE(LEFT, TOP + FRAME_HEIGHT, FRAME_WIDTH, 0.0f)
        DRAW_LINE(LEFT, TOP, 0.0f, FRAME_HEIGHT)
        DRAW_LINE(LEFT + FRAME_WIDTH, TOP, 0.0f, FRAME_HEIGHT)
        move_depth(-1.0f);
        Gfx2DBeginDraw(1);
        Gfx2DSetRect(LEFT + 1, TOP + 1, FRAME_WIDTH - 2, FRAME_HEIGHT - 2);
        Gfx2DSetColor(0, 0, 0, 77);
        Gfx2DEndDraw();
        move_depth(2.0f);
      }
    }
    move_depth(-3.0f);
    DOWN = box_warns(BOX) == 1 ? WARNING_HEIGHT : 0;
    if (has_warning(BOX) == 1) {
      PICTURES = xinfo_pictures();
      HEADER = PICTURE_HEADER(PICTURES, XINFO_WARNING);
      LEFT = X + BOX->WIDTH / 2 + -24;
      TOP = Y + 16;
      SIGN_WIDTH = HEADER->width;
      SIGN_HEIGHT = HEADER->height;
      Gfx2DStateBegin();
      Gfx2DStatePicture(PICTURES, XINFO_WARNING, 0x11);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(1);
      Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
      Gfx2DSetCorner2(LEFT + SIGN_WIDTH, TOP + SIGN_HEIGHT, SIGN_WIDTH, SIGN_HEIGHT);
      Gfx2DEndDraw();
    }
    use_text();
    TEXT_Y = Y;
    for (i = 0; i < BOX->LINE_COUNT; i++) {
      WIDTH = TextWidth(BOX->LINES[i].TEXT, -1, 1.0f);
      TextQueueStyled((X + BOX->WIDTH / 2) - 0.5f * WIDTH, (s16)DOWN + (TEXT_Y + 14 + i * LINE_HEIGHT), TEXT_WHITE, 1,
        0, BOX->LINES[i].TEXT, 1.0f, 0.0f);
    }
    if (BOX->FLAGS & MESSAGE_BOX_ASKS) {
      draw_answers(BOX, X, TEXT_Y, (s16)DOWN);
    }
    switch (BOX->TYPE) {
    case ANSWERS_DIFFICULTY:
      switch (BOX->ANSWER) {
      case 0:
        KEY = "FM_NORMAL_EX";
        break;
      case 1:
        KEY = "FM_HARD_EX";
        break;
      case 2:
        KEY = "FM_MANIAC_EX";
        break;
      }
      break;
    case ANSWERS_GROWTH:
      switch (BOX->ANSWER) {
      case 0:
        KEY = "FM_RND_EX";
        break;
      case 1:
        KEY = "FM_HASUU_EX";
        break;
      }
      break;
    }
    if (KEY != NULL) {
      TEXT = MessageGet(KEY);
      COUNT = LENGTH = 0;
      START = TEXT;
      for (;;) {
        if (*TEXT == 0 || *TEXT == '\n') {
          if (LENGTH > 0) {
            memcpy(LINES[COUNT], START, LENGTH);
          }
          LINES[COUNT][LENGTH] = 0;
          COUNT++;
          if (*TEXT == 0) {
            break;
          }
          TEXT++;
          LENGTH = 0;
          START = TEXT;
        } else {
          TEXT++;
          LENGTH++;
        }
      }
      for (i = 0; i < COUNT; i++) {
        TextQueueStyled(X + 40, (s16)DOWN + (TEXT_Y + 82 + i * LINE_HEIGHT), TEXT_CYAN, 1, 0, LINES[i], 1.0f, 0.0f);
      }
    }
    move_depth(13.0f);
    reset_layer();
  }
}

// opens, holds or closes the box, every tick
void MessageBoxUpdate(MessageBox *BOX) {
  tick_box(BOX);
}

// the lines of the text and the row of the answers
static inline s32 text_height(MessageBox *BOX, u8 ASKS) {
  s32 ANSWERS_HEIGHT = ASKS ? LINE_HEIGHT : 0;
  s32 HEIGHT = BOX->LINE_COUNT * LINE_HEIGHT;

  HEIGHT += ANSWERS_HEIGHT;
  return HEIGHT;
}

// opens the box with a text, which can have several lines. ASKS leaves room for the answers, and TYPE says which they are
void MessageBoxOpen(MessageBox *BOX, char *KEY, u8 ASKS, u8 WARNS, s16 TYPE) {
  char *START;
  s32 COUNT;
  char *TEXT;
  s32 LENGTH;
  f32 WIDTH;
  s32 HEIGHT;

  memset(BOX, 0, sizeof(*BOX));
  BOX->STATE = 0;
  BOX->FLAGS = 0;
  BOX->TIMER = 0;
  BOX->STATE = MESSAGE_BOX_OPEN;
  BOX->TYPE = TYPE;
  if (WARNS) {
    BOX->FLAGS |= MESSAGE_BOX_WARNS;
  } else {
    BOX->FLAGS &= ~MESSAGE_BOX_WARNS;
  }
  BOX->WIDTH = 200;
  if (BOX->TYPE == ANSWERS_DIFFICULTY || BOX->TYPE == ANSWERS_GROWTH || BOX->TYPE == ANSWERS_TEST_CHAPTER) {
    BOX->WIDTH = 400;
  }
  TEXT = MessageGet(KEY);
  COUNT = LENGTH = 0;
  START = TEXT;
  for (;;) {
    if (*TEXT == 0 || *TEXT == '\n') {
      if (LENGTH > 0) {
        memcpy(BOX->LINES[COUNT].TEXT, START, LENGTH);
      }
      BOX->LINES[COUNT].TEXT[LENGTH] = 0;
      WIDTH = TextWidth(BOX->LINES[COUNT].TEXT, -1, 1.0f);
      if (WIDTH > BOX->WIDTH) {
        BOX->WIDTH = WIDTH;
      }
      COUNT++;
      if (*TEXT == 0) {
        break;
      }
      TEXT++;
      LENGTH = 0;
      START = TEXT;
    } else {
      TEXT++;
      LENGTH++;
    }
  }
  BOX->LINE_COUNT = COUNT;
  BOX->WIDTH += 24;
  HEIGHT = text_height(BOX, ASKS);
  HEIGHT += BOX->FLAGS & MESSAGE_BOX_WARNS ? WARNING_HEIGHT : 0;
  BOX->HEIGHT = HEIGHT + 32;
  // room for what the chosen answer means
  if (BOX->TYPE == ANSWERS_DIFFICULTY || BOX->TYPE == ANSWERS_GROWTH) {
    BOX->HEIGHT += 136;
  }
  if (BOX->TYPE == ANSWERS_TEST_CHAPTER) {
    BOX->HEIGHT += 10;
  }
  if (ASKS) {
    BOX->FLAGS |= MESSAGE_BOX_ASKS;
  }
  MessageBoxPlaceAnswers(BOX);
}

// holds the menu for some ticks
void FileMenuWait(s32 TICKS, FileMenuProc *PARENT) {
  FileMenuWaitProc *PROC = PROC_VIEW_OF(FileMenuWaitProc, ProcStartBlocking(FILE_MENU_WAIT_SCRIPT, PROC_OF(PARENT)));

  PROC->W.ELAPSED = 0.0f;
  PROC->W.DURATION = TICKS;
}

void FileMenuWaitUpdate(FileMenuWaitProc *PROC) {
  PROC->W.ELAPSED += 1.0f;
  if (PROC->W.ELAPSED >= PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}

// draws the name of a chapter once its picture is there
void ChapterTitleDraw(s32 LEFT, s32 TOP, s32 CHAPTER) {
  ResFixHdr *TEXTURES = title_picture(CHAPTER);
  s16 Y;
  s16 X;
  u16 WIDTH;
  u16 HEIGHT;
  ResFixA *HEADER;

  if (TEXTURES != NULL) {
    HEADER = PICTURE_HEADER(TEXTURES, 0);
    WIDTH = HEADER->width;
    HEIGHT = HEADER->height;
    use_picture(TEXTURES, 0);
    Gfx2DBeginDraw(1);
    X = LEFT;
    Y = TOP;
    set_corners(X, Y, WIDTH, HEIGHT);
    Gfx2DEndDraw();
  }
}

static inline void release_titles(Chap802A3CF0 *TITLE) {
  s32 i;

  for (i = 0; i < CHAPTER_TITLES; i++, TITLE++) {
    if (TITLE->TEXTURES != NULL) {
      TexturesReleaseSlot(&TITLE->TEXTURES);
    }
    TITLE->TEXTURES = NULL;
  }
}

void ChapterTitlesRelease(void) {
  s32 i;

  ProcEndScript(LOAD_CHAPTER_TITLES_SCRIPT);
  for (i = 0; i < CHAPTER_TITLES; i++) {
    if (CHAPTER_TITLES_TABLE[i].TEXTURES != NULL) {
      TexturesReleaseSlot(&CHAPTER_TITLES_TABLE[i].TEXTURES);
    }
    CHAPTER_TITLES_TABLE[i].TEXTURES = NULL;
  }
}

// loads the pictures with the names of CHAPTERS, a list that ends with -1. PARENT waits for them
void ChapterTitlesLoad(s32 *CHAPTERS, sptr PARENT) {
  char PATH[0x30];
  Chap802A3CF0 *TITLES;
  Chap802A3CF0 *TITLE;
  s32 CHAPTER;
  s32 ZERO = 0;
  s32 *NEXT = CHAPTERS;

  ProcEndScript(LOAD_CHAPTER_TITLES_SCRIPT);
  // the choice between twice the same is only there for the registers of the original
  TITLES = ZERO ? CHAPTER_TITLES_TABLE : CHAPTER_TITLES_TABLE;
  release_titles(TITLES);
  while ((CHAPTER = *NEXT) != -1) {
    TITLE = find_in(TITLES, CHAPTER);
    if (TITLE != NULL) {
      LanguagePath(PATH, "window/chapter2/", TITLE->FILE);
      CachePreload(PATH);
    }
    NEXT++;
  }
  ProcStartBlocking(LOAD_CHAPTER_TITLES_SCRIPT, (Proc802B0BB8 *)PARENT);
}

// takes the pictures that have been read ahead
void ChapterTitlesTake(void) {
  char PATH[0x30];
  s32 i;

  for (i = 0; i < CHAPTER_TITLES; i++) {
    LanguagePath(PATH, "window/chapter2/", CHAPTER_TITLES_TABLE[i].FILE);
    if (CacheGetFlags(PATH) & CACHE_READY) {
      TexturesLoadSlot(&CHAPTER_TITLES_TABLE[i].TEXTURES, PATH);
    }
  }
}

PORT_SECTION(".rodata") char *FILE_MENU_KEYS[12] = {
  "FM_START", "FM_LOAD", "FM_CONTINUE", "FM_COPY", "FM_DELETE", "FM_SAVE", "FM_EXTRA", "FM_SOUNDROOM", "FM_EXTRAMAP", "FM_ILLUST",
  "FM_MOVIE", "FM_CONNECT"
};
PORT_C_END
