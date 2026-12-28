#include "m2c/m2c_prelude.h"
#include "game/gxcolor.h"
#include "game/port_wide.h"
#include "game/system/proc_commands.h"
#include "game/battle/battle_scene_entry_name.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/vec3.h"
#include "game/save/system_record.h"
#include "game/map/mu_effect_work.h"
#include "game/battle/no_damage_icon_work.h"
#include "game/battle/miss_icon_work.h"
#include "game/battle/damage_icon_work.h"
#include "game/battle/on_bt_window_work.h"
#include "game/battle/on_bt_gain_work.h"
#include "game/system/proc_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/mu_effect.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/sound_manager.h"
#include "game/proto/map_battle_windows.h"

// what a fight on the map shows over it: the windows with the hp of the two units (E_OnBtWindow), the damage as a number and the words
// for no damage and a miss. a unit is meant by its entry in the battle scene, whose SHOWN_HP is the hp that shows and MAX_HP the most it has

#ifdef PORT_GAME_SDK
f64 sin(f64);
f64 cos(f64);
#endif
PORT_C_BEGIN
// the name, the faction, and the place on the screen of the unit in an entry
char *FighterGetName(BattleSceneEntry *ENTRY);
#ifdef __MWERKS__
s32 FighterGetFaction(BattleSceneEntry *ENTRY);
#else
u8 FighterGetFaction(BattleSceneEntry *ENTRY);
#endif
Vec FighterGetScreenPlace(BattleSceneEntry *ENTRY);
PORT_C_END

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings before those of this file, in the original's order. the function itself is stripped
static void tu_pool_lbl_80282288(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "\223\372\226{\214\352";
  P[29] = "English";
  P[30] = "German";
  P[31] = "French";
  P[32] = "Spanish";
  P[33] = "Italian";
  P[34] = "Dutch";
  P[35] = "";
  P[36] = "D_";
  P[37] = "F_";
  P[38] = "S_";
  P[39] = "I_";
  P[40] = "_D";
  P[41] = "_F";
  P[42] = "_S";
  P[43] = "_I";
}
#pragma force_active on

void OnBtGainUpdate(OnBtGainProc *PROC);
void OnBtGainKill(OnBtGainProc *PROC);
void OnBtWindowFadeOut(OnBtWindowProc *PROC);
void OnBtWindowFadeIn(OnBtWindowProc *PROC);
void OnBtWindowKill(OnBtWindowProc *PROC);
void OnBtWindowSetUp(OnBtWindowProc *PROC, void *FIRST, void *SECOND, s32 MODE);
void OnBtWinUpdate(OnBtWinProc *PROC);
void OnBtWinDraw(OnBtWinProc *PROC);
void OnBtWinDrawBar(void *PICTURES, s32 ALPHA, s32 BRIGHTNESS, s32 HP, s32 MAX_HP, u8 GLOWS, f32 X, f32 Y);
void DamageIconFadeOut(DamageIconProc *PROC);
void DamageIconShow(DamageIconProc *PROC);
void DamageIconKill(DamageIconProc *PROC);
void DamageIconInit(DamageIconProc *PROC);
void DamageIconDraw(DamageIconProc *PROC);
void MissIconFadeOut(OnBtIconRightProc *PROC);
void MissIconSlide(OnBtIconRightProc *PROC);
void MissIconKill(OnBtIconRightProc *PROC);
void MissIconInit(OnBtIconRightProc *PROC);
void MissIconDraw(OnBtIconRightProc *PROC);
void NoDamageIconFadeOut(OnBtIconLeftProc *PROC);
void NoDamageIconHop(OnBtIconLeftProc *PROC);
void NoDamageIconKill(OnBtIconLeftProc *PROC);
void NoDamageIconInit(OnBtIconLeftProc *PROC);
void NoDamageIconDraw(OnBtIconLeftProc *PROC);

// the words "no damage": they hop, stay for 20 ticks and fade away
PORT_SECTION(".data") ProcWord NO_DAMAGE_ICON_SCRIPT[11] = {
  0x0000100A,
  0x00002004, (ProcWord)&NoDamageIconKill,
  0x0000200F, (ProcWord)&NoDamageIconInit,
  0x0000201A, (ProcWord)&NoDamageIconHop,
  0x0014100A,
  0x0000201A, (ProcWord)&NoDamageIconFadeOut,
  0x00000000
};

// the word "miss", which slides in from the left
PORT_SECTION(".data") ProcWord MISS_ICON_SCRIPT[11] = {
  0x0000100A,
  0x00002004, (ProcWord)&MissIconKill,
  0x0000200F, (ProcWord)&MissIconInit,
  0x0000201A, (ProcWord)&MissIconSlide,
  0x0014100A,
  0x0000201A, (ProcWord)&MissIconFadeOut,
  0x00000000
};

PORT_SECTION(".data") ProcWord DAMAGE_ICON_SCRIPT[12] = {
  0x00002003, (ProcWord)"E_DamageIcon",
  0x0000100A,
  0x00002004, (ProcWord)&DamageIconKill,
  0x0000200F, (ProcWord)&DamageIconInit,
  0x0000201A, (ProcWord)&DamageIconShow,
  0x0000201A, (ProcWord)&DamageIconFadeOut,
  0x00000000
};

PORT_SECTION(".data") ProcWord ON_BT_WIN_SCRIPT[6] = {
  0x00002003, (ProcWord)"E_OnBtWinProc",
  0x0000100A,
  0x0000201A, (ProcWord)&OnBtWinUpdate,
  0x00000000
};

PORT_SECTION(".data") ProcWord ON_BT_WINDOW_SCRIPT[12] = {
  0x00002003, (ProcWord)"E_OnBtWindow",
  0x00002004, (ProcWord)&OnBtWindowKill,
  0x0000100A,
  0x0000201A, (ProcWord)&OnBtWindowFadeIn,
  0x0000100B,
  0x00001001,
  0x0000201A, (ProcWord)&OnBtWindowFadeOut,
  0x00000000
};

PORT_SECTION(".data") ProcWord ON_BT_GAIN_SCRIPT[10] = {
  0x00002003, (ProcWord)"E_OnBtGain",
  0x00002004, (ProcWord)&OnBtGainKill,
  0x0000100A,
  0x0000201A, (ProcWord)&OnBtGainUpdate,
  0x00631001,
  0x00000000,
  0x00000000
};

#pragma force_active off
static void tu_pool_lbl_80282288_14D(const char **P) {
  P[0] = "E_OnBtString";
}
#pragma force_active on

// the pictures of window/onbt.cms. the first four are the window for each faction
enum {
  ONBT_NAME = 4,
  ONBT_BAR,
  ONBT_BAR_LOW,
  ONBT_HP_DIGITS,
  ONBT_DAMAGE_DIGITS,
  ONBT_NO_DAMAGE,
  ONBT_MISS
};
#define WINDOW_WIDTH 272.0f
#define WINDOW_HEIGHT 80.0f
// the points in a row of the bar
#define BAR_POINTS 40

static inline OnBtWinProc *find_window(OnBtWindowProc *PROC, void *ENTRY) {
  s32 i;
  for (i = 0; i < 2; i++) {
    if (PROC->W.TARGETS[i] == ENTRY && PROC->W.WINDOWS[i] != NULL) {
      return PROC->W.WINDOWS[i];
    }
  }
  return NULL;
}

// lets the window of a unit flash, with an effect over it
void OnBtWindowFlash(void *ENTRY, sptr EFFECT_NAME, void *PARENT) {
  OnBtWindowProc *PROC;
  OnBtWinProc *WINDOW;
  void *EFFECT;
  f32 X;
  f32 Y;

  PROC = PROC_VIEW_OF(OnBtWindowProc, ProcFind(ON_BT_WINDOW_SCRIPT));
  if (PROC == NULL) {
    return;
  }
  WINDOW = find_window(PROC, ENTRY);
  if (WINDOW == NULL) {
    return;
  }
  WINDOW->W.FLASH_LENGTH = 30;
  WINDOW->W.FLASH_TICK = 0;
  X = 36.0f + WINDOW->W.X;
  Y = 32.0f + WINDOW->W.Y;
  EFFECT = MuEffectStartFlat((void *)EFFECT_NAME, (sptr)PARENT);
  MuEffectSetPosition(EFFECT, X, Y, 200.0f);
  ((MuEffectProc *)EFFECT)->W.DATA->SCALE = 0.05f;
  ((MuEffectProc *)EFFECT)->W.DATA->ROT[0] = -90.0f;
}

s32 OnBtGainIsRunning(void) {
  return ProcFind(ON_BT_GAIN_SCRIPT) != 0;
}

void OnBtGainEndSame(Proc802B0BB8 *PROCESS, sptr ENTRY);

// the hp in a window go up or down by CHANGE. healing takes four ticks for a point
void OnBtGainOpen(Rec8017FB4C *ENTRY, s32 CHANGE, void *PARENT) {
  OnBtGainProc *PROC;

  if (ENTRY != NULL) {
    ProcForEachOfScript2(ON_BT_GAIN_SCRIPT, OnBtGainEndSame, (sptr)ENTRY);
    PROC = PROC_VIEW_OF(OnBtGainProc, ProcStart(ON_BT_GAIN_SCRIPT, PARENT));
    PROC->W.TARGET = ENTRY;
    PROC->W.FROM = PROC->W.TARGET->SHOWN_HP;
    PROC->W.TO = CHANGE + PROC->W.TARGET->SHOWN_HP;
    PROC->W.TIMER = 0;
    PROC->W.DURATION = CHANGE;
    if (PROC->W.DURATION > 0) {
      PROC->W.DURATION *= 4;
    }
    if (PROC->W.DURATION == 0) {
      ProcGoto(PROC_OF(PROC), 99);
    }
    if (PROC->W.DURATION < 0) {
      PROC->W.DURATION *= -1;
    }
  }
}

// ends the change before it for the same unit
void OnBtGainEndSame(Proc802B0BB8 *PROCESS, sptr ENTRY) {
  if (PROC_VIEW_OF(OnBtGainProc, PROCESS)->W.TARGET == (Rec8017FB4C *)ENTRY) {
    ProcEnd(PROCESS);
  }
}

void OnBtGainUpdate(OnBtGainProc *PROC) {
  PROC->W.TIMER++;
  PROC->W.TARGET->SHOWN_HP = EaseStraight(PROC->W.FROM, PROC->W.TO, PROC->W.DURATION, PROC->W.TIMER);
  if (PROC->W.TO > PROC->W.FROM && (PROC->W.TIMER & 1)) {
    SFXPlay("SFX_SYS_HP_RECOVER1", 100);
  }
  if (PROC->W.TIMER >= PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}

void OnBtGainKill(OnBtGainProc *PROC) {
  PROC->W.TARGET->SHOWN_HP = PROC->W.TO;
}

// lets both windows bounce. nothing of it shows, OnBtWinDraw doesn't use what it works out
#pragma push
#pragma opt_propagation off
void OnBtWindowBounce(void) {
  OnBtWindowProc *PROC;
  OnBtWinProc **WINDOWS;
  s32 i;
  u8 START;

  PROC = PROC_VIEW_OF(OnBtWindowProc, ProcFind(ON_BT_WINDOW_SCRIPT));
  if (PROC != NULL) {
    START = 0;
    WINDOWS = PROC->W.WINDOWS;
    for (i = 0; i < 2; i++, WINDOWS++) {
      OnBtWinProc *WINDOW = *WINDOWS;
      if (WINDOW != NULL) {
        WINDOW->W.F43 = 2;
        WINDOW->W.BOUNCE_LENGTH = 15;
        WINDOW->W.BOUNCE_TICK = START;
      }
    }
  }
}
#pragma pop

s32 OnBtWindowIsOpen(void) {
  return ProcFind(ON_BT_WINDOW_SCRIPT) != 0;
}

// fades the windows out
void OnBtWindowClose(void) {
  Proc802B0BB8 *PROCESS = ProcFind(ON_BT_WINDOW_SCRIPT);
  if (PROCESS != NULL) {
    ProcGoto(PROCESS, 0);
  }
}

// opens the windows for one unit or two. MODE is an OnBtPlace
void OnBtWindowOpen(sptr FIRST, sptr SECOND, void *PARENT, s32 MODE) {
  OnBtWindowSetUp(PROC_VIEW_OF(OnBtWindowProc, ProcStart(ON_BT_WINDOW_SCRIPT, (Proc802B0BB8 *)PARENT)), (void *)FIRST, (void *)SECOND, MODE);
}

static inline void set_window_alpha(OnBtWindowProc *PROC, s8 ALPHA) {
  if (PROC->W.WINDOWS[0] != NULL) {
    PROC->W.WINDOWS[0]->W.ALPHA = ALPHA;
  }
  if (PROC->W.WINDOWS[1] != NULL) {
    PROC->W.WINDOWS[1]->W.ALPHA = ALPHA;
  }
}

void OnBtWindowFadeOut(OnBtWindowProc *PROC) {
  s8 ALPHA;

  PROC->W.TIMER++;
  if (PROC->W.TIMER == 16) {
    PROC->W.TIMER = 16;
    ProcWake(PROC_OF(PROC));
  }
  ALPHA = EaseStraight(255.0f, 0.0f, 16.0f, PROC->W.TIMER);
  set_window_alpha(PROC, ALPHA);
}

void OnBtWindowFadeIn(OnBtWindowProc *PROC) {
  s8 ALPHA;

  PROC->W.TIMER++;
  if (PROC->W.TIMER == 8) {
    PROC->W.TIMER = 8;
    ProcWake(PROC_OF(PROC));
  }
  ALPHA = EaseStraight(0.0f, 255.0f, 8.0f, PROC->W.TIMER);
  set_window_alpha(PROC, ALPHA);
}

static inline void end_windows(OnBtWindowProc *PROC) {
  s32 i;
  for (i = 0; i < 2; i++) {
    if (PROC->W.WINDOWS[i] != NULL) {
      ProcEnd(PROC_OF(PROC->W.WINDOWS[i]));
    }
  }
}

void OnBtWindowKill(OnBtWindowProc *PROC) {
  end_windows(PROC);
  TexturesRelease(PROC->W.TEXTURE);
  PROC->W.TEXTURE = NULL;
}

// the pictures with the words of the language
static inline char *onbt_pictures(void) {
  char *PATH;
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    PATH = "window/onbt.cms";
    break;
  case LANGUAGE_GERMAN:
    PATH = "window/onbt_ge.cms";
    break;
  case LANGUAGE_FRENCH:
    PATH = "window/onbt_fr.cms";
    break;
  case LANGUAGE_SPANISH:
    PATH = "window/onbt_sp.cms";
    break;
  case LANGUAGE_ITALIAN:
    PATH = "window/onbt_it.cms";
    break;
  default:
    PATH = "window/onbt.cms";
    break;
  }
  return PATH;
}

static inline void init_window(OnBtWinProc *WINDOW) {
  WINDOW->W.Y = 0.0f;
  WINDOW->W.X = 0.0f;
  WINDOW->W.TARGET = 0;
  WINDOW->W.TEXTURE = 0;
  WINDOW->W.ALPHA = 0;
  WINDOW->W.BOUNCE_TICK = 0;
  WINDOW->W.BOUNCE_LENGTH = 0;
  WINDOW->W.F43 = 0;
  WINDOW->W.FLASH_TICK = 0;
  WINDOW->W.FLASH_LENGTH = 0;
}

static inline void move_window(OnBtWinProc *WINDOW, s32 X, s32 Y) {
  WINDOW->W.X = X;
  WINDOW->W.Y = Y;
}

// makes a window for each unit. INDEX is only its counter
static inline void make_windows(OnBtWindowProc *PROC, s32 *X, s32 Y, s32 *INDEX) {
  for (*INDEX = 0; *INDEX < 2; (*INDEX)++) {
    if (PROC->W.TARGETS[*INDEX] != NULL) {
      OnBtWinProc *WINDOW = PROC_VIEW_OF(OnBtWinProc, ProcStart(ON_BT_WIN_SCRIPT, PROC_OF(PROC)));
      init_window(WINDOW);
      PROC->W.WINDOWS[*INDEX] = WINDOW;
      PROC->W.WINDOWS[*INDEX]->W.TEXTURE = PROC->W.TEXTURE;
      PROC->W.WINDOWS[*INDEX]->W.TARGET = (BattleSceneEntry *)PROC->W.TARGETS[*INDEX];
      move_window(PROC->W.WINDOWS[*INDEX], X[*INDEX], Y);
    }
  }
}

// where the windows are: ONBT_AT_UNITS puts them below the units, or above when they are far down, each on the side of its unit
#pragma push
#pragma use_lmw_stmw on
void OnBtWindowSetUp(OnBtWindowProc *PROC, void *FIRST, void *SECOND, s32 MODE) {
  s32 PLACES[2];
  s32 INDEX;
  s32 *X;
  s32 TOP;
  s32 BOTTOM;
  s32 COUNT;
  s32 Y;
  s32 i;

  PROC->W.MODE = MODE;
  PROC->W.TIMER = 0;
  PROC->W.TEXTURE = TexturesLoad(onbt_pictures());
  Y = 0;
  for (i = 0; i < 2; i++) {
    PROC->W.WINDOWS[i] = 0;
    PROC->W.TARGETS[i] = 0;
  }
  TOP = 1000;
  BOTTOM = -1000;
  COUNT = 0;
  PROC->W.TARGETS[0] = FIRST;
  PROC->W.TARGETS[1] = SECOND;
  switch (MODE) {
  case ONBT_AT_UNITS:
    for (i = 0; i < 2; i++) {
      // the same variable as the places below, or the registers differ
      X = (s32 *)PROC->W.TARGETS[i];
      if (X != NULL) {
        Vec PLACE = FighterGetScreenPlace((BattleSceneEntry *)X);
        if (TOP > PLACE.y) {
          TOP = PLACE.y;
        }
        if (BOTTOM < PLACE.y) {
          BOTTOM = PLACE.y;
        }
        COUNT++;
      }
    }
    if (BOTTOM < 160 || BOTTOM > 280) {
      if (TOP < 160) {
        Y = 160;
      } else {
        Y = TOP - 140;
      }
    } else {
      Y = BOTTOM + 60;
    }
    break;
  case ONBT_IN_MIDDLE:
    Y = 160;
    break;
  case ONBT_AT_BOTTOM:
    Y = 320;
    break;
  case ONBT_AT_TOP:
    Y = 40;
    break;
  }
  X = PLACES;
  X[0] = 168;
  X[1] = 168;
  if (COUNT == 2) {
    Vec FIRST_PLACE = FighterGetScreenPlace((BattleSceneEntry *)PROC->W.TARGETS[0]);
    Vec SECOND_PLACE = FighterGetScreenPlace((BattleSceneEntry *)PROC->W.TARGETS[1]);
    if (FIRST_PLACE.x > SECOND_PLACE.x) {
      X[0] = PORT_HUD_RIGHT_INT(0x133);
      X[1] = PORT_HUD_LEFT_INT(0x20);
    } else {
      X[0] = PORT_HUD_LEFT_INT(0x20);
      X[1] = PORT_HUD_RIGHT_INT(0x133);
    }
  }
  make_windows(PROC, X, Y, &INDEX);
}
#pragma pop

void OnBtWinUpdate(OnBtWinProc *PROC) {
  OnBtWinDraw(PROC);
}

static inline void begin_picture(void *PICTURES, s32 PICTURE, s32 ALPHA, f32 X, f32 Y, f32 Z) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, Z, 1.0f);
  Gfx2DStatePicture(PICTURES, PICTURE, 0x11);
  Gfx2DStateAlpha(ALPHA);
  Gfx2DStateEnd();
}

// WIDTH by HEIGHT of the picture from its corner, for a rect that shares it (KIND 1) or not (KIND 2)
static inline void draw_piece(u8 KIND, f32 WIDTH, f32 HEIGHT) {
  Gfx2DBeginDraw(KIND);
  Gfx2DSetPiece(0.0f, 0.0f, 0.0f, 0.0f, WIDTH, HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateReset();
}

static inline void draw_window(void *PICTURES, u8 ALPHA, s32 X, s32 Y, s32 FACTION) {
  begin_picture(PICTURES, FACTION, ALPHA, X, Y, 420.0f);
  draw_piece(1, WINDOW_WIDTH, WINDOW_HEIGHT);
}

static inline void draw_hp(void *PICTURES, u8 ALPHA, s32 X, s32 Y, s32 HP) {
  begin_picture(PICTURES, ONBT_HP_DIGITS, ALPHA, X + 0x1F, Y + 0x17, 410.0f);
  Gfx2DDrawNumber(0, 0, 0, 0, 20, 28, 15, HP, 0);
  Gfx2DStateReset();
}

static inline void draw_name(void *PICTURES, u8 ALPHA, s32 X, s32 Y, char *NAME) {
  if (NAME != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(X + 0x2E, Y - 0xC, 430.0f, 1.0f);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateAlpha(ALPHA);
    Gfx2DStateEnd();
    TextQueue((0xB0 - TextWidth(NAME, -1, 1.0f)) / 2, 0, TEXT_WHITE, NAME);
    begin_picture(PICTURES, ONBT_NAME, ALPHA, X + 0x2E, Y - 0xC, 440.0f);
    draw_piece(2, 176.0f, 24.0f);
  }
}

// the window of a unit, from front to back: the name, the bar with its hp, the bar of what it can have, the number and the window. a
// skill makes it flash
#pragma push
#pragma use_lmw_stmw on
void OnBtWinDraw(OnBtWinProc *PROC) {
  s32 FACTION;
  char *NAME;
  s32 HP;
  s32 MAX_HP;
  s32 X;
  s32 Y;
  f32 VALUE;
  f32 Z;
  void *PICTURES;
  s32 ALPHA;
  f32 BOUNCE_X = 0.0f;
  f32 BOUNCE_Y = 0.0f;

  if (PROC->W.TARGET != NULL && PROC->W.TEXTURE != NULL && PROC->W.ALPHA != 0) {
    FACTION = FighterGetFaction(PROC->W.TARGET);
    NAME = FighterGetName(PROC->W.TARGET);
    HP = PROC->W.TARGET->SHOWN_HP;
    MAX_HP = PROC->W.TARGET->MAX_HP;
    X = PROC->W.X + BOUNCE_X;
    Y = PROC->W.Y + BOUNCE_Y;
    if (PROC->W.BOUNCE_LENGTH != 0) {
      PROC->W.BOUNCE_TICK++;
      VALUE = EaseStraight(0.0f, 20.0f * PROC->W.BOUNCE_LENGTH / 10.0f, PROC->W.BOUNCE_LENGTH, PROC->W.BOUNCE_TICK);
      sin(VALUE);
      cos(VALUE);
      if (PROC->W.BOUNCE_TICK >= PROC->W.BOUNCE_LENGTH) {
        PROC->W.BOUNCE_LENGTH = 0;
      }
    }
    if (PROC->W.FLASH_LENGTH != 0) {
      PROC->W.FLASH_TICK++;
      VALUE = EaseUpAndDown(PROC->W.FLASH_LENGTH, PROC->W.FLASH_TICK, 0.0f, 255.0f);
      if (PROC->W.FLASH_TICK >= PROC->W.FLASH_LENGTH) {
        PROC->W.FLASH_LENGTH = 0;
      } else {
        ALPHA = PROC->W.ALPHA * VALUE / 255.0f;
        Z = 420.0f;
        PICTURES = PROC->W.TEXTURE;
        Z -= 1.0f;
        Gfx2DStateBegin();
        Gfx2DStateTransform(X, Y, Z, 1.0f);
        Gfx2DStatePicture(PICTURES, FACTION, 0x21);
        Gfx2DStateAlpha(ALPHA);
        Gfx2DStateEnd();
        draw_piece(1, WINDOW_WIDTH, WINDOW_HEIGHT);
      }
    }
    draw_name(PROC->W.TEXTURE, PROC->W.ALPHA, X, Y, NAME);
    OnBtWinDrawBar(PROC->W.TEXTURE, PROC->W.ALPHA, 255, HP, MAX_HP, 0, X + 0x32, Y + 0x1E);
    OnBtWinDrawBar(PROC->W.TEXTURE, PROC->W.ALPHA, 96, MAX_HP, MAX_HP, 0, X + 0x32, Y + 0x1E);
    draw_hp(PROC->W.TEXTURE, PROC->W.ALPHA, X, Y, HP);
    draw_window(PROC->W.TEXTURE, PROC->W.ALPHA, X, Y, FACTION);
  }
}
#pragma pop

#define HP_POINT_WIDTH 5

static inline void draw_points(s32 COUNT, s32 BRIGHTNESS, f32 Y) {
  f32 ZERO = 0.0f;
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(ZERO, Y, ZERO, ZERO, COUNT * HP_POINT_WIDTH + 1, 16.0f);
  Gfx2DSetColor(BRIGHTNESS, BRIGHTNESS, BRIGHTNESS, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// a bar with a mark for each point, in low rows of 40 when a unit can have more than that
#pragma push
#pragma use_lmw_stmw on
void OnBtWinDrawBar(void *PICTURES, s32 ALPHA, s32 BRIGHTNESS, s32 HP, s32 MAX_HP, u8 GLOWS, f32 X, f32 Y) {
  f32 Z;
  s32 COUNT;
  s32 FLAGS;
  s32 ROW_Y;

  if (HP != 0) {
    Z = 400.0f;
    FLAGS = 0x10;
    if (GLOWS) {
      FLAGS = 0x20;
      Z -= 1.0f;
    }
    if (MAX_HP > BAR_POINTS) {
      Gfx2DStateBegin();
      Gfx2DStateTransform(X, Y, Z, 1.0f);
      Gfx2DStatePicture(PICTURES, ONBT_BAR_LOW, FLAGS | 1);
      Gfx2DStateAlpha(ALPHA);
      Gfx2DStateEnd();
      for (ROW_Y = -6; HP > 0; HP -= BAR_POINTS, ROW_Y += 14) {
        COUNT = BAR_POINTS;
        if (HP <= BAR_POINTS) {
          COUNT = HP;
        }
        draw_points(COUNT, BRIGHTNESS, ROW_Y);
      }
    } else {
      Gfx2DStateBegin();
      Gfx2DStateTransform(X, Y, Z, 1.0f);
      Gfx2DStatePicture(PICTURES, ONBT_BAR, FLAGS | 1);
      Gfx2DStateAlpha(ALPHA);
      Gfx2DStateEnd();
      draw_points(HP, BRIGHTNESS, 0.0f);
    }
    Gfx2DStateReset();
  }
}
#pragma pop

// shows a change of the hp as a number over the unit
void DamageIconOpen(void *ENTRY, s32 CHANGE, void *PARENT) {
  DamageIconProc *PROC;

  if (ENTRY != NULL && CHANGE != 0) {
    PROC = PROC_VIEW_OF(DamageIconProc, ProcStart(DAMAGE_ICON_SCRIPT, (Proc802B0BB8 *)PARENT));
    PROC->W.TARGET = ENTRY;
    PROC->W.DAMAGE = CHANGE;
  }
}

void DamageIconFadeOut(DamageIconProc *PROC) {
  PROC->W.TIMER++;
  PROC->W.ALPHA = EaseStraight(255.0f, 0.0f, 8.0f, PROC->W.TIMER);
  if (PROC->W.TIMER == 8) {
    ProcWake(PROC_OF(PROC));
  }
}

// it hops once while it appears
void DamageIconShow(DamageIconProc *PROC) {
  PROC->W.TIMER++;
  if (PROC->W.TIMER < 8) {
    PROC->W.Y_OFFSET = -EaseUpAndDown(8, PROC->W.TIMER, 0.0f, 16.0f);
    PROC->W.ALPHA = EaseStraight(0.0f, 255.0f, 8.0f, PROC->W.TIMER);
  }
  if (PROC->W.TIMER > 30) {
    PROC->W.TIMER = 0;
    ProcWake(PROC_OF(PROC));
  }
}

void DamageIconKill(DamageIconProc *PROC) {
  TexturesRelease(PROC->W.TEXTURE);
}

void DamageIconInit(DamageIconProc *PROC) {
  PROC->W.TIMER = 0;
  PROC->W.Y_OFFSET = 0.0f;
  PROC->W.ALPHA = 0;
  PROC->W.TEXTURE = TexturesLoad(onbt_pictures());
  AutoCall((void *)DamageIconDraw, (sptr)PROC);
}

static const GXColor DAMAGE_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor HEAL_COLOR = {0x40, 0xFF, 0x40, 0xFF};
#define DIGIT_WIDTH 16
#define DIGIT_STEP 12

static inline void set_color(GXColor *COLOR, GXColor NEW) {
  COLOR->r = NEW.r;
  COLOR->g = NEW.g;
  COLOR->b = NEW.b;
  COLOR->a = NEW.a;
}

static inline void get_place(Vec *PLACE, DamageIconProc *PROC) {
  *PLACE = FighterGetScreenPlace(PROC->W.TARGET);
}

static inline void draw_digit(f32 X, s32 DIGIT, GXColor COLOR) {
  f32 ZERO = 0.0f;
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(X, ZERO, DIGIT * DIGIT_WIDTH, ZERO, 16.0f, 32.0f);
  Gfx2DSetOtherCorners();
  Gfx2DSetGXColor(COLOR);
  Gfx2DEndDraw();
}

// white for damage and green for healing, drawn from the last digit to the first
#pragma push
#pragma use_lmw_stmw on
void DamageIconDraw(DamageIconProc *PROC) {
  Vec PLACE;
  GXColor COLOR;
  s32 NUMBER;
  s32 REST;
  s32 DIGITS;
  s32 X;

  get_place(&PLACE, PROC);
  NUMBER = PROC->W.DAMAGE;
  COLOR = DAMAGE_COLOR;
  if (NUMBER <= 0) {
    NUMBER *= -1;
  } else {
    set_color(&COLOR, HEAL_COLOR);
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(PLACE.x, PLACE.y + PROC->W.Y_OFFSET, 500.0f, 1.0f);
  Gfx2DStatePicture(PROC->W.TEXTURE, ONBT_DAMAGE_DIGITS, 0x11);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  if (NUMBER == 0) {
    draw_digit(-6.0f, 0, COLOR);
  } else {
    for (REST = NUMBER, DIGITS = 0; REST != 0; REST /= 10) {
      DIGITS++;
    }
    DIGITS = (DIGITS - 2) * DIGIT_STEP / 2;
    X = DIGITS;
    for (; NUMBER != 0; NUMBER /= 10) {
      draw_digit(X, NUMBER % 10, COLOR);
      X -= DIGIT_STEP;
    }
  }
  Gfx2DStateReset();
}
#pragma pop

typedef struct { u16 HEIGHT; u16 WIDTH; } PictureSize;

// one of the two words, in the middle over the unit
static inline void draw_word(PictureSize *SIZE) {
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(-(SIZE->WIDTH / 2), 0.0f, 0.0f, 0.0f, SIZE->WIDTH, SIZE->HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateReset();
}

// "miss"
void MissIconOpen(sptr ENTRY, sptr PARENT) {
  if (ENTRY != 0) {
    PROC_VIEW_OF(OnBtIconRightProc, ProcStart(MISS_ICON_SCRIPT, (Proc802B0BB8 *)PARENT))->W.TARGET = (void *)ENTRY;
  }
}

void MissIconFadeOut(OnBtIconRightProc *PROC) {
  PROC->W.TIMER++;
  PROC->W.ALPHA = EaseStraight(255.0f, 0.0f, 5.0f, PROC->W.TIMER);
  if (PROC->W.TIMER >= 5) {
    PROC->W.TIMER = 0;
    ProcWake(PROC_OF(PROC));
  }
}

void MissIconSlide(OnBtIconRightProc *PROC) {
  PROC->W.TIMER++;
  PROC->W.OFFSET = EaseOut(2, -32.0f, 0.0f, 10.0f, PROC->W.TIMER);
  if (PROC->W.TIMER >= 10) {
    PROC->W.TIMER = 0;
    ProcWake(PROC_OF(PROC));
  }
}

void MissIconKill(OnBtIconRightProc *PROC) {
  TexturesRelease(PROC->W.TEXTURE);
}

void MissIconInit(OnBtIconRightProc *PROC) {
  PROC->W.TIMER = 0;
  PROC->W.ALPHA = 255;
  PROC->W.TEXTURE = TexturesLoad(onbt_pictures());
  PROC->W.OFFSET = -32.0f;
  AutoCall((void *)MissIconDraw, (sptr)PROC);
}

void MissIconDraw(OnBtIconRightProc *PROC) {
  Vec PLACE = FighterGetScreenPlace(PROC->W.TARGET);
  PictureSize *SIZE;
  SIZE = (PictureSize *)TexturesGetImage(PROC->W.TEXTURE, ONBT_MISS);
  Gfx2DStateBegin();
  Gfx2DStateTransform(PLACE.x + PROC->W.OFFSET, PLACE.y, 500.0f, 1.0f);
  Gfx2DStatePicture(PROC->W.TEXTURE, ONBT_MISS, 0x11);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  draw_word(SIZE);
}

// "no damage"
void NoDamageIconOpen(sptr ENTRY, sptr PARENT) {
  PROC_VIEW_OF(OnBtIconLeftProc, ProcStart(NO_DAMAGE_ICON_SCRIPT, (Proc802B0BB8 *)PARENT))->W.TARGET = (void *)ENTRY;
}

void NoDamageIconFadeOut(OnBtIconLeftProc *PROC) {
  PROC->W.TIMER++;
  PROC->W.ALPHA = EaseStraight(255.0f, 0.0f, 5.0f, PROC->W.TIMER);
  if (PROC->W.TIMER >= 5) {
    PROC->W.TIMER = 0;
    ProcWake(PROC_OF(PROC));
  }
}

// a parabola of 10 ticks, 16 pixels high
void NoDamageIconHop(OnBtIconLeftProc *PROC) {
  f32 AWAY;

  PROC->W.TIMER = PROC->W.TIMER + 1;
  AWAY = EaseOut(2, 0.0f, 8.0f, 10.0f, PROC->W.TIMER) - 4.0f;
  PROC->W.OFFSET = AWAY * AWAY - 16.0f;
  if (PROC->W.TIMER >= 10) {
    PROC->W.TIMER = 0;
    ProcWake(PROC_OF(PROC));
  }
}

void NoDamageIconKill(OnBtIconLeftProc *PROC) {
  TexturesRelease(PROC->W.TEXTURE);
}

void NoDamageIconInit(OnBtIconLeftProc *PROC) {
  PROC->W.TIMER = 0;
  PROC->W.ALPHA = 255;
  PROC->W.TEXTURE = TexturesLoad(onbt_pictures());
  AutoCall((void *)NoDamageIconDraw, (sptr)PROC);
}

void NoDamageIconDraw(OnBtIconLeftProc *PROC) {
  Vec PLACE = FighterGetScreenPlace(PROC->W.TARGET);
  PictureSize *SIZE;
  SIZE = (PictureSize *)TexturesGetImage(PROC->W.TEXTURE, ONBT_NO_DAMAGE);
  Gfx2DStateBegin();
  Gfx2DStateTransform(PLACE.x, PLACE.y + PROC->W.OFFSET, 500.0f, 1.0f);
  Gfx2DStatePicture(PROC->W.TEXTURE, ONBT_NO_DAMAGE, 0x11);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  draw_word(SIZE);
}

void OnBtWindowPreload(void) {
  CachePreload(onbt_pictures());
}
