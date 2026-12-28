#include "m2c/m2c_prelude.h"
#include "game/port_os_clock.h"
#include "game/port_wide.h"
#include "game/system/cache_flags.h"
#include "game/save/system_record.h"
#include "game/screen/illust_room_strings.h"
#include "game/screen/illust_room_cube.h"
#include "game/screen/illust_room_work.h"
#include "game/system/pad_record.h"
#include "game/screen/illust_room_titles_rect.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gfx/texture_palette.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/text/text_colors.h"
#ifndef __MWERKS__
#include "game/gfx/scroll_bar.h"
#endif
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/person_get_name.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/unit_status.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#ifndef __MWERKS__
#include "game/proto/bases_draw.h"
#endif
#include "game/proto/text_color_get.h"
#include "game/proto/memory_card.h"
#pragma force_active off

PORT_C_BEGIN
#ifdef PORT_GAME_SDK
char *strcat(char *TARGET, const char *TEXT);
char *strcpy(char *TARGET, const char *TEXT);
void GXSetScissor(u32 X, u32 Y, u32 WIDTH, u32 HEIGHT);
s64 OSGetTime(void);
f64 sin(f64 ANGLE);
#endif
#ifdef __MWERKS__
void *__nw__FUl(s32 SIZE);
s32 BasesPicturesAreReady(void);
void ListBarDraw(void *BAR);
void ListBarSetArrows(void *BAR, s32 ENABLED);
void BasesPicturesPreload(void);
void BasesPicturesLoad(void);
void BasesPicturesRelease(void);
void IllustRoomFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
void BraceDraw(s16 X, s16 Y, s16 WIDTH, u8 ALPHA, u16 FLAGS);
#endif
void IllustRoomClipTitles(void *UNUSED, RectXYWH16 *RECT);
extern IllustEntry ILLUST_ROOM_GBA1[];
extern IllustEntry ILLUST_ROOM_GBA2[];
extern IllustEntry ILLUST_ROOM_GBA3[];
extern s8 lbl_80376690;
PORT_C_END

#pragma push
#pragma force_active on
#pragma use_lmw_stmw on
// the player picks a title: a shows the illustration (label 2), b goes back to the sets (label 0). a person the player doesn't know yet
// can't be picked
PORT_C_ENTRY void IllustRoomTitleInput(IllustRoomProc *PROC) {
  s32 REPEAT;
  IllustGrid *GRID;
  s32 OLD;
  s32 TRIG;

  GRID = PROC->W.GRID;
  REPEAT = PLAYER_PAD->trig;
  OLD = GRID->SELECTED;
  TRIG = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((TRIG & PAD_KEY_A) && !FadeIsRunning()) {
    IllustEntry *ENTRY = &ILLUST_ROOM_CUBE[GRID->SELECTED];
    if (GRID->MODE != ILLUST_SET_CUBE || SystemHasPerson(&SYSTEM_RECORD, PersonGetByPID((const char *)ENTRY->LABEL))) {
      SFXPlay(ILLUST_ROOM_TEXT(0xEA4, "SFX_SYS_SELECT1"), 100);
      ProcGoto(PROC_OF(PROC), 2);
      FadeStart(3, 180);
    }
  } else if ((TRIG & PAD_KEY_B) && !FadeIsRunning()) {
    SFXPlay(ILLUST_ROOM_TEXT(0xE2D, "SFX_SYS_CANCEL1"), 100);
    ProcGoto(PROC_OF(PROC), 0);
    FadeStart(3, 180);
  } else {
    if ((REPEAT & PAD_ANY_UP) && GRID->SELECTED >= ILLUST_IN_ROW) {
      GRID->SELECTED -= ILLUST_IN_ROW;
      if (GRID->SELECTED / ILLUST_IN_ROW - GRID->SCROLL <= 0 && GRID->SCROLL > 0) {
        GRID->SCROLL--;
        GRID->SCROLL_REST = -1.0f;
      }
    }
    if (REPEAT & PAD_ANY_DOWN) {
      s32 NEXT = GRID->SELECTED + ILLUST_IN_ROW;
      if (NEXT <= GRID->COUNT - 1) {
        GRID->SELECTED = NEXT;
        if (GRID->SELECTED / ILLUST_IN_ROW - GRID->SCROLL >= ILLUST_ROWS_SHOWN - 1) {
          s32 ROWS = GRID->COUNT / ILLUST_IN_ROW;
          if (GRID->COUNT % ILLUST_IN_ROW > 0) {
            ROWS++;
          }
          if (GRID->SCROLL < ROWS - ILLUST_ROWS_SHOWN) {
            GRID->SCROLL++;
            GRID->SCROLL_REST = 1.0f;
          }
        }
      }
    }
    if ((REPEAT & PAD_ANY_LEFT) && GRID->SELECTED % ILLUST_IN_ROW != 0) {
      GRID->SELECTED--;
    }
    if ((REPEAT & PAD_ANY_RIGHT) && GRID->SELECTED % ILLUST_IN_ROW != ILLUST_IN_ROW - 1) {
      s32 NEXT = GRID->SELECTED + 1;
      if (NEXT <= GRID->COUNT - 1) {
        GRID->SELECTED = NEXT;
      }
    }
    if (OLD != GRID->SELECTED) {
      s32 PLACE = GRID->SELECTED - GRID->SCROLL * ILLUST_IN_ROW;
      GRID->MOVE_TICKS = 4;
      GRID->FROM_X = GRID->CURSOR_X;
      GRID->FROM_Y = GRID->CURSOR_Y;
      GRID->TO_X = (PLACE % ILLUST_IN_ROW) * 160 + 69;
      GRID->TO_Y = (PLACE / ILLUST_IN_ROW) * 28 + 156;
      SFXPlay(ILLUST_ROOM_TEXT(0xEB4, "SFX_SYS_CURSOR_WINDOW_MOVE1"), 100);
    }
  }
}
#pragma pop

#pragma push
#pragma force_active on
#pragma opt_common_subs off
// shows the titles of a set
PORT_C_ENTRY void IllustRoomShowTitles(IllustRoomProc *PROC) {
  IllustGrid *GRID;
  IllustEntry *ENTRY;
  s32 ROWS;
  s32 PLACE;

  GRID = PROC->W.GRID;
  GRID->FLAGS = ILLUST_SHOWS_TITLE | ILLUST_SHOWS_HAND;
  GRID->HINTS[0] = 0;
  GRID->MENU.ACTIVE = 0;
  GRID->SHOW_GROUP = 1;
  GRID->SHOW_GRID = 1;
  SideArrowSetShown(GRID->UP, 0);
  SideArrowSetShown(GRID->DOWN, 0);
  strcpy(GRID->GROUP_TITLE, ILLUST_ROOM_TEXT(0xED0, "MIR_NAVI_SELECT2"));
  GRID->GROUP = GRID->MODE;
  switch (GRID->MODE) {
  case ILLUST_SET_CUBE:
    GRID->ENTRIES = ILLUST_ROOM_CUBE;
    break;
  case ILLUST_SET_GBA1:
    GRID->ENTRIES = ILLUST_ROOM_GBA1;
    break;
  case ILLUST_SET_GBA2:
    GRID->ENTRIES = ILLUST_ROOM_GBA2;
    break;
  case ILLUST_SET_GBA3:
    GRID->ENTRIES = ILLUST_ROOM_GBA3;
    break;
  }
  ENTRY = GRID->ENTRIES;
  GRID->COUNT = 0;
  while (ENTRY->LABEL != NULL) {
    ENTRY++;
    GRID->COUNT++;
  }
  // the frame is as high as the rows, up to eight of them
  ROWS = GRID->COUNT / ILLUST_IN_ROW;
  if (GRID->COUNT % ILLUST_IN_ROW > 0) {
    ROWS++;
  }
  GRID->GRID_HEIGHT = ROWS * 28 + 48;
  if (GRID->GRID_HEIGHT > 268) {
    GRID->GRID_HEIGHT = 268;
  }
  PLACE = GRID->SELECTED - GRID->SCROLL * ILLUST_IN_ROW;
  GRID->MOVE_TICKS = 0;
  GRID->CURSOR_X = (PLACE % ILLUST_IN_ROW) * 160 + 69;
  GRID->CURSOR_Y = (PLACE / ILLUST_IN_ROW) * 28 + 156;
  strcpy(GRID->HINTS, ILLUST_ROOM_TEXT(0xEE1, "#P038"));
  strcat(GRID->HINTS, MessageGet(ILLUST_ROOM_TEXT(0xE5F, "MIR_SELECT")));
  strcat(GRID->HINTS, ILLUST_ROOM_TEXT(0xEE7, "\201@#P027"));
  strcat(GRID->HINTS, MessageGet(ILLUST_ROOM_TEXT(0xEEF, "MIR_DECIDE")));
  strcat(GRID->HINTS, ILLUST_ROOM_TEXT(0xEFA, "\201@#P028"));
  strcat(GRID->HINTS, MessageGet(ILLUST_ROOM_TEXT(0xE79, "MIR_RETURN")));
  if (GRID->PREVIEW != 0) {
    if (GRID->PREVIEW != 0) {
      TexturesReleaseSlot(&GRID->PREVIEW);
      GRID->PREVIEW = NULL;
    }
  }
}
#pragma pop

#pragma push
#pragma force_active on
#pragma use_lmw_stmw on
static inline void move_marks(IllustGrid *GRID, s16 Y) {
  GRID->MOVE_TICKS = 4;
  GRID->FROM_X = GRID->CURSOR_X;
  GRID->FROM_Y = GRID->CURSOR_Y;
  GRID->TO_X = 64;
  GRID->TO_Y = Y;
}

// the player picks a set: a shows its titles (label 1), b leaves (label 4). the background changes with the set
PORT_C_ENTRY void IllustRoomSetInput(IllustRoomProc *PROC) {
  u32 REPEAT;
  s16 OLD;
  IllustGrid *GRID;
  IllustMenu *MENU;
  u32 TRIG;
  s16 ALPHA;

  GRID = PROC->W.GRID;
  OLD = GRID->MENU_CURSOR;
  MENU = &GRID->MENU;
  TRIG = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  REPEAT = PLAYER_PAD->trig;

  if (GRID->MODE != MENU->IDS[OLD]) {
    GRID->OLD_MODE = GRID->MODE;
    GRID->MODE = MENU->IDS[GRID->MENU_CURSOR];
    ALPHA = GRID->OLD_ALPHA;
    GRID->OLD_ALPHA = GRID->ALPHA;
    GRID->ALPHA = ALPHA;
  }
  if ((TRIG & PAD_KEY_A) && !FadeIsRunning()) {
    GRID->SELECTED = 0;
    GRID->SCROLL = 0;
    GRID->SCROLL_REST = 0.0f;
    SFXPlay(ILLUST_ROOM_TEXT(0xEA4, "SFX_SYS_SELECT1"), 100);
    ProcGoto(PROC_OF(PROC), 1);
    FadeStart(3, 180);
    return;
  }
  if ((TRIG & PAD_KEY_B) && !FadeIsRunning()) {
    SFXPlay(ILLUST_ROOM_TEXT(0xE2D, "SFX_SYS_CANCEL1"), 100);
    ProcGoto(PROC_OF(PROC), 4);
    return;
  }
  if (REPEAT & PAD_ANY_UP) {
    GRID->MENU_CURSOR--;
    if (GRID->MENU_CURSOR < 0) {
      GRID->MENU_CURSOR = 0;
    }
    move_marks(GRID, GRID->MENU_CURSOR * 48 + 120);
  }
  if (REPEAT & PAD_ANY_DOWN) {
    GRID->MENU_CURSOR++;
    if (GRID->MENU_CURSOR >= MENU->COUNT) {
      GRID->MENU_CURSOR = MENU->COUNT - 1;
    }
    move_marks(GRID, GRID->MENU_CURSOR * 48 + 120);
  }
  if (OLD != GRID->MENU_CURSOR) {
    SFXPlay(ILLUST_ROOM_TEXT(0xEB4, "SFX_SYS_CURSOR_WINDOW_MOVE1"), 100);
  }
}
#pragma pop

#pragma push
#pragma force_active on
// shows the sets that are open. the first of the older games only shows in japanese
PORT_C_ENTRY void IllustRoomShowSets(IllustRoomProc *PROC) {
  IllustGrid *GRID;
  IllustMenu *MENU;
  s32 COUNT;

  GRID = PROC->W.GRID;
  GRID->FLAGS = ILLUST_SHOWS_MARKS | ILLUST_SHOWS_TITLE | ILLUST_SHOWS_HAND;
  MENU = &GRID->MENU;
  GRID->SELECTED = 0;
  GRID->HINTS[0] = 0;
  MENU->ACTIVE = 1;
  GRID->SHOW_GROUP = 0;
  GRID->SHOW_GRID = 0;
  SideArrowSetShown(GRID->UP, 0);
  SideArrowSetShown(GRID->DOWN, 0);
  strcpy(GRID->GROUP_TITLE, ILLUST_ROOM_TEXT(0xF02, "MIR_NAVI_SELECT1"));
  COUNT = 0;
  MENU->IDS[COUNT++] = ILLUST_SET_CUBE;
  if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE && (SYSTEM_RECORD.FLAGS & SYSTEM_ART_BINDING_BLADE)) {
    MENU->IDS[COUNT++] = ILLUST_SET_GBA1;
  }
  if (SYSTEM_RECORD.FLAGS & SYSTEM_ART_BLAZING_SWORD) {
    MENU->IDS[COUNT++] = ILLUST_SET_GBA2;
  }
  if (SYSTEM_RECORD.FLAGS & SYSTEM_ART_SACRED_STONES) {
    MENU->IDS[COUNT++] = ILLUST_SET_GBA3;
  }
  MENU->COUNT = COUNT;
  GRID->OLD_MODE = GRID->MODE = MENU->IDS[GRID->MENU_CURSOR];
  GRID->MOVE_TICKS = 0;
  GRID->CURSOR_X = 64;
  GRID->CURSOR_Y = GRID->MENU_CURSOR * 48 + 120;
  strcpy(GRID->HINTS, ILLUST_ROOM_TEXT(0xE59, "#P035"));
  strcat(GRID->HINTS, MessageGet(ILLUST_ROOM_TEXT(0xE5F, "MIR_SELECT")));
  strcat(GRID->HINTS, ILLUST_ROOM_TEXT(0xEE7, "\201@#P027"));
  strcat(GRID->HINTS, MessageGet(ILLUST_ROOM_TEXT(0xEEF, "MIR_DECIDE")));
  strcat(GRID->HINTS, ILLUST_ROOM_TEXT(0xEFA, "\201@#P028"));
  strcat(GRID->HINTS, MessageGet(ILLUST_ROOM_TEXT(0xF13, "MIR_END")));
}
#pragma pop

#pragma push
#pragma cplusplus on
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"

#ifdef __MWERKS__
// a scroll bar with its destructor in the seventh place of the table
struct DrawnBar {
  u8 PAD[0x2C];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual ~DrawnBar();
};
#endif

static inline void release(ResFixHdr **SLOT) {
  if (*SLOT != NULL) {
    TexturesReleaseSlot(SLOT);
    *SLOT = 0;
  }
}

#pragma force_active on
// the room closes
extern "C" void IllustRoomClose(IllustRoomProc *PROC) {
  IllustGrid *GRID = PROC->W.GRID;
  if (GRID->PREVIEW != NULL) {
    release(&GRID->PREVIEW);
  }
  TexturesReleaseSlot(&GRID->PICTURES);
  BasesPicturesRelease();
  SideArrowDestroy(GRID->UP, 1);
  SideArrowDestroy(GRID->DOWN, 1);
#ifdef __MWERKS__
  delete (DrawnBar *)GRID->SCROLLBAR;
#else
  ListBarDestroy(GRID->SCROLLBAR, 1);
#endif
  ArenaFree((u8 *)GRID);
}
#pragma pop

#pragma push
#pragma force_active on
// waits for the pictures
PORT_C_ENTRY void IllustRoomLoad(Proc802B0BB8 *PROC) {
  char PATH[0x34];
  LanguagePath(PATH, ILLUST_ROOM_TEXT(0xF1B, "window/"), ILLUST_ROOM_TEXT(0xF23, "illustroom.tpl"));
  if ((CacheGetFlags(PATH) & CACHE_READY) && BasesPicturesAreReady() != 0) {
    BasesPicturesLoad();
    ProcWake(PROC);
  }
}

// makes the two arrows and the scroll bar
PORT_C_ENTRY void IllustRoomSetup(IllustRoomProc *PROC) {
  char PATH[0x40];
  IllustGrid *GRID;
  TutorialScrollBar *BAR;
  void *ARROW;

  LanguagePath(PATH, ILLUST_ROOM_TEXT(0xF1B, "window/"), ILLUST_ROOM_TEXT(0xF23, "illustroom.tpl"));
  GRID = PROC->W.GRID;
  GRID->PREVIEW = 0;
  GRID->FLAGS = 0;
  GRID->MENU_CURSOR = 0;
  GRID->SELECTED = 0;
  GRID->CURSOR_X = -100;
  GRID->CURSOR_Y = -100;
  GRID->HINTS[0] = 0;
  GRID->PREVIEW_PATH[0] = 0;
  GRID->OLD_ALPHA = 0;
  GRID->ALPHA = 0xFF;
  ARROW = __nw__FUl(sizeof(Arrow80057BE4));
  if (ARROW != NULL) {
    ARROW = SideArrowConstruct((Arrow80057BE4 *)ARROW, 8);
  }
  GRID->UP = (Arrow80057BE4 *)ARROW;
  SideArrowSetPlace(GRID->UP, 300, 24);
  SideArrowSetJumps(GRID->UP, 1);
  ARROW = __nw__FUl(sizeof(Arrow80057BE4));
  if (ARROW != NULL) {
    ARROW = SideArrowConstruct((Arrow80057BE4 *)ARROW, 4);
  }
  GRID->DOWN = (Arrow80057BE4 *)ARROW;
  SideArrowSetPlace(GRID->DOWN, 300, 400);
  SideArrowSetJumps(GRID->DOWN, 1);
  SideArrowSetShown(GRID->UP, 0);
  SideArrowSetShown(GRID->DOWN, 0);
  BAR = (TutorialScrollBar *)__nw__FUl(sizeof(TutorialScrollBar));
  if (BAR != NULL) {
    BAR = ListBarConstruct(BAR);
  }
  GRID->SCROLLBAR = BAR;
  ListBarSetArrows(GRID->SCROLLBAR, 1);
  SoundStopAll(0);
  GRID->MOVE_TICKS = 4;
  GRID->FROM_X = GRID->CURSOR_X;
  GRID->FROM_Y = GRID->CURSOR_Y;
  GRID->TO_X = -100;
  GRID->TO_Y = -100;
  TexturesLoadSlot(&GRID->PICTURES, PATH);
  BasesPicturesPreload();
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on

static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

// a picture of window/illustroom.tpl
static inline void draw_picture(IllustGrid *GRID, u16 PICTURE, f32 X, f32 Y, f32 U, f32 V, u8 ALPHA) {
  GXColor COLOR;
  ResFixA *SIZE;
  u16 WIDTH;
  u16 HEIGHT;
  COLOR = *TextColorGet(TEXT_WHITE);
  SIZE = PORT_PTR(ResFixA, TexturesGet(GRID->PICTURES, PICTURE)->a);
  WIDTH = SIZE->width;
  HEIGHT = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(GRID->PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, U, V);
  Gfx2DSetCorner2(X + (f32)WIDTH, Y + (f32)HEIGHT, U + (f32)WIDTH, V + (f32)HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the same with left and right changed
static inline void draw_mirrored(IllustGrid *GRID, u16 PICTURE, f32 X, f32 Y, f32 U, f32 V, u8 ALPHA) {
  GXColor COLOR;
  ResFixA *SIZE;
  u16 WIDTH;
  u16 HEIGHT;
  COLOR = *TextColorGet(TEXT_WHITE);
  SIZE = PORT_PTR(ResFixA, TexturesGet(GRID->PICTURES, PICTURE)->a);
  WIDTH = SIZE->width;
  HEIGHT = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(GRID->PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, U + (f32)WIDTH, V);
  Gfx2DSetCorner2(X + (f32)WIDTH, Y + (f32)HEIGHT, U, V + (f32)HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

static inline void get_set_name(u8 SET, char **NAME) {
  switch (SET) {
  case ILLUST_SET_CUBE:
    *NAME = MessageGet(ILLUST_ROOM_TEXT(0xF32, "MIR_CUBE"));
    break;
  case ILLUST_SET_GBA1:
    *NAME = MessageGet(ILLUST_ROOM_TEXT(0xF3B, "MIR_GBA1"));
    break;
  case ILLUST_SET_GBA2:
    *NAME = MessageGet(ILLUST_ROOM_TEXT(0xF44, "MIR_GBA2"));
    break;
  case ILLUST_SET_GBA3:
    *NAME = MessageGet(ILLUST_ROOM_TEXT(0xF4D, "MIR_GBA3"));
    break;
  default:
    *NAME = 0;
    break;
  }
}

// from -1 to 1 and back in two seconds
static inline f32 swing(f32 TIME) {
  TIME /= 2000.0f;
  return (f32)sin(3.14159203f * (2.0f * TIME));
}

#pragma push
#pragma opt_loop_invariants off
#pragma force_active on
// draws the illustration room
PORT_C_ENTRY void IllustRoomDraw(IllustRoomProc *PROC) {
  char *GROUP;
  char *NAME;
  s32 BACKGROUND;
  s32 PLATE_Y;
  s32 i;
  s32 j;
  IllustMenu *MENU;
  s32 PLATE;
  s32 OLD_BACKGROUND;
  s16 ROW_Y;
  s16 HEIGHT;
  IllustGrid *GRID;
  s16 SCROLL;
  s32 INDEX;
  IllustEntry *ENTRIES;
  s16 X;
  s16 Y;
  ResFixA *SIZE;
  u16 PREVIEW_WIDTH;
  u16 PREVIEW_HEIGHT;
  f32 SWING;
  s32 TICK;

  GRID = PROC->W.GRID;
  MENU = &GRID->MENU;
  if (GRID->MOVE_TICKS > 0) {
    GRID->MOVE_TICKS--;
    TICK = 4 - GRID->MOVE_TICKS;
    GRID->CURSOR_X = Ease(4, GRID->FROM_X, GRID->TO_X, TICK, 4.0f);
    GRID->CURSOR_Y = Ease(4, GRID->FROM_Y, GRID->TO_Y, TICK, 4.0f);
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  // the background of the set fades in over that of the last one
  switch (GRID->OLD_MODE) {
  case ILLUST_SET_CUBE:
    OLD_BACKGROUND = 5;
    break;
  case ILLUST_SET_GBA1:
    OLD_BACKGROUND = 6;
    break;
  case ILLUST_SET_GBA2:
    OLD_BACKGROUND = 7;
    break;
  case ILLUST_SET_GBA3:
    OLD_BACKGROUND = 8;
    break;
  }
  switch (GRID->MODE) {
  case ILLUST_SET_CUBE:
    BACKGROUND = 5;
    break;
  case ILLUST_SET_GBA1:
    BACKGROUND = 6;
    break;
  case ILLUST_SET_GBA2:
    BACKGROUND = 7;
    break;
  case ILLUST_SET_GBA3:
    BACKGROUND = 8;
    break;
  }
  GRID->OLD_ALPHA -= 0x10;
  if (GRID->OLD_ALPHA < 0) {
    GRID->OLD_ALPHA = 0;
  }
  GRID->ALPHA += 0x10;
  if (GRID->ALPHA > 0xFF) {
    GRID->ALPHA = 0xFF;
  }
  draw_picture(GRID, OLD_BACKGROUND, 0.0f, 0.0f, 0.0f, 0.0f, 0xFF);
  PORT_WIDE_ART("window/illustroom");
  move_depth(-0.5f);
  draw_picture(GRID, BACKGROUND, 0.0f, 0.0f, 0.0f, 0.0f, GRID->ALPHA);
  PORT_WIDE_ART("window/illustroom");
  move_depth(0.5f);
  move_depth(-1.0f);
  // the band with what to do, and the title of the room
  if (GRID->FLAGS & ILLUST_SHOWS_TITLE) {
    draw_picture(GRID, 2, 0.0f, 47.0f, 0.0f, 0.0f, 0xFF);
    draw_mirrored(GRID, 2, 304.0f, 47.0f, 0.0f, 0.0f, 0xFF);
    move_depth(-1.0f);
    Gfx2DStateBegin();
    Gfx2DStateTexture(NULL, 0x13);
    Gfx2DStateEnd();
    TextQueueStyled(180, 61, 2, 0, 0, MessageGet(GRID->GROUP_TITLE), 1.0f, 0.0f);
    move_depth(-1.0f);
    draw_picture(GRID, 0, 23.0f, 18.0f, 0.0f, 0.0f, 0xFF);
    move_depth(-1.0f);
    draw_picture(GRID, 1, 39.0f, 26.0f, 0.0f, 0.0f, 0xFF);
    move_depth(3.0f);
  }
  // a plate for each set, the one the cursor is on is brighter
  if (MENU->ACTIVE == 1) {
    PLATE = 0;
    i = 0;
    PLATE_Y = 120;
    for (; i < 4; i++) {
      get_set_name(MENU->IDS[i], &NAME);
      if (NAME != NULL) {
        ROW_Y = PLATE_Y;
        Gfx2DStateBegin();
        if (PLATE == GRID->MENU_CURSOR) {
          Gfx2DStateBrightness(0x80);
        } else {
          Gfx2DStateBrightness(0x40);
        }
        Gfx2DStateMoveDepth(-1.0f);
        Gfx2DStateEnd();
        draw_picture(GRID, 3, 64.0f, ROW_Y, 0.0f, 0.0f, 0xFF);
        move_depth(-1.0f);
        TextQueueStyled(176 - TextWidth(MessageGet(NAME), -1, 1.0f) / 2, ROW_Y + 7, 1, 1, 0, MessageGet(NAME), 1.0f, 0.0f);
        Gfx2DStateBegin();
        Gfx2DStateBrightness(0x80);
        Gfx2DStateMoveDepth(1.0f);
        Gfx2DStateEnd();
        PLATE_Y += 48;
        PLATE++;
      }
    }
  }
  if (GRID->SHOW_GROUP == 1) {
    move_depth(-2.0f);
    get_set_name(GRID->GROUP, &GROUP);
    if (GROUP != NULL) {
      move_depth(-3.0f);
      draw_picture(GRID, 3, 192.0f, 112.0f, 0.0f, 0.0f, 0xFF);
      move_depth(-1.0f);
      TextQueueStyled(304 - TextWidth(MessageGet(GROUP), -1, 1.0f) / 2, 119, 1, 1, 0, MessageGet(GROUP), 1.0f, 0.0f);
      move_depth(4.0f);
    }
  }
  // the titles, cut off at the edges of their frame while they scroll
  if (GRID->SHOW_GRID == 1) {
    if (lbl_80376690 == 0) {
      lbl_80376690 = 1;
    }
    HEIGHT = GRID->GRID_HEIGHT;
    ILLUST_ROOM_TITLES_RECT.x = 0;
    ILLUST_ROOM_TITLES_RECT.y = 156;
    ILLUST_ROOM_TITLES_RECT.w = 608;
    ILLUST_ROOM_TITLES_RECT.h = HEIGHT - 46;
    if (GRID->SCROLL_REST > 0.0f) {
      GRID->SCROLL_REST -= 0.25f;
      if (GRID->SCROLL_REST < 0.0f) {
        GRID->SCROLL_REST = 0.0f;
      }
    }
    if (GRID->SCROLL_REST < 0.0f) {
      GRID->SCROLL_REST += 0.25f;
      if (GRID->SCROLL_REST > 0.0f) {
        GRID->SCROLL_REST = 0.0f;
      }
    }
    IllustRoomFrameDraw(45, 132, 528, HEIGHT, 0xB3, 0x10);
    move_depth(-2.0f);
    // ten rows, one more on each side
    for (j = 0; j < 30; j++) {
      SCROLL = GRID->SCROLL;
      INDEX = j + (SCROLL - 1) * ILLUST_IN_ROW;
      if (INDEX >= 0 && INDEX < GRID->COUNT) {
        ENTRIES = GRID->ENTRIES;
        if (ENTRIES[INDEX].LABEL == NULL) {
          break;
        } else {
          X = (INDEX % ILLUST_IN_ROW) * 160 + 69;
          Y = 28.0f * GRID->SCROLL_REST + (f32)((INDEX / ILLUST_IN_ROW - SCROLL) * 28 + 156);
          Gfx2DStateBegin();
#ifdef __MWERKS__
          Gfx2DStateSetCall(IllustRoomClipTitles, &ILLUST_ROOM_TITLES_RECT);
#else
          port_gfx2d_state_action(port_gfx2d_801F8C4C, &ILLUST_ROOM_TITLES_RECT);
#endif
          Gfx2DStateEnd();
          BraceDraw(X, Y + 12, 130, 0xFF, 0x10);
          move_depth(-5.0f);
          Gfx2DStateBegin();
          Gfx2DStateTexture(NULL, 0x13);
          Gfx2DStateEnd();
          // six question marks for a person the player doesn't know yet
          if (GRID->MODE == ILLUST_SET_CUBE) {
            if (SystemHasPerson(&SYSTEM_RECORD, PersonGetByPID((const char *)ENTRIES[INDEX].LABEL)) == 1) {
              TextQueueStyled(X + 12, Y, 1, 1, 0, (const char *)PersonGetName(PersonGetByPID((const char *)ENTRIES[INDEX].LABEL)), 1.0f, 0.0f);
            } else {
              TextQueueStyled(X + 12, Y, 0, 1, 0, ILLUST_ROOM_TEXT(0xF56, "\201H\201H\201H\201H\201H\201H"), 1.0f, 0.0f);
            }
          } else {
            TextQueueStyled(X + 12, Y, 1, 1, 0, MessageGet((char *)ENTRIES[INDEX].LABEL), 1.0f, 0.0f);
          }
          move_depth(5.0f);
          Gfx2DStateBegin();
          Gfx2DStateClearCall();
          Gfx2DStateEnd();
        }
      }
    }
    move_depth(2.0f);
  }
  if (GRID->FLAGS & ILLUST_SHOWS_PICTURE) {
    SIZE = PORT_PTR(ResFixA, TexturesGet(GRID->PREVIEW, 0)->a);
    PREVIEW_WIDTH = SIZE->width;
    PREVIEW_HEIGHT = SIZE->height;
    Gfx2DStateBegin();
    Gfx2DStatePicture(GRID->PREVIEW, 0, 0x11);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(40.0f, 24.0f, 0.0f, 0.0f);
    Gfx2DSetCorner2(PREVIEW_WIDTH + 40, PREVIEW_HEIGHT + 24, PREVIEW_WIDTH, PREVIEW_HEIGHT);
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
  }
  if (GRID->FLAGS & ILLUST_SHOWS_HAND) {
    move_depth(-10.0f);
    if (GRID->FLAGS & ILLUST_SHOWS_MARKS) {
      SWING = 4.0f * swing((f32)(OSGetTime() / ((GAME_OS_BUS_CLOCK / 4) / 1000) % 2000));
      draw_picture(GRID, 4, GRID->CURSOR_X - 24, (f32)(GRID->CURSOR_Y + 1) + SWING, 0.0f, 0.0f, 0xFF);
      draw_mirrored(GRID, 4, GRID->CURSOR_X + 208, (f32)(GRID->CURSOR_Y + 1) + SWING, 0.0f, 0.0f, 0xFF);
    } else {
      DrawMovingHand(GRID->CURSOR_X, GRID->CURSOR_Y, 1);
      move_depth(5.0f);
      DrawMenuGlow(GRID->CURSOR_X + 64, GRID->CURSOR_Y + 14, 152, 0x18, 0x19, 0x4B, 1);
      move_depth(-5.0f);
    }
    move_depth(10.0f);
  }
  if (GRID->HINTS[0] != 0) {
    DrawHintLine((s8 *)GRID->HINTS, 0);
  }
  move_depth(1.0f);
  SideArrowDraw(GRID->UP);
  SideArrowDraw(GRID->DOWN);
  if (GRID->SHOW_GRID == 1) {
    if (illust_rows(GRID) > ILLUST_ROWS_SHOWN) {
      ListBarSetPlace(GRID->SCROLLBAR, 557, 152, 224);
      ListBarSetPosition(GRID->SCROLLBAR, GRID->SCROLL);
      ListBarSetTotal(GRID->SCROLLBAR, illust_rows(GRID));
      ListBarSetVisible(GRID->SCROLLBAR, ILLUST_ROWS_SHOWN);
      ListBarSetDepth(GRID->SCROLLBAR, 95.0f);
      ListBarDraw(GRID->SCROLLBAR);
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}
#pragma pop

#pragma force_active on
// the titles are only drawn inside their frame
void IllustRoomClipTitles(void *UNUSED, RectXYWH16 *RECT) {
  PORT_SCISSOR_2D(RECT->x, RECT->y, RECT->w, RECT->h);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_801F8C4C(void *ARGUMENT) {
  IllustRoomClipTitles(NULL, (RectXYWH16 *)ARGUMENT);
}
#endif
#pragma pop
