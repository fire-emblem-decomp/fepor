#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/system/ease_types.h"
#include "game/gfx/flat_draw.h"
#include "game/save/system_record.h"
#include "game/map/game_state.h"
#include "game/system/database_tables.h"
#include "game/screen/trial_strings.h"
#include "game/screen/trial_menu_work.h"
#include "game/screen/trial_result_work.h"
#include "game/system/pad_record.h"
#include "game/gfx/texture_palette.h"
#include "game/system/game_scenes.h"
#include "game/gxcolor.h"
#include "game/text/text_colors.h"
#include "game/proto/chapter_get.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/screen_functions.h"
#include "game/proto/chapter_goal.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/unit_status.h"
#include "game/proto/menu_frames.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#ifndef __MWERKS__
#include "game/proto/bases_draw.h"
#endif
#include "game/proto/text_color_get.h"
#pragma force_active off

// the two screens of the trial maps: the list of them ("E_TrialMenu") and the page with the ranks after one ("E_TrialResult")

#ifdef PORT_GAME_SDK
void *memcpy(void *TARGET, const void *SOURCE, u32 SIZE);
void *memset(void *TARGET, s32 VALUE, u32 SIZE);
char *strcat(char *TARGET, const char *TEXT);
char *strcpy(char *TARGET, const char *TEXT);
#endif

#ifdef __MWERKS__
// a word here, a byte where it is defined
s32 BasesPicturesAreReady(void);
void BasesPicturesLoad(void);
void BasesPicturesPreload(void);
void TrialFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
#endif

// the labels of "E_TrialMenu"
enum {
  TRIAL_MENU_LIST = 0,
  TRIAL_MENU_ASK = 1,
  TRIAL_MENU_LEAVE = 2
};

// the pictures of window/trialmenu.tpl
enum {
  TRIAL_PICTURE_TITLE = 0,
  TRIAL_PICTURE_ORNAMENT = 1,
  TRIAL_PICTURE_BAND = 2,
  TRIAL_PICTURE_WINDOW = 3,
  // one for each map
  TRIAL_PICTURE_MAPS = 4
};

f32 Ease(s32 TYPE, f32 FROM, f32 TO, f32 TIME, f32 LENGTH);
void TrialResultDrawTable(TrialResultData *DATA, f32 X, f32 Y);

#pragma force_active on

// draws the page with the ranks
void TrialResultDraw(TrialResultProc *PROC) {
  f32 WIDTH;
  char *TITLE;
  TrialResultData *DATA;

  DATA = PROC->W.DATA;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 30.0f, 1.0f);
  Gfx2DStateEnd();
  move_depth(-1.0f);
  // the band behind the title, the second half is the first one mirrored
  Gfx2DStateBegin();
  Gfx2DStatePicture(DATA->TEXTURE, 1, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(304.0f, 18.0f, 0.0f, 0.0f);
  Gfx2DSetCorner2(608.0f, 74.0f, 304.0f, 56.0f);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(0.0f, 18.0f, 304.0f, 0.0f);
  Gfx2DSetCorner2(304.0f, 74.0f, 0.0f, 56.0f);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  move_depth(-1.0f);
  use_text();
  TITLE = MessageGet(TRIAL_TEXT(0x83, "MTM_TRI_RES_TITLE"));
  WIDTH = TextWidth(TITLE, -1, 1.2f);
  TextQueueStyled(-(0.5f * WIDTH - 304.0f), 30, TEXT_BLACK, 0, 0, TITLE, 1.2f, 0.0f);
  move_depth(2.0f);
  TrialResultDrawTable(DATA, 64.0f, 128.0f);
}

// the table with the turns, the time and the ranks, with its corner at X and Y. the japanese page has fixed places for the
// ranks, the others put them behind their words
#pragma push
#pragma opt_common_subs off
void TrialResultDrawTable(TrialResultData *DATA, f32 X, f32 Y) {
  u32 HOURS;
  u32 MINUTES;
  u32 SECONDS;
  GXColor COLOR;
  ResFixA *SIZE;
  u16 HEIGHT;
  s32 VALUE;
  u16 WIDTH;
  char *NAME;

  TicksToClock(DATA->TIME, &HOURS, &MINUTES, &SECONDS);
  if (HOURS > 99) {
    HOURS = 99;
    MINUTES = 59;
    SECONDS = 59;
  }
  move_depth(-1.0f);
  COLOR = *TextColorGet(TEXT_WHITE);
  SIZE = PORT_PTR(ResFixA, TexturesGet(DATA->TEXTURE, 0)->a);
  WIDTH = SIZE->width;
  HEIGHT = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(DATA->TEXTURE, 0, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, WIDTH, HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  move_depth(-1.0f);
  use_text();
  if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
    f32 TURNS_Y;
    f32 LEFT;
    f32 WORDS_Y;
    f32 RANK_X;
    f32 RANKS_Y;
    f32 TOTAL_Y;

    TextQueueStyled(96.0f + X, TURNS_Y = 48.0f + Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0x95, "MTM_TRI_RES_COMP_TURN")), 1.0f, 0.0f);
    TextQueueStyled(216.0f + X, 44.0f + Y, TEXT_YELLOW, 1, 0, TRIAL_TEXT(0xAB, "%d"), 1.2f, 0.0f, lbl_8033A708.TURN);
    TextQueueStyled(248.0f + X, TURNS_Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0xAE, "MTM_TRI_RES_TURN")), 1.0f, 0.0f);
    TextQueueStyled(LEFT = 94.0f + X, 80.0f + Y, TEXT_WHITE, 1, 0, TRIAL_TEXT(0xBF, "#C01%s  #C06%02d\201F%02d\201F%02d"), 1.0f, 0.0f,
                    MessageGet(TRIAL_TEXT(0xDC, "MTM_TRI_RES_PLAYTIME")), HOURS, MINUTES, SECONDS);
    TextQueueStyled(LEFT, WORDS_Y = 112.0f + Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0xF1, "MTM_TRI_RES_TACT_RANK")), 1.0f, 0.0f);
    TextQueueStyled(RANK_X = 182.0f + X, RANKS_Y = 108.0f + Y, TEXT_YELLOW, 1, 0, TRIAL_TEXT(0x107, "%c"), 1.2f, 0.0f, TrialTacticsRank(&lbl_8033A708));
    TextQueueStyled(254.0f + X, WORDS_Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0x10A, "MTM_TRI_RES_ALIVE_RANK")), 1.0f, 0.0f);
    TextQueueStyled(342.0f + X, RANKS_Y, TEXT_YELLOW, 1, 0, TRIAL_TEXT(0x107, "%c"), 1.2f, 0.0f, (u8)TrialSurvivalRank(&lbl_8033A708));
    TextQueueStyled(LEFT, 144.0f + Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0x121, "MTM_TRI_RES_BTL_RANK")), 1.0f, 0.0f);
    TextQueueStyled(RANK_X, 140.0f + Y, TEXT_YELLOW, 1, 0, TRIAL_TEXT(0x107, "%c"), 1.2f, 0.0f, (u8)TrialPowerRank(&lbl_8033A708));
    TextQueueStyled(294.0f + X, TOTAL_Y = 184.0f + Y, 0x19, 1, 0, MessageGet(TRIAL_TEXT(0x136, "MTM_TRI_RES_TOTAL_RANK")), 1.2f, 0.0f);
    TextQueueStyled(406.0f + X, TOTAL_Y, TEXT_YELLOW, 1, 0, TRIAL_TEXT(0x107, "%c"), 1.2f, 0.0f, TrialTotalRank(&lbl_8033A708));
  } else {
    f32 LEFT;
    f32 WORDS_Y;
    f32 RANKS_Y;
    f32 MIDDLE;
    f32 TOTAL_Y;
    f32 TOTAL_X;

    TextQueueStyled(96.0f + X, 48.0f + Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0x95, "MTM_TRI_RES_COMP_TURN")), 1.0f, 0.0f);
    TextQueueStyled(216.0f + X, 44.0f + Y, TEXT_YELLOW, 1, 0, TRIAL_TEXT(0xAB, "%d"), 1.2f, 0.0f, lbl_8033A708.TURN);
    TextQueueStyled(LEFT = 94.0f + X, 80.0f + Y, TEXT_WHITE, 1, 0, TRIAL_TEXT(0x14D, "#C01%s   #C06%02d\201F%02d\201F%02d"), 1.0f, 0.0f,
                    MessageGet(TRIAL_TEXT(0xDC, "MTM_TRI_RES_PLAYTIME")), HOURS, MINUTES, SECONDS);
    TextQueueStyled(LEFT, WORDS_Y = 112.0f + Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0xF1, "MTM_TRI_RES_TACT_RANK")), 1.0f, 0.0f);
    VALUE = TrialTacticsRank(&lbl_8033A708);
    TextQueueStyled(32.0f + (LEFT + TextWidth(MessageGet(TRIAL_TEXT(0xF1, "MTM_TRI_RES_TACT_RANK")), -1, 1.0f)), RANKS_Y = 108.0f + Y, TEXT_YELLOW, 1, 0,
                    TRIAL_TEXT(0x107, "%c"), 1.2f, 0.0f, VALUE);
    TextQueueStyled(MIDDLE = 254.0f + X, WORDS_Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0x10A, "MTM_TRI_RES_ALIVE_RANK")), 1.0f, 0.0f);
    VALUE = (u8)TrialSurvivalRank(&lbl_8033A708);
    TextQueueStyled(32.0f + (MIDDLE + TextWidth(MessageGet(TRIAL_TEXT(0x10A, "MTM_TRI_RES_ALIVE_RANK")), -1, 1.0f)), RANKS_Y, TEXT_YELLOW, 1, 0,
                    TRIAL_TEXT(0x107, "%c"), 1.2f, 0.0f, VALUE);
    TextQueueStyled(LEFT, 144.0f + Y, TEXT_WHITE, 1, 0, MessageGet(TRIAL_TEXT(0x121, "MTM_TRI_RES_BTL_RANK")), 1.0f, 0.0f);
    VALUE = (u8)TrialPowerRank(&lbl_8033A708);
    TextQueueStyled(32.0f + (LEFT + TextWidth(MessageGet(TRIAL_TEXT(0x121, "MTM_TRI_RES_BTL_RANK")), -1, 1.0f)), 140.0f + Y, TEXT_YELLOW, 1, 0,
                    TRIAL_TEXT(0x107, "%c"), 1.2f, 0.0f, VALUE);
    TextQueueStyled(TOTAL_X = 294.0f + X, TOTAL_Y = 184.0f + Y, 0x19, 1, 0, MessageGet(TRIAL_TEXT(0x136, "MTM_TRI_RES_TOTAL_RANK")), 1.2f, 0.0f);
    VALUE = TrialTotalRank(&lbl_8033A708);
    TextQueueStyled(32.0f + (TOTAL_X + TextWidth(MessageGet(TRIAL_TEXT(0x136, "MTM_TRI_RES_TOTAL_RANK")), -1, 1.0f)), TOTAL_Y, TEXT_YELLOW, 1, 0,
                    TRIAL_TEXT(0x107, "%c"), 1.2f, 0.0f, VALUE);
  }
  // the name of the map in a frame at the top
  move_depth(-2.0f);
  TrialFrameDraw(112.0f + X, Y - 22.0f, 266, 48, 0xFF, 0x10);
  move_depth(-1.0f);
  use_text();
  switch (lbl_8033A708.CHAPTER) {
  case TRIAL_MAPS + 1:
    NAME = MessageGet(TRIAL_TEXT(0x16B, "MTM_TRI_MAP1"));
    break;
  case TRIAL_MAPS + 2:
    NAME = MessageGet(TRIAL_TEXT(0x178, "MTM_TRI_MAP2"));
    break;
  case TRIAL_MAPS + 3:
    NAME = MessageGet(TRIAL_TEXT(0x185, "MTM_TRI_MAP3"));
    break;
  case TRIAL_MAPS + 4:
    NAME = MessageGet(TRIAL_TEXT(0x192, "MTM_TRI_MAP4"));
    break;
  case TRIAL_MAPS + 5:
    NAME = MessageGet(TRIAL_TEXT(0x19F, "MTM_TRI_MAP5"));
    break;
  case TRIAL_MAPS + 6:
    NAME = MessageGet(TRIAL_TEXT(0x1AC, "MTM_TRI_MAP6"));
    break;
  }
  VALUE = (s16)TextWidth(NAME, -1, 1.0f) / 2;
  TextQueueStyled(240.0f + X - VALUE, Y - 12.0f, TEXT_WHITE, 1, 0, NAME, 1.0f, 0.0f);
  move_depth(5.0f);
}
#pragma pop

// waits for the pictures
void TrialResultLoad(TrialResultProc *PROC) {
  if ((CacheGetFlags(TRIAL_TEXT(0x1B9, "window/achieve.cms")) & CACHE_READY) && BasesPicturesAreReady() != 0) {
    BasesPicturesLoad();
    PROC->W.DRAW = (Proc802B0BB8 *)AutoCall((void *)TrialResultDraw, (sptr)PROC);
    ProcWake(PROC_OF(PROC));
  }
}

void TrialResultOpen(TrialResultProc *PROC) {
  TrialResultData *DATA = PROC->W.DATA;

  SoundStopAll(1000);
  DATA->STATE = 0;
  DATA->SELECTION = 0;
  DATA->TIME = lbl_8033A708.F60;
  TexturesLoadSlot(&DATA->TEXTURE, TRIAL_TEXT(0x1B9, "window/achieve.cms"));
  BasesPicturesPreload();
}

// closes the list
void TrialMenuClose(TrialMenuProc *PROC) {
  TrialMenuData *MENU;

  MENU = PROC->W.DATA;
  TexturesReleaseSlot(&MENU->PICTURES);
  ArenaFree((u8 *)MENU);
}

static inline void move_cursor(TrialMenuEntry *CURSOR, s32 X, s32 Y) {
  CURSOR->MOVE_TICKS = TRIAL_CURSOR_TICKS;
  CURSOR->FROM_X = CURSOR->X;
  CURSOR->FROM_Y = CURSOR->Y;
  CURSOR->TO_X = X;
  CURSOR->TO_Y = Y;
}

static inline u8 map_number(TrialMenuData *MENU, s32 INDEX) {
  return MENU->MAPS[INDEX];
}

// the question before a map: yes begins it, no and b go back to the list
void TrialMenuAnswer(TrialMenuProc *PROC) {
  TrialMenuData *MENU;
  u32 TRIG;
  u32 REPEAT;
  s32 ANSWER;

  MENU = PROC->W.DATA;
  TRIG = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  REPEAT = PLAYER_PAD->trig;
  ANSWER = MENU->CURSORS[TRIAL_CURSOR_ANSWER].SELECTED;
  if (TRIG & PAD_KEY_A) {
    if (ANSWER == 0) {
      SFXPlay(TRIAL_TEXT(0x1CC, "SFX_SYS_SELECT3"), 100);
      GameSetTrialMap(map_number(MENU, MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED) + TRIAL_MAPS + 1);
      GameSetNextScene(SCENE_TRIAL_MAP);
      ProcGoto(PROC_OF(PROC), TRIAL_MENU_LEAVE);
    } else {
      SFXPlay(TRIAL_TEXT(0x1DC, "SFX_SYS_SELECT1"), 100);
      ProcGoto(PROC_OF(PROC), TRIAL_MENU_LIST);
    }
    return;
  }
  if (TRIG & PAD_KEY_B) {
    SFXPlay(TRIAL_TEXT(0x1EC, "SFX_SYS_CANCEL1"), 100);
    ProcGoto(PROC_OF(PROC), TRIAL_MENU_LIST);
    return;
  }
  if (REPEAT & PAD_ANY_LEFT) {
    MENU->CURSORS[TRIAL_CURSOR_ANSWER].SELECTED = 0;
    move_cursor(&MENU->CURSORS[TRIAL_CURSOR_ANSWER], 445, 61);
  }
  if (REPEAT & PAD_ANY_RIGHT) {
    MENU->CURSORS[TRIAL_CURSOR_ANSWER].SELECTED = 1;
    move_cursor(&MENU->CURSORS[TRIAL_CURSOR_ANSWER], 510, 61);
  }
  if (ANSWER != MENU->CURSORS[TRIAL_CURSOR_ANSWER].SELECTED) {
    SFXPlay(TRIAL_TEXT(0x1FC, "SFX_SYS_CURSOR_WINDOW_MOVE2"), 100);
  }
}

static inline void split_lines(TrialMenuData *MENU, char *TEXT) {
  char *LINE;
  s32 COUNT;
  s32 LENGTH;
  char *CURSOR;

  LINE = CURSOR = TEXT;
  COUNT = LENGTH = 0;
  for (;;) {
    if (*CURSOR == 0 || *CURSOR == '\n') {
      if (LENGTH > 0) {
        memcpy(MENU->LINES[COUNT], LINE, LENGTH);
      }
      MENU->LINES[COUNT][LENGTH] = 0;
      LENGTH = 0;
      COUNT++;
      if (*CURSOR == 0) {
        break;
      }
      CURSOR++;
      LINE = CURSOR;
    } else {
      CURSOR++;
      LENGTH++;
    }
  }
  MENU->LINE_COUNT = COUNT;
}

#pragma push
#pragma use_lmw_stmw on
// opens the window of the map with the question
void TrialMenuAsk(TrialMenuProc *PROC) {
  TrialMenuData *MENU = PROC->W.DATA;

  MENU->ASKING = 1;
  MENU->CURSORS[TRIAL_CURSOR_MAPS].MOVING = 0;
  MENU->CURSORS[TRIAL_CURSOR_ANSWER].VISIBLE = 1;
  MENU->CURSORS[TRIAL_CURSOR_ANSWER].MOVING = 1;
  MENU->CURSORS[TRIAL_CURSOR_ANSWER].SELECTED = 0;
  MENU->CURSORS[TRIAL_CURSOR_ANSWER].X = 450;
  MENU->CURSORS[TRIAL_CURSOR_ANSWER].Y = 61;
  MENU->LINES[0][0] = 0;
  MENU->LINES[1][0] = 0;
  MENU->LINES[2][0] = 0;
  MENU->LINES[3][0] = 0;
  MENU->LINES[4][0] = 0;
  split_lines(MENU, MessageGet(MENU->DESCRIPTIONS[MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED]));
  SFXPlay(TRIAL_TEXT(0x218, "SFX_SYS_ATT_WINDOW_OPEN1"), 100);
  strcpy(MENU->HINTS, TRIAL_TEXT(0x231, "#P036"));
  strcat(MENU->HINTS, MessageGet(TRIAL_TEXT(0x237, "MTM_SELECT")));
  strcat(MENU->HINTS, TRIAL_TEXT(0x242, "\201@#P027"));
  strcat(MENU->HINTS, MessageGet(TRIAL_TEXT(0x24A, "MTM_DECIDE")));
  strcat(MENU->HINTS, TRIAL_TEXT(0x255, "\201@#P028"));
  strcat(MENU->HINTS, MessageGet(TRIAL_TEXT(0x25D, "MTM_CANCEL")));
}
#pragma pop

// where the hand stands in the list
#define LIST_CURSOR_X 49
#define LIST_CURSOR_Y(INDEX) ((INDEX) * 24 + 120)

// the buttons in the list
void TrialMenuInput(TrialMenuProc *PROC) {
  TrialMenuData *MENU;
  u32 TRIG;
  u32 REPEAT;
  s16 OLD;
  s16 NEW;

  MENU = PROC->W.DATA;
  TRIG = PLAYER_PAD->held;
  TRIG = TRIG & (PLAYER_PAD->prev ^ TRIG);
  REPEAT = PLAYER_PAD->trig;
  OLD = MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED;
  if (TRIG & PAD_KEY_A) {
    SFXPlay(TRIAL_TEXT(0x1DC, "SFX_SYS_SELECT1"), 100);
    ProcGoto(PROC_OF(PROC), TRIAL_MENU_ASK);
    return;
  }
  if (TRIG & PAD_KEY_B) {
    SFXPlay(TRIAL_TEXT(0x1EC, "SFX_SYS_CANCEL1"), 100);
    GameSetNextScene(SCENE_FILE_MENU_AGAIN);
    ProcGoto(PROC_OF(PROC), TRIAL_MENU_LEAVE);
    return;
  }
  if (REPEAT & PAD_ANY_UP) {
    MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED = OLD - 1;
    if (MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED < 0) MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED = 0;
  }
  if (REPEAT & PAD_ANY_DOWN) {
    MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED++;
    if (MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED > MENU->COUNT - 1) MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED = MENU->COUNT - 1;
  }
  NEW = MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED;
  if (OLD != NEW) {
    move_cursor(&MENU->CURSORS[TRIAL_CURSOR_MAPS], LIST_CURSOR_X, LIST_CURSOR_Y(NEW));
    SFXPlay(TRIAL_TEXT(0x268, "SFX_SYS_CURSOR_WINDOW_MOVE1"), 100);
    // the new picture fades in over the old one
    MENU->OLD_PICTURE = MENU->PICTURE;
    MENU->PICTURE = MENU->MAPS[MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED];
    MENU->PICTURE_ALPHA = 0;
  }
}

// back to the list, without the question
void TrialMenuShowList(TrialMenuProc *PROC) {
  TrialMenuData *MENU = PROC->W.DATA;

  MENU->ASKING = 0;
  MENU->CURSORS[TRIAL_CURSOR_MAPS].VISIBLE = 1;
  MENU->CURSORS[TRIAL_CURSOR_MAPS].MOVING = 1;
  MENU->CURSORS[TRIAL_CURSOR_MAPS].X = LIST_CURSOR_X;
  MENU->CURSORS[TRIAL_CURSOR_MAPS].Y = LIST_CURSOR_Y(MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED);
  MENU->CURSORS[TRIAL_CURSOR_ANSWER].VISIBLE = 0;
  strcpy(MENU->HINTS, TRIAL_TEXT(0x284, "#P035"));
  strcat(MENU->HINTS, MessageGet(TRIAL_TEXT(0x237, "MTM_SELECT")));
  strcat(MENU->HINTS, TRIAL_TEXT(0x242, "\201@#P027"));
  strcat(MENU->HINTS, MessageGet(TRIAL_TEXT(0x24A, "MTM_DECIDE")));
  strcat(MENU->HINTS, TRIAL_TEXT(0x255, "\201@#P028"));
  strcat(MENU->HINTS, MessageGet(TRIAL_TEXT(0x28A, "MTM_RETURN")));
}

// waits for the pictures
void TrialMenuLoad(Proc802B0BB8 *PROC) {
  char PATH[0x40];

  LanguagePath(PATH, TRIAL_TEXT(0x295, "window/"), TRIAL_TEXT(0x29D, "trialmenu.tpl"));
  if (CacheGetFlags(PATH) & CACHE_READY) {
    ProcWake(PROC);
  }
}

#define ADD_MAP(NAME_OFFSET, NAME, DESCRIPTION_OFFSET, DESCRIPTION, MAP) \
  MENU->NAMES[COUNT] = TRIAL_TEXT(NAME_OFFSET, NAME); \
  MENU->DESCRIPTIONS[COUNT] = TRIAL_TEXT(DESCRIPTION_OFFSET, DESCRIPTION); \
  MENU->MAPS[COUNT] = MAP; \
  COUNT++;

// makes the list. three of the maps come with a finished game and its difficulty, the others with a link with an older game.
// the first of those needs the binding blade in japan, elsewhere one of the other two will do
void TrialMenuOpen(TrialMenuProc *PROC) {
  char PATH[0x40];
  TrialMenuData *MENU;
  s32 COUNT;

  MENU = PROC->W.DATA;
  LanguagePath(PATH, TRIAL_TEXT(0x295, "window/"), TRIAL_TEXT(0x29D, "trialmenu.tpl"));
  memset(MENU, 0, sizeof(*MENU));
  MENU->PICTURE_ALPHA = 0xFF;
  COUNT = 0;
  if (SYSTEM_RECORD.FLAGS & SYSTEM_FINISHED) {
    ADD_MAP(0x16B, "MTM_TRI_MAP1", 0x2AB, "MTM_TRI_MAP1_EX", 0)
  }
  if (SYSTEM_RECORD.FLAGS & SYSTEM_FINISHED_NORMAL) {
    ADD_MAP(0x178, "MTM_TRI_MAP2", 0x2BB, "MTM_TRI_MAP2_EX", 1)
  }
  if (SYSTEM_RECORD.FLAGS & SYSTEM_FINISHED_HARD) {
    ADD_MAP(0x185, "MTM_TRI_MAP3", 0x2CB, "MTM_TRI_MAP3_EX", 2)
  }
  if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
    if (SYSTEM_RECORD.FLAGS & SYSTEM_ART_BINDING_BLADE) {
      ADD_MAP(0x192, "MTM_TRI_MAP4", 0x2DB, "MTM_TRI_MAP4_EX", 3)
    }
  } else if ((SYSTEM_RECORD.FLAGS & SYSTEM_ART_BLAZING_SWORD) || (SYSTEM_RECORD.FLAGS & SYSTEM_ART_SACRED_STONES)) {
    ADD_MAP(0x192, "MTM_TRI_MAP4", 0x2DB, "MTM_TRI_MAP4_EX", 3)
  }
  if (SYSTEM_RECORD.FLAGS & SYSTEM_ART_BLAZING_SWORD) {
    ADD_MAP(0x19F, "MTM_TRI_MAP5", 0x2EB, "MTM_TRI_MAP5_EX", 4)
  }
  if (SYSTEM_RECORD.FLAGS & SYSTEM_ART_SACRED_STONES) {
    ADD_MAP(0x1AC, "MTM_TRI_MAP6", 0x2FB, "MTM_TRI_MAP6_EX", 5)
  }
  MENU->COUNT = COUNT;
  MENU->OLD_PICTURE = -1;
  MENU->PICTURE = MENU->MAPS[MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED];
  TexturesLoadSlot(&MENU->PICTURES, PATH);
}

static inline void draw_picture(TrialMenuData *MENU, s32 PICTURE, f32 X, f32 Y, f32 U, f32 V) {
  GXColor COLOR;
  ResFixA *SIZE;
  u16 WIDTH;
  u16 HEIGHT;

  COLOR = *TextColorGet(TEXT_WHITE);
  SIZE = PORT_PTR(ResFixA, TexturesGet(MENU->PICTURES, PICTURE)->a);
  WIDTH = SIZE->width;
  HEIGHT = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(MENU->PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, U, V);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U + WIDTH, V + HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the same with left and right changed
static inline void draw_mirrored(TrialMenuData *MENU, s32 PICTURE, f32 X, f32 Y, f32 U, f32 V) {
  GXColor COLOR;
  ResFixA *SIZE;
  u16 WIDTH;
  u16 HEIGHT;

  COLOR = *TextColorGet(TEXT_WHITE);
  SIZE = PORT_PTR(ResFixA, TexturesGet(MENU->PICTURES, PICTURE)->a);
  WIDTH = SIZE->width;
  HEIGHT = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(MENU->PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, U + WIDTH, V);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U, V + HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

static inline s32 widest_line(TrialMenuData *MENU) {
  s32 i;
  s32 WIDEST;
  u8 *AT;
  s32 WIDTH;

  AT = (u8 *)MENU;
  i = WIDEST = 0;
  for (; i < MENU->LINE_COUNT; i++) {
    WIDTH = TextWidth((char *)(AT + PORT_OFFSET(TrialMenuData, LINES)), -1, 1.0f);
    if (WIDTH > WIDEST) {
      WIDEST = WIDTH;
    }
    AT += sizeof(MENU->LINES[0]);
  }
  return WIDEST;
}

// draws the list, and over it the window of a map while the question is open
void TrialMenuDraw(TrialMenuProc *PROC) {
  u8 *AT;
  TrialMenuEntry *CURSOR;
  TrialMenuData *MENU;
  s32 TICK;
  s32 Y;
  s16 NAME_WIDTH;
  void *CHAPTER;
  s32 WIDEST;
  s32 i;
  f32 X;

  MENU = PROC->W.DATA;
  // the window grows in 5 ticks
  if ((s8)MENU->ASKING == 0) {
    MENU->SHADE -= 30;
    if (MENU->SHADE < 0) {
      MENU->SHADE = 0;
    }
    MENU->SCALE -= 0.2f;
    if (MENU->SCALE < 0.0f) {
      MENU->SCALE = 0.0f;
    }
  }
  if ((s32)MENU->ASKING == 1) {
    MENU->SHADE += 30;
    if (MENU->SHADE > 0x80) {
      MENU->SHADE = 0x80;
    }
    MENU->SCALE += 0.2f;
    if (MENU->SCALE > 1.0f) {
      MENU->SCALE = 1.0f;
    }
  }
  MENU->PICTURE_ALPHA += 20;
  if (MENU->PICTURE_ALPHA > 0xFF) {
    MENU->PICTURE_ALPHA = 0xFF;
  }
  for (i = 0; i < 2; i++) {
    CURSOR = &MENU->CURSORS[i];
    if (CURSOR->MOVE_TICKS > 0) {
      CURSOR->MOVE_TICKS--;
      TICK = TRIAL_CURSOR_TICKS - CURSOR->MOVE_TICKS;
      CURSOR->X = Ease(EASE_OUT_2, CURSOR->FROM_X, CURSOR->TO_X, TICK, 4.0f);
      CURSOR->Y = Ease(EASE_OUT_2, CURSOR->FROM_Y, CURSOR->TO_Y, TICK, 4.0f);
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  // the picture of the map
  if (MENU->OLD_PICTURE != -1) {
    Gfx2DStateBegin();
    Gfx2DStatePicture(MENU->PICTURES, MENU->OLD_PICTURE + TRIAL_PICTURE_MAPS, 0x11);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(226.0f, 110.0f, 0.0f, 0.0f);
    Gfx2DSetCorner2(586.0f, 380.0f, 360.0f, 270.0f);
    Gfx2DSetDrawAlpha(0xFF);
    Gfx2DEndDraw();
  }
  move_depth(-1.0f);
  Gfx2DStateBegin();
  Gfx2DStatePicture(MENU->PICTURES, MENU->PICTURE + TRIAL_PICTURE_MAPS, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(226.0f, 110.0f, 0.0f, 0.0f);
  Gfx2DSetCorner2(586.0f, 380.0f, 360.0f, 270.0f);
  Gfx2DSetDrawAlpha(MENU->PICTURE_ALPHA);
  Gfx2DEndDraw();
  // the list
  WindowDrawTwigsPanel(0xB3, 0xFB, 44.0f, 110.0f, 172.0f, MENU->COUNT * 24 + 24);
  move_depth(-1.0f);
  use_text();
  AT = (u8 *)MENU;
  for (i = 0, Y = 120; i < MENU->COUNT; Y += 24, i++) {
    TextQueueStyled(56, Y, TEXT_WHITE, 1, 0, MessageGet(((TrialMenuData *)AT)->NAMES[0]), 1.0f, 0.0f);
    AT += sizeof(MENU->NAMES[0]);
  }
  move_depth(1.0f);
  move_depth(-5.0f);
  if (MENU->CURSORS[TRIAL_CURSOR_MAPS].VISIBLE) {
    DrawMovingHand(MENU->CURSORS[TRIAL_CURSOR_MAPS].X, MENU->CURSORS[TRIAL_CURSOR_MAPS].Y, MENU->CURSORS[TRIAL_CURSOR_MAPS].MOVING);
    DrawMenuGlow(MENU->CURSORS[TRIAL_CURSOR_MAPS].X + 80, MENU->CURSORS[TRIAL_CURSOR_MAPS].Y + 14, 160, 23, 25, 100, MENU->CURSORS[TRIAL_CURSOR_MAPS].MOVING);
  }
  // it gets darker behind the window
  move_depth(-5.0f);
  use_plain();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(0.0f, 0.0f, 0.0f, 0.0f);
  Gfx2DSetCorner2(608.0f, 448.0f, 0.0f, 0.0f);
  Gfx2DSetColor(0, 0, 0, MENU->SHADE);
  Gfx2DEndDraw();
  move_depth(-1.0f);
  move_depth(-2.0f);
  // the title and the band with the question
  draw_picture(MENU, TRIAL_PICTURE_TITLE, 23.0f, 18.0f, 0.0f, 0.0f);
  move_depth(-1.0f);
  draw_picture(MENU, TRIAL_PICTURE_ORNAMENT, 39.0f, 26.0f, 0.0f, 0.0f);
  move_depth(2.0f);
  move_depth(-1.0f);
  draw_picture(MENU, TRIAL_PICTURE_BAND, 0.0f, 47.0f, 0.0f, 0.0f);
  draw_mirrored(MENU, TRIAL_PICTURE_BAND, 304.0f, 47.0f, 0.0f, 0.0f);
  move_depth(-1.0f);
  use_text();
  if ((s8)MENU->ASKING == 0) {
    TextQueueStyled(240, 61, TEXT_BLACK, 0, 0, MessageGet(TRIAL_TEXT(0x30B, "MTM_NAVI_SELECT")), 1.0f, 0.0f);
  }
  if ((s32)MENU->ASKING == 1) {
    TextQueueStyled(140, 61, TEXT_BLACK, 0, 0, MessageGet(TRIAL_TEXT(0x31B, "MTM_NAVI_OK")), 1.0f, 0.0f);
    TextQueueStyled(450, 61, TEXT_BLACK, 0, 0, MessageGet(TRIAL_TEXT(0x327, "MTM_YES")), 1.0f, 0.0f);
    TextQueueStyled(510, 61, TEXT_BLACK, 0, 0, MessageGet(TRIAL_TEXT(0x32F, "MTM_NO")), 1.0f, 0.0f);
  }
  move_depth(2.0f);
  move_depth(-5.0f);
  if (MENU->CURSORS[TRIAL_CURSOR_ANSWER].VISIBLE) {
    DrawMovingHand(MENU->CURSORS[TRIAL_CURSOR_ANSWER].X, MENU->CURSORS[TRIAL_CURSOR_ANSWER].Y, MENU->CURSORS[TRIAL_CURSOR_ANSWER].MOVING);
    DrawMenuGlow(MENU->CURSORS[TRIAL_CURSOR_ANSWER].X + 28, MENU->CURSORS[TRIAL_CURSOR_ANSWER].Y + 12, 80, 24, 25, 75, MENU->CURSORS[TRIAL_CURSOR_ANSWER].MOVING);
  }
  move_depth(8.0f);
  // the window: the map's name, what wins it and its description
  if (0.0f != MENU->SCALE) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(304.0f, 244.0f, 50.0f, MENU->SCALE);
    Gfx2DStateEnd();
    draw_picture(MENU, TRIAL_PICTURE_WINDOW, -232.0f, -136.0f, 0.0f, 0.0f);
    move_depth(-1.0f);
    NAME_WIDTH = TextWidth(MessageGet(MENU->NAMES[MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED]), -1, 1.0f);
    TextQueueStyled(-6 - NAME_WIDTH / 2, -104, TEXT_BLACK, 0, 0, MessageGet(MENU->NAMES[MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED]), 1.0f, 0.0f);
    CHAPTER = ChapterGet(MENU->MAPS[MENU->CURSORS[TRIAL_CURSOR_MAPS].SELECTED] + TRIAL_MAPS + 1);
    if (ChapterGoal(CHAPTER, 0)) {
      TextQueueStyled(-80, -66, TEXT_BLACK, 0, 0, MessageGet(ChapterGoal(CHAPTER, 0)), 1.0f, 0.0f);
    }
    if (ChapterGoal(CHAPTER, 1)) {
      TextQueueStyled(40, -66, TEXT_BLACK, 0, 0, MessageGet(ChapterGoal(CHAPTER, 1)), 1.0f, 0.0f);
    }
    WIDEST = widest_line(MENU);
    X = 0.5f * (464 - WIDEST) + -232.0f;
    AT = (u8 *)MENU;
    for (i = 0, Y = -22; i < MENU->LINE_COUNT; Y += 24, i++) {
      TextQueueStyled(X, Y, TEXT_LABEL, 0, 0, (char *)(AT + PORT_OFFSET(TrialMenuData, LINES)), 1.0f, 0.0f);
      AT += sizeof(MENU->LINES[0]);
    }
    move_depth(1.0f);
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 50.0f, 1.0f);
  Gfx2DStateEnd();
  DrawHintLine(MENU->HINTS, 0);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}
