#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/event/rect_record.h"
#include "game/screen/sound_room_work.h"
#include "game/screen/sound_room_bar_vtbl.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gfx/texture_palette.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/port_os_clock.h"
#include "game/port_wide.h"
#include "game/gfx/scroll_bar.h"
#include "game/rect_xywh.h"
#include "game/sound/sound_slots.h"
#include "game/text/text_colors.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/unit_status.h"
#include "game/proto/menu_frames.h"
#include "game/proto/arena.h"
#include "game/proto/rect.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#pragma cplusplus on
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/Prim2D.h"
#pragma readonly_strings on
#pragma pool_strings on
#pragma force_active off

// the sound room of the extras (E_SoundTest): the list of the songs over a picture, which changes with every song

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "BGM_MAP00_ROOM";
  P[5] = "BGM_MAP00_CUT1_ROOM";
  P[6] = "BGM_MAP00_CUT3_ROOM";
  P[7] = "BGM_MAP00_CUT2_ROOM";
  P[8] = "BGM_MAP01_ROOM";
  P[9] = "BGM_MAP02_ROOM";
  P[10] = "BGM_MAP03_ROOM";
  P[11] = "BGM_MAP04_ROOM";
  P[12] = "BGM_MAP_WIN1_ROOM";
  P[13] = "BGM_MAP_EXT1_ROOM";
  P[14] = "BGM_BTL_PL01";
  P[15] = "BGM_BTL_PL02";
  P[16] = "BGM_BTL_CP01";
  P[17] = "BGM_BTL_CP02";
  P[18] = "BGM_BTL_BOSS1";
  P[19] = "BGM_BTL_BOSS2";
  P[20] = "BGM_BTL_DARK_KNIGHT1";
  P[21] = "BGM_BTL_LAST_BOSS1";
  P[22] = "BGM_BTL_CLASS_CHANGE1";
  P[23] = "BGM_EVT_KIKI1";
  P[24] = "BGM_EVT_DISTNY1";
  P[25] = "BGM_EVT_ADVANCE1";
  P[26] = "BGM_EVT_WIN_GOOD1";
  P[27] = "BGM_EVT_WIN_BAD1";
  P[28] = "BGM_EVT_HAPPY1";
  P[29] = "BGM_EVT_COMICAL1";
  P[30] = "BGM_EVT_ANGER1";
  P[31] = "BGM_EVT_SADNESS1";
  P[32] = "BGM_EVT_MEET1";
  P[33] = "BGM_EVT_MEET2";
  P[34] = "BGM_EVT_FOREST1";
  P[35] = "BGM_EVT_FOREST2";
  P[36] = "BGM_EVT_NORMAL1";
  P[37] = "BGM_EVT_IKE1";
  P[38] = "BGM_EVT_IKE2";
  P[39] = "BGM_EVT_IKE3";
  P[40] = "BGM_EVT_MIST1";
  P[41] = "BGM_EVT_CP_MSG2";
  P[42] = "BGM_EVT_ERINCIA1";
  P[43] = "BGM_EVT_ERINCIA2";
  P[44] = "BGM_EVT_SANAKI1";
  P[45] = "BGM_EVT_CAINEGHIS1";
  P[46] = "BGM_EVT_TIBARN1";
  P[47] = "BGM_EVT_NAESALA1";
  P[48] = "BGM_EVT_DHEGINHANSEA1";
  P[49] = "BGM_EVT_INA1";
  P[50] = "BGM_EVT_HERON1";
  P[51] = "BGM_EVT_DARK_KNIGHT1";
  P[52] = "BGM_EVT_DEIN1";
  P[53] = "BGM_EVT_ASHNARD1";
  P[54] = "BGM_EVT_ASHNARD2";
  P[55] = "BGM_PRO01";
  P[56] = "BGM_PRO02";
  P[57] = "BGM_PRO03";
  P[58] = "BGM_SELECT1";
  P[59] = "BGM_SELECT2";
  P[60] = "BGM_LEARN1";
  P[61] = "BGM_GAMEOVER1";
  P[62] = "BGM_DEAD1";
  P[63] = "BGM_DEAD2";
  P[64] = "BGM_ED_GRAND1";
  P[65] = "BGM_ED_STAFF1";
  P[66] = "BGM_ED_SONG1";
  P[67] = "BGM_ED_SCORE1";
  P[68] = "E_SoundTest";
  P[69] = "SoundRoom";
  P[70] = "";
  P[71] = "SFX_SYS_CANCEL1";
  P[72] = "window/";
  P[73] = "soundroom.tpl";
  P[74] = "soundroom.bin";
  P[75] = "#P035";
  P[76] = "MSR_SELECT";
  P[77] = " #P027";
  P[78] = "MSR_PLAY";
  P[79] = " #P028";
  P[80] = "MSR_END";
  P[81] = " #P02B";
  P[82] = "MSR_BACK";
  P[83] = "MSR_STOP";
}

#define SONGS 64
// the rows of the list
#define ROWS 7
#define ROW_HEIGHT 28

// no song, PLAYING
#define SILENCE -1

// window/soundroom.tpl
typedef enum SoundRoomPicture {
  PICTURE_TITLE_LEFT,
  PICTURE_TITLE,
  PICTURE_BAND,
  PICTURE_TRACK,
  PICTURE_HAND
} SoundRoomPicture;

extern "C" {
// the brown of the frame
extern const GXColor lbl_80379770;
extern char *SOUND_ROOM_SONGS[];
extern ProcWord SoundRoomScript[];
// set once the two rects below them are made, which does nothing
extern s8 lbl_80376538;
extern s8 lbl_80376544;

void ColoredFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, GXColor *COLOR, u16 FLAGS);
void BraceDraw(s16 X, s16 Y, s16 WIDTH, u8 ALPHA, u16 FLAGS);
void BasesPicturesPreload(void);
void BasesPicturesLoad(void);
void BasesPicturesRelease(void);
void *ModuleLoad(const char *FILE);
void ModuleRelease(void *MODULE);
#ifdef __MWERKS__
s32 BasesPicturesAreReady(void);
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *BLOCK);
void ListBarSetArrows(TutorialScrollBar *BAR, u8 ENABLED);
void ListBarDraw(TutorialScrollBar *BAR);
#else
u8 BasesPicturesAreReady(void);
#endif
#ifdef PORT_GAME_SDK
void *memset(void *BLOCK, s32 VALUE, u32 SIZE);
char *strcpy(char *TO, const char *FROM);
char *strcat(char *TO, const char *FROM);
s64 OSGetTime(void);
f64 sin(f64 ANGLE);
void GXSetScissor(u32 X, u32 Y, u32 WIDTH, u32 HEIGHT);
#endif
}

#ifdef __MWERKS__
// a TutorialScrollBar as its class, for delete
struct ScrollBarClass {
  u8 FIELDS[0x2C];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual ~ScrollBarClass();
};
#endif

#pragma use_lmw_stmw on
extern "C" {
void SoundRoomOpen(void *PARENT) {
  SoundRoomProc *PROC = (SoundRoomProc *)ProcStartBlocking(SoundRoomScript, (Proc802B0BB8 *)PARENT);
  PROC->W.STATE = (SoundRoomState *)ArenaAlloc(sizeof(SoundRoomState), "", 0);
}

// the end: takes the pictures away and frees everything
void SoundRoomEnd(SoundRoomProc *PROC) {
  SoundRoomState *STATE = PROC->W.STATE;
  if (STATE->PREVIOUS_SCENE != NULL && (void *)RectFind(STATE->PREVIOUS_SCENE) != NULL) {
    ProcEnd((Proc802B0BB8 *)RectFind(STATE->PREVIOUS_SCENE));
  }
  ProcEnd((Proc802B0BB8 *)RectFind(STATE->SCENE));
#ifdef __MWERKS__
  delete (ScrollBarClass *)STATE->SCROLLBAR;
#else
  port_scrollbar_delete(STATE->SCROLLBAR);
#endif
  TexturesReleaseSlot(&STATE->PALETTE);
  BasesPicturesRelease();
  ModuleRelease(STATE->MODULE);
  ArenaFree((u8 *)STATE);
}
}

static inline bool is_playing(Slot80339F08 *SLOT) {
  bool PLAYS = false;
  if ((SLOT->FLAGS & SLOT_USED) && SLOT->is_active()) {
    PLAYS = true;
  }
  return PLAYS;
}

// fades from the picture on the screen to that of INDEX
static inline void change_picture(SoundRoomState *STATE) {
  s32 i;
  T_80109490 *PICTURE;
  f32 Y, X;
  if (STATE->PREVIOUS_SCENE != NULL && (void *)RectFind(STATE->PREVIOUS_SCENE) != NULL) {
    ProcEnd((Proc802B0BB8 *)RectFind(STATE->PREVIOUS_SCENE));
  }
  STATE->PREVIOUS_SCENE = STATE->SCENE;
  i = STATE->INDEX;
  STATE->SCENE = PORT_BPTR(char, STATE->ENTRIES[i].NAME);
  PICTURE = (T_80109490 *)RectFind(STATE->PREVIOUS_SCENE);
  RectFadeOutDelete((u8 *)PICTURE, 64);
  PICTURE->W.Z = 0.0f;
  RectFadeIn((u8 *)RectOpen((sptr)STATE->SCENE, 0), 64);
  Y = PORT_RD16(s16, STATE->ENTRIES[i].Y);
  X = PORT_RD16(s16, STATE->ENTRIES[i].X);
  PICTURE = (T_80109490 *)RectFind(STATE->SCENE);
  PICTURE->W.X = X;
  PICTURE->W.Y = Y;
  PICTURE->W.Z = -700.0f;
}

extern "C" {
// a plays the song under the hand, b stops it or leaves, and x hides the list. without the list a and the directions go through the
// pictures, and b, x or start bring it back
void SoundRoomInput(SoundRoomProc *PROC) {
  s32 PRESSED;
  s32 REPEATED;
  SoundRoomState *STATE;
  s32 BEFORE;
  STATE = PROC->W.STATE;
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  REPEATED = PLAYER_PAD->trig;
  BEFORE = STATE->CURSOR;

  // the list slides by a row in four ticks
  if (STATE->SCROLL > 0.0f) {
    STATE->SCROLL -= 0.25f;
    if (STATE->SCROLL < 0.0f) {
      STATE->SCROLL = 0.0f;
    }
  }
  if (STATE->SCROLL < 0.0f) {
    STATE->SCROLL += 0.25f;
    if (STATE->SCROLL > 0.0f) {
      STATE->SCROLL = 0.0f;
    }
  }
  if (STATE->CURSOR_TICKS > 0) {
    s32 TICKS;
    STATE->CURSOR_TICKS--;
    TICKS = 4 - STATE->CURSOR_TICKS;
    STATE->CURSOR_X = Ease(4, STATE->FROM_X, STATE->TO_X, TICKS, 4.0f);
    STATE->CURSOR_Y = Ease(4, STATE->FROM_Y, STATE->TO_Y, TICKS, 4.0f);
  }
  // the plate with the song that plays comes out above the list
  STATE->TRACK_X = 120;
  if (STATE->PLAYING != SILENCE) {
    STATE->TRACK_Y -= 4;
    if (STATE->TRACK_Y < 110) {
      STATE->TRACK_Y = 110;
    }
    STATE->TRACK_ALPHA += 8;
    if (STATE->TRACK_ALPHA > 255) {
      STATE->TRACK_ALPHA = 255;
    }
  } else {
    STATE->TRACK_Y += 4;
    if (STATE->TRACK_Y > STATE->Y) {
      STATE->TRACK_Y = STATE->Y;
    }
    STATE->TRACK_ALPHA -= 16;
    if (STATE->TRACK_ALPHA < 0) {
      STATE->TRACK_ALPHA = 0;
    }
  }
  if (STATE->ALPHA > STATE->TARGET_ALPHA) {
    STATE->ALPHA -= 24;
    if (STATE->ALPHA < STATE->TARGET_ALPHA) {
      STATE->ALPHA = STATE->TARGET_ALPHA;
    }
  }
  if (STATE->ALPHA < STATE->TARGET_ALPHA) {
    STATE->ALPHA += 24;
    if (STATE->ALPHA > STATE->TARGET_ALPHA) {
      STATE->ALPHA = STATE->TARGET_ALPHA;
    }
  }
  // the last song has ten ticks to end
  if (STATE->PLAY_DELAY >= 0) {
    if (STATE->PLAY_DELAY == 0) {
      BGMPlayIn(0, SOUND_ROOM_SONGS[STATE->PLAYING], 100, 1);
    }
    STATE->PLAY_DELAY--;
  }

  if (STATE->TARGET_ALPHA != 0) {
    if (PRESSED & PAD_KEY_A) {
      if (STATE->PLAY_DELAY >= 0) {
        return;
      }
      STATE->INDEX++;
      if (STATE->INDEX > STATE->COUNT - 1) {
        STATE->INDEX = 0;
      }
      change_picture(STATE);
      if (BGMFind(SOUND_ROOM_SONGS[STATE->CURSOR]) == -1) {
        if (is_playing(BGM_SLOTS)) {
          SoundStop(BGM_SLOTS, 100);
        }
        STATE->PLAY_DELAY = 10;
        STATE->PLAYING = STATE->CURSOR;
        return;
      }
    }
    if (PRESSED & PAD_KEY_B) {
      SoundStopAll(250);
      if (STATE->PLAYING != SILENCE) {
        STATE->PLAY_DELAY = -1;
        STATE->PLAYING = SILENCE;
        return;
      }
      SFXPlay("SFX_SYS_CANCEL1", 100);
      ProcWake(PROC_OF(PROC));
      return;
    }
    if (PRESSED & PAD_KEY_X) {
      STATE->TARGET_ALPHA = 0;
      return;
    }
    if (REPEATED & PAD_ANY_UP) {
      STATE->CURSOR--;
      if (STATE->CURSOR < 0) {
        STATE->CURSOR = 0;
      }
      if (STATE->CURSOR - STATE->TOP <= 0 && STATE->TOP > 0) {
        STATE->TOP--;
        STATE->SCROLL = -1.0f;
      }
    }
    if (REPEATED & PAD_ANY_DOWN) {
      STATE->CURSOR++;
      if (STATE->CURSOR >= SONGS) {
        STATE->CURSOR = SONGS - 1;
      }
      if (STATE->CURSOR - STATE->TOP >= ROWS - 1 && STATE->TOP < SONGS - ROWS) {
        STATE->TOP++;
        STATE->SCROLL = 1.0f;
      }
    }
    if (BEFORE != STATE->CURSOR) {
      STATE->CURSOR_TICKS = 4;
      STATE->FROM_X = STATE->CURSOR_X;
      STATE->FROM_Y = STATE->CURSOR_Y;
      STATE->TO_X = STATE->X + 22;
      STATE->TO_Y = STATE->Y + 22 + (STATE->CURSOR - STATE->TOP) * ROW_HEIGHT;
    }
  } else {
    if ((PRESSED & PAD_KEY_A) || (PRESSED & PAD_ANY_RIGHT)) {
      STATE->INDEX++;
      if (STATE->INDEX > STATE->COUNT - 1) {
        STATE->INDEX = 0;
      }
      change_picture(STATE);
      return;
    }
    if (PRESSED & PAD_ANY_LEFT) {
      STATE->INDEX--;
      if (STATE->INDEX < 0) {
        STATE->INDEX = STATE->COUNT - 1;
      }
      change_picture(STATE);
      return;
    }
    if ((PRESSED & PAD_KEY_B) || (PRESSED & PAD_KEY_X) || (PRESSED & PAD_KEY_START)) {
      STATE->TARGET_ALPHA = 255;
    }
  }
}

// waits for the pictures
void SoundRoomWaitForPictures(Proc802B0BB8 *PROC) {
  char FILE[0x34];
  LanguagePath(FILE, "window/", "soundroom.tpl");
  if ((CacheGetFlags(FILE) & CACHE_READY) && BasesPicturesAreReady() != 0) {
    BasesPicturesLoad();
    ProcWake(PROC);
  }
}
}

static inline void init_list(SoundRoomState *STATE, const char *FILE, s16 WIDTH, s16 Y, s16 X, s16 HAND, s16 ALPHA, s16 TOP) {
  PORT_BE32(s32) *MODULE;

  STATE->ALPHA = ALPHA;
  STATE->TARGET_ALPHA = ALPHA;
  STATE->TOP = TOP;
  STATE->SCROLL = 0.0f;
  STATE->CURSOR_X = HAND;
  STATE->CURSOR_Y = HAND;
  STATE->X = X;
  STATE->Y = Y;
  STATE->WIDTH = WIDTH;
  STATE->HEIGHT = 240;
  STATE->TRACK_ALPHA = TOP;
  STATE->MODULE = ModuleLoad(FILE);
  // the file has the number of its pictures and then their names and places
  MODULE = (PORT_BE32(s32) *)STATE->MODULE;
  STATE->COUNT = PORT_RD32(s32, *MODULE);
  STATE->ENTRIES = (const SoundRoomEntry *)(MODULE + 1);
}

extern "C" {
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
// shows the first picture and makes the list
void SoundRoomBegin(SoundRoomProc *PROC) {
  char FILE[0x40];
  SoundRoomState *STATE;
  const SoundRoomEntry *ENTRY;
  f32 X;
  f32 Y;
  T_80109490 *PICTURE;
  TutorialScrollBar *BAR;
  s32 i;

  STATE = PROC->W.STATE;
  LanguagePath(FILE, "window/", "soundroom.tpl");
  memset(STATE->PAD14, 0xFFFF, 0xC);
  STATE->PLAY_DELAY = -1;
  STATE->CURSOR = 0;
  STATE->PLAYING = SILENCE;
  init_list(STATE, "soundroom.bin", 392, 152, 108, -100, 255, 0);
  STATE->INDEX = 0;
  i = STATE->INDEX * 8;
  RectOpen((sptr)PORT_BPTR(char, ((const SoundRoomEntry *)((const u8 *)STATE->ENTRIES + i))->NAME), PROC);
  STATE->SCENE = PORT_BPTR(char, ((const SoundRoomEntry *)((const u8 *)STATE->ENTRIES + i))->NAME);
  ENTRY = (const SoundRoomEntry *)((const u8 *)STATE->ENTRIES + i);
  Y = PORT_RD16(s16, ENTRY->Y);
  X = PORT_RD16(s16, ENTRY->X);
  PICTURE = (T_80109490 *)RectFind(STATE->SCENE);
  PICTURE->W.X = X;
  PICTURE->W.Y = Y;
  PICTURE->W.Z = -700.0f;
  STATE->PREVIOUS_SCENE = 0;
  SoundStopAll(0);

  BAR = (TutorialScrollBar *)__nw__FUl(sizeof(TutorialScrollBar));
  if (BAR != NULL) {
    ListBarConstruct(BAR);
    BAR->VT = &SOUND_ROOM_BAR_TABLE;
  }
  STATE->SCROLLBAR = BAR;
  ListBarSetTotal(STATE->SCROLLBAR, SONGS);
  ListBarSetVisible(STATE->SCROLLBAR, ROWS);
  ListBarSetArrows(STATE->SCROLLBAR, 1);

  // the lines at the bottom of the screen, for silence and while a song plays
  strcpy(STATE->PLAY_HELP, "#P035");
  strcat(STATE->PLAY_HELP, MessageGet("MSR_SELECT"));
  strcat(STATE->PLAY_HELP, " #P027");
  strcat(STATE->PLAY_HELP, MessageGet("MSR_PLAY"));
  strcat(STATE->PLAY_HELP, " #P028");
  strcat(STATE->PLAY_HELP, MessageGet("MSR_END"));
  strcat(STATE->PLAY_HELP, " #P02B");
  strcat(STATE->PLAY_HELP, MessageGet("MSR_BACK"));
  strcpy(STATE->STOP_HELP, "#P035");
  strcat(STATE->STOP_HELP, MessageGet("MSR_SELECT"));
  strcat(STATE->STOP_HELP, " #P027");
  strcat(STATE->STOP_HELP, MessageGet("MSR_PLAY"));
  strcat(STATE->STOP_HELP, " #P028");
  strcat(STATE->STOP_HELP, MessageGet("MSR_STOP"));
  strcat(STATE->STOP_HELP, " #P02B");
  strcat(STATE->STOP_HELP, MessageGet("MSR_BACK"));

  TexturesLoadSlot(&STATE->PALETTE, FILE);
  BasesPicturesPreload();
  STATE->CURSOR_TICKS = 4;
  STATE->FROM_X = STATE->CURSOR_X;
  STATE->FROM_Y = STATE->CURSOR_Y;
  STATE->TO_X = STATE->X + 22;
  {
    s32 LIST_Y = STATE->Y;
    i = (STATE->CURSOR - STATE->TOP) * ROW_HEIGHT;
    i += LIST_Y + 22;
    STATE->TO_Y = i;
  }
  STATE->CURSOR_TICKS = 0;
  STATE->CURSOR_X = STATE->TO_X;
  STATE->CURSOR_Y = STATE->TO_Y;
}
#pragma pop

void SoundRoomDraw(SoundRoomProc *PROC);
s32 SoundRoomBarFrameTop(void);
s32 SoundRoomBarFrameMiddle(void);
s32 SoundRoomBarFrameBottom(void);
TutorialScrollBar *SoundRoomBarDestroy(TutorialScrollBar *BAR, s16 FLAGS);

PORT_SECTION(".data") char *SOUND_ROOM_SONGS[SONGS] = {
  "BGM_MAP00_ROOM",
  "BGM_MAP00_CUT1_ROOM",
  "BGM_MAP00_CUT3_ROOM",
  "BGM_MAP00_CUT2_ROOM",
  "BGM_MAP01_ROOM",
  "BGM_MAP02_ROOM",
  "BGM_MAP03_ROOM",
  "BGM_MAP04_ROOM",
  "BGM_MAP_WIN1_ROOM",
  "BGM_MAP_EXT1_ROOM",
  "BGM_BTL_PL01",
  "BGM_BTL_PL02",
  "BGM_BTL_CP01",
  "BGM_BTL_CP02",
  "BGM_BTL_BOSS1",
  "BGM_BTL_BOSS2",
  "BGM_BTL_DARK_KNIGHT1",
  "BGM_BTL_LAST_BOSS1",
  "BGM_BTL_CLASS_CHANGE1",
  "BGM_EVT_KIKI1",
  "BGM_EVT_DISTNY1",
  "BGM_EVT_ADVANCE1",
  "BGM_EVT_WIN_GOOD1",
  "BGM_EVT_WIN_BAD1",
  "BGM_EVT_HAPPY1",
  "BGM_EVT_COMICAL1",
  "BGM_EVT_ANGER1",
  "BGM_EVT_SADNESS1",
  "BGM_EVT_MEET1",
  "BGM_EVT_MEET2",
  "BGM_EVT_FOREST1",
  "BGM_EVT_FOREST2",
  "BGM_EVT_NORMAL1",
  "BGM_EVT_IKE1",
  "BGM_EVT_IKE2",
  "BGM_EVT_IKE3",
  "BGM_EVT_MIST1",
  "BGM_EVT_CP_MSG2",
  "BGM_EVT_ERINCIA1",
  "BGM_EVT_ERINCIA2",
  "BGM_EVT_SANAKI1",
  "BGM_EVT_CAINEGHIS1",
  "BGM_EVT_TIBARN1",
  "BGM_EVT_NAESALA1",
  "BGM_EVT_DHEGINHANSEA1",
  "BGM_EVT_INA1",
  "BGM_EVT_HERON1",
  "BGM_EVT_DARK_KNIGHT1",
  "BGM_EVT_DEIN1",
  "BGM_EVT_ASHNARD1",
  "BGM_EVT_ASHNARD2",
  "BGM_PRO01",
  "BGM_PRO02",
  "BGM_PRO03",
  "BGM_SELECT1",
  "BGM_SELECT2",
  "BGM_LEARN1",
  "BGM_GAMEOVER1",
  "BGM_DEAD1",
  "BGM_DEAD2",
  "BGM_ED_GRAND1",
  "BGM_ED_STAFF1",
  "BGM_ED_SONG1",
  "BGM_ED_SCORE1",
};

PORT_SECTION(".data") ProcWord SoundRoomScript[27] = {
  0x00002003, (ProcWord)"E_SoundTest",
  0x00003105, (ProcWord)"SoundRoom", 0x00600000,
  0x0000100A,
  0x00032102, 0x00000064,
  0x00001104,
  0x0000200F, (ProcWord)&SoundRoomBegin,
  0x0000201A, (ProcWord)&SoundRoomWaitForPictures,
  0x00002005, (ProcWord)&SoundRoomDraw,
  0x00022102, 0x000000FA,
  0x0000201A, (ProcWord)&SoundRoomInput,
  0x00001104,
  0x00032102, 0x000000FA,
  0x00001104,
  0x0000200F, (ProcWord)&SoundRoomEnd,
  0x00001106,
  0x00000000,
};

PORT_SECTION(".data") const ScrollBarTable SOUND_ROOM_BAR_TABLE = {
  {NULL, NULL},
  {SoundRoomBarFrameTop, SoundRoomBarFrameMiddle, SoundRoomBarFrameBottom, ListBarSliderTop, ListBarSliderMiddle, ListBarSliderBottom},
  SoundRoomBarDestroy
};
}

static inline void set_rect(RectXYWH16 *RECT, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT) {
  RECT->x = X;
  RECT->y = Y;
  RECT->w = WIDTH;
  RECT->h = HEIGHT;
}

static inline void move_depth(f32 DEPTH) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(DEPTH);
  Gfx2DStateEnd();
}

static inline void set_text_state(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
}

static inline void unclip(void) {
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}

// draws a picture, with the corner U, V of it at X, Y. MIRRORED turns left and right round
static inline void draw_picture(SoundRoomState *STATE, s32 PICTURE, f32 X, f32 Y, f32 U, f32 V, s32 MIRRORED) {
  GXColor COLOR;
  ResFixA *IMAGE;
  u16 WIDTH;
  u16 HEIGHT;
  COLOR = *TextColorGet(TEXT_WHITE);
  IMAGE = PORT_PTR(ResFixA, TexturesGet(STATE->PALETTE, PICTURE)->a);
  WIDTH = IMAGE->width;
  HEIGHT = IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(STATE->PALETTE, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  if (MIRRORED) {
    Gfx2DSetCorner1(X, Y, U + WIDTH, V);
    Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U, V + HEIGHT);
  } else {
    Gfx2DSetCorner1(X, Y, U, V);
    Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U + WIDTH, V + HEIGHT);
  }
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the number of a song and its name. its message has the name of its file
static inline void draw_song(s16 X, s16 Y, s32 SONG, char *NAME) {
  TextQueueStyled(X, Y, TEXT_WHITE, 1, 0, "%02d", 1.0f, 0.0f, SONG + 1);
  TextQueueStyled(X + 36, Y, TEXT_WHITE, 1, 0, MessageGet(NAME), 1.0f, 0.0f);
}

extern "C" {
void SoundRoomClip(void *UNUSED, RectXYWH16 *RECT);
}

static inline void clip_to(RectXYWH16 *RECT) {
  Gfx2DStateBegin();
#ifdef __MWERKS__
  Gfx2DStateSetCall((Gfx2DStateCall)SoundRoomClip, RECT);
#else
  port_gfx2d_state_action(port_gfx2d_801C73B0, RECT);
#endif
  Gfx2DStateEnd();
}

extern "C" {
#pragma push
#pragma opt_lifetimes off
void SoundRoomDraw(SoundRoomProc *PROC) {
  SoundRoomState *STATE;
  char NAME[0x60];
  s32 i;
  s16 ROW_X;
  s16 ROW_Y;
  s32 SONG;
  s16 X;
  s16 Y;
  GXColor FRAME_COLOR;
  f32 HAND_X;
  f32 HAND_Y;
  f32 PHASE;
  f32 SINE;

  STATE = PROC->W.STATE;
  if (lbl_80376538 == 0) {
    lbl_80376538 = 1;
  }
  if (lbl_80376544 == 0) {
    lbl_80376544 = 1;
  }

  // the band with "select a song", its right half is the mirrored left one, and the title over it
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateAlpha(STATE->ALPHA);
  Gfx2DStateEnd();
  draw_picture(STATE, PICTURE_BAND, 0.0f, 47.0f, 0.0f, 0.0f, 0);
  draw_picture(STATE, PICTURE_BAND, 304.0f, 47.0f, 0.0f, 0.0f, 1);
  move_depth(-1.0f);
  set_text_state();
  TextQueueStyled(180, 61, TEXT_BLACK, 0, 0, MessageGet("MSR_NAVI_SELECT"), 1.0f, 0.0f);
  move_depth(-1.0f);
  draw_picture(STATE, PICTURE_TITLE_LEFT, 23.0f, 18.0f, 0.0f, 0.0f, 0);
  move_depth(-1.0f);
  draw_picture(STATE, PICTURE_TITLE, 39.0f, 26.0f, 0.0f, 0.0f, 0);
  move_depth(3.0f);

  // the song that plays, on a plate that comes out behind the list
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-2.0f);
  Gfx2DStateAlpha(STATE->ALPHA * STATE->TRACK_ALPHA / 255);
  Gfx2DStateEnd();
  set_rect(&lbl_8037653C, STATE->TRACK_X, STATE->TRACK_Y, 368, STATE->Y - STATE->TRACK_Y);
  clip_to(&lbl_8037653C);
  draw_picture(STATE, PICTURE_TRACK, STATE->TRACK_X, STATE->TRACK_Y, 0.0f, 0.0f, 0);
  draw_picture(STATE, PICTURE_TRACK, STATE->TRACK_X + 184, STATE->TRACK_Y, 0.0f, 0.0f, 1);
  if (STATE->PLAYING != SILENCE) {
    move_depth(-1.0f);
    strcpy(NAME, "MSR_");
    strcat(NAME, SOUND_ROOM_SONGS[STATE->PLAYING]);
    set_text_state();
    X = STATE->TRACK_X + 22;
    Y = STATE->TRACK_Y + 4;
    draw_song(X, Y, STATE->PLAYING, NAME);
    move_depth(1.0f);
  }
  unclip();

  // the list, with a row more above and below for the slide
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(2.0f);
  Gfx2DStateAlpha(STATE->ALPHA);
  Gfx2DStateEnd();
  FRAME_COLOR = lbl_80379770;
  ColoredFrameDraw(STATE->X, STATE->Y, STATE->WIDTH, STATE->HEIGHT, &FRAME_COLOR, 0x10);
  move_depth(-2.0f);
  set_rect(&lbl_80376548, STATE->X + 8, STATE->Y + 22, STATE->WIDTH - 40, STATE->HEIGHT - 44);
  clip_to(&lbl_80376548);
  set_text_state();
  for (i = 0; i < ROWS + 2; i++) {
    SONG = i - 1;
    SONG = STATE->TOP + SONG;
    if (SONG >= 0 && SONG < SONGS) {
      strcpy(NAME, "MSR_");
      strcat(NAME, SOUND_ROOM_SONGS[SONG]);
      ROW_X = STATE->X + 28;
      ROW_Y = 28.0f * STATE->SCROLL + (STATE->Y + 22 + (i - 1) * ROW_HEIGHT);
      draw_song(ROW_X, ROW_Y, SONG, NAME);
      move_depth(1.0f);
      BraceDraw(ROW_X - 8, ROW_Y + 12, 340, 75, 0x10);
      move_depth(-1.0f);
    }
  }
  unclip();
  move_depth(2.0f);
  move_depth(-1.0f);
  DrawMenuGlow(STATE->CURSOR_X + 168, STATE->CURSOR_Y + 14, 356, 23, 25, 100, 1);
  move_depth(-4.0f);

  // the hand goes up and down in two seconds
  PHASE = (f32)(OSGetTime() / (GAME_OS_BUS_CLOCK / 4 / 1000) % 2000) / 2000.0f;
  SINE = (f32)sin(3.141592f * (2.0f * PHASE));
  HAND_Y = (f32)(STATE->CURSOR_Y - 8) + (f32)(4.0f * (f32)SINE);
  HAND_X = STATE->CURSOR_X - 36;
  draw_picture(STATE, PICTURE_HAND, HAND_X, HAND_Y, 0.0f, 0.0f, 0);
  move_depth(5.0f);
  if (STATE->PLAYING == SILENCE) {
    DrawHintLine((u8 *)STATE->PLAY_HELP, 0);
  } else {
    DrawHintLine((u8 *)STATE->STOP_HELP, 0);
  }
  ListBarSetPlace(STATE->SCROLLBAR, STATE->X + 370, STATE->Y + 16, 208);
  ListBarSetPosition(STATE->SCROLLBAR, STATE->TOP);
  ListBarDraw(STATE->SCROLLBAR);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}
#pragma pop

// clips the drawing queue to a rect
void SoundRoomClip(void *UNUSED, RectXYWH16 *RECT) {
  PORT_SCISSOR_2D(RECT->x, RECT->y, RECT->w, RECT->h);
}

#ifndef __MWERKS__
void port_gfx2d_801C73B0(void *ARGUMENT) {
  SoundRoomClip(NULL, (RectXYWH16 *)ARGUMENT);
}
#endif

// the destructor of the scroll bar, and its pictures
TutorialScrollBar *SoundRoomBarDestroy(TutorialScrollBar *BAR, s16 FLAGS) {
  if (BAR != NULL) {
    BAR->VT = &SOUND_ROOM_BAR_TABLE;
    ListBarDestroy(BAR, 0);
    if (FLAGS > 0) {
      __dl__FPv(BAR);
    }
  }
  return BAR;
}

s32 SoundRoomBarFrameTop(void) {
  return 3;
}

s32 SoundRoomBarFrameMiddle(void) {
  return 4;
}

s32 SoundRoomBarFrameBottom(void) {
  return 5;
}
}
