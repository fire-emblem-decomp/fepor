#include "m2c/m2c_prelude.h"
#include "game/gfx/auto_call_script.h"
#include "game/gfx/texture_palette.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/screen/config_work.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/sound/sound_volumes.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/port_pc_settings.h"
#include "game/port_wide.h"
#include "game/gfx/scroll_bar.h"
#include "game/rect_xywh.h"
#include "game/text/text_colors.h"
#ifndef __MWERKS__
#include "game/gfx/auto_call_work.h"
#endif
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/unit_status.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/proto/config_screen.h"
#include "game/proto/video.h"
#include "game/proto/memory_card.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma auto_inline off
#pragma force_active off

// the options screen, E_ConfigMode: a list of 22 rows of which eight show, each with its choices or a slider. it works on copies of the
// settings, which go back into the state of the game at the end

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "\223\372\226{\214\352";
  P[8] = "English";
  P[9] = "German";
  P[10] = "French";
  P[11] = "Spanish";
  P[12] = "Italian";
  P[13] = "Dutch";
  P[14] = "";
  P[15] = "D_";
  P[16] = "F_";
  P[17] = "S_";
  P[18] = "I_";
  P[19] = "_D";
  P[20] = "_F";
  P[21] = "_S";
  P[22] = "_I";
  P[23] = "MCFG_ANIM";
  P[24] = "MCFG_ANIM_EX";
  P[25] = "MCFG_BTLCAM";
  P[26] = "MCFG_BTLCAM_EX";
  P[27] = "MCFG_GAMESPEED";
  P[28] = "MCFG_GAMESPEED_EX";
  P[29] = "MCFG_MESSSPEED";
  P[30] = "MCFG_MESSSPEED_EX";
  P[31] = "MCFG_GRID";
  P[32] = "MCFG_GRID_EX";
  P[33] = "MCFG_TERWIN";
  P[34] = "MCFG_TERWIN_EX";
  P[35] = "MCFG_UNITWIN";
  P[36] = "MCFG_UNITWIN_EX";
  P[37] = "MCFG_BTLWIN";
  P[38] = "MCFG_BTLWIN_EX";
  P[39] = "MCFG_CTRLINFO";
  P[40] = "MCFG_CTRLINFO_EX";
  P[41] = "MCFG_HELP";
  P[42] = "MCFG_HELP_EX";
  P[43] = "MCFG_CAMUD";
  P[44] = "MCFG_CAMUD_EX";
  P[45] = "MCFG_CAMLR";
  P[46] = "MCFG_CAMLR_EX";
  P[47] = "MCFG_ADJUST";
  P[48] = "MCFG_ADJUST_EX";
  P[49] = "MCFG_AUTOCUR";
  P[50] = "MCFG_AUTOCUR_EX";
  P[51] = "MCFG_AUTOTURNEND";
  P[52] = "MCFG_AUTOTURNEND_EX";
  P[53] = "MCFG_UNITDIR";
  P[54] = "MCFG_UNITDIR_EX";
  P[55] = "MCFG_TALKSFX";
  P[56] = "MCFG_TALKSFX_EX";
  P[57] = "MCFG_SND_OUTPUT";
  P[58] = "MCFG_SND_OUTPUT_EX";
  P[59] = "MCFG_BGM";
  P[60] = "MCFG_BGM_EX";
  P[61] = "MCFG_SE";
  P[62] = "MCFG_SE_EX";
  P[63] = "MCFG_RUMBLE";
  P[64] = "MCFG_RUMBLE_EX";
  P[65] = "MCFG_ACHIEVE";
  P[66] = "MCFG_ACHIEVE_EX";
  P[67] = "E_ConfigMode";
  P[68] = "E_BackDraw";
  P[69] = "SFX_SYS_CANCEL1";
  P[70] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[71] = "SFX_SYS_SELECT1";
  P[72] = "SFX_SYS_CURSOR_WINDOW_MOVE2";
  P[73] = "window/";
  P[74] = "configmode.cms";
  P[75] = "MCFG_SELE_ITEMS";
  P[76] = "\201@";
  P[77] = "MCFG_SELE_CONTENTS";
  P[78] = "MCFG_RETURN";
  P[79] = "MCFG_ON";
  P[80] = "MCFG_OFF";
  P[81] = "MCFG_IDENT";
  P[82] = "MCFG_NORMAL_2";
  P[83] = "MCFG_HORIZON";
  P[84] = "MCFG_NORMAL";
  P[85] = "MCFG_FAST";
  P[86] = "MCFG_SLOW";
  P[87] = "MCFG_MAXSPEED";
  P[88] = "MCFG_SIMPLE";
  P[89] = "MCFG_DETAIL";
  P[90] = "MCFG_WINDOW";
  P[91] = "MCFG_CAPTION";
  P[92] = "MCFG_NORMAL_E";
  P[93] = "MCFG_REVERSE";
  P[94] = "MCFG_ADJUST_A";
  P[95] = "MCFG_MONO";
  P[96] = "MCFG_STEREO";
  P[97] = "MCFG_SURROUND";
}

// the rows, MCFG_* in the messages
typedef enum ConfigRow {
  CONFIG_ANIMATION,
  CONFIG_BATTLE_CAMERA,
  CONFIG_GAME_SPEED,
  CONFIG_TEXT_SPEED,
  CONFIG_GRID,
  CONFIG_TERRAIN_WINDOW,
  CONFIG_UNIT_WINDOW,
  CONFIG_COMBAT_WINDOW,
  CONFIG_CONTROL_INFO,
  CONFIG_LESSONS,
  CONFIG_CAMERA_UP_DOWN,
  CONFIG_CAMERA_LEFT_RIGHT,
  // opens a screen of its own
  CONFIG_SCREEN,
  CONFIG_AUTO_CURSOR,
  CONFIG_AUTO_TURN_END,
  CONFIG_UNIT_DIRECTION,
  CONFIG_TALK_SOUND,
  CONFIG_SOUND_OUTPUT,
  CONFIG_MUSIC,
  CONFIG_EFFECTS,
  CONFIG_RUMBLE,
  CONFIG_ARCHIVES,
  CONFIG_ROWS
} ConfigRow;

// the FLAGS of the process, each is on when the row is at its first choice. three stand for rows that are no longer there
#define FLAG_TERRAIN_WINDOW 0x1
#define FLAG_UNIT_WINDOW 0x2
#define FLAG_LOST_1 0x4
#define FLAG_LOST_2 0x8
#define FLAG_LOST_3 0x10
#define FLAG_LESSONS 0x20
#define FLAG_CAMERA_UP_DOWN 0x40
#define FLAG_CAMERA_LEFT_RIGHT 0x80
#define FLAG_AUTO_CURSOR 0x100
#define FLAG_AUTO_TURN_END 0x200
#define FLAG_UNIT_DIRECTION 0x400
#define FLAG_RUMBLE 0x800
#define FLAG_ARCHIVES 0x1000
#define FLAG_TALK_SOUND 0x2000
#define FLAG_BATTLE_CAMERA 0x4000

#define GRID_ALPHA_DEFAULT 20

// the labels of the script: a screen that lies over this one, and the way out
#define LABEL_CHOOSE 0
#define LABEL_UNIT_ANIMATIONS 1
#define LABEL_SCREEN 2
#define LABEL_CLOSE 3

// how many rows show, how high one is and where the first one is for the hand
#define VISIBLE_ROWS 8
#define ROW_HEIGHT 32
#define HAND_X 20
#define HAND_Y 127
#define HAND_TICKS 4

// a bit of DRAW_FLAGS
#define CONFIG_HIDDEN 1

// the pictures of window/configmode.cms
enum {
  PICTURE_TITLE,
  // half of the box for the help line
  PICTURE_HELP,
  PICTURE_SLIDER,
  PICTURE_SLIDER_FILL,
  // the frame and the scroll bar, each from two ends and a part between that is stretched
  PICTURE_TOP_LEFT_SHADE,
  PICTURE_BAR_TOP,
  PICTURE_BAR_MIDDLE,
  PICTURE_BAR_BOTTOM,
  PICTURE_TOP_LEFT,
  PICTURE_TOP,
  PICTURE_TOP_RIGHT,
  PICTURE_LEFT,
  PICTURE_RIGHT,
  PICTURE_BOTTOM_LEFT,
  PICTURE_BOTTOM,
  PICTURE_BOTTOM_RIGHT
};

PORT_C_BEGIN
extern ConfigEntry ConfigRows[];
extern ProcWord ConfigScript[];
extern s8 lbl_803764D0;
extern RectXYWH16 ConfigClip;

#ifdef __MWERKS__
void TextQueueStyled(s32 X, s32 Y, u8 COLOR, s32 STYLE, s32 LAYER, char *TEXT, f32 SCALE, f32 SPACING, ...);
#else
void TextQueueStyled(s16 X, s16 Y, s32 COLOR, u8 STYLE, u8 LAYER, const char *TEXT, f32 SCALE, f32 SPACING, ...);
#endif
void UnitListOpenAnimation(sptr PARENT);
f32 Ease(s32 POWER, f32 FROM, f32 TO, f32 TIME, f32 DURATION);
void *SideArrowDestroy(void *ARROW, s16 FREE);
void SideArrowDraw(void *ARROW);
void SideArrowSetSmall(void *ARROW, s8 SMALL);
void SideArrowSetJumps(void *ARROW, s8 JUMPS);
void SideArrowSetShown(void *ARROW, s8 SHOWN);
void SideArrowPress(void *ARROW);
void SideArrowSetDepth(void *ARROW, f32 Z);
void SideArrowSetPlace(void *ARROW, s32 X, s32 Y);
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
#endif
#ifdef PORT_GAME_SDK
void GXSetScissor(u32 X, u32 Y, u32 WIDTH, u32 HEIGHT);
void OSSetSoundMode(u32 MODE);
char *strcat(char *TO, const char *FROM);
char *strcpy(char *TO, const char *FROM);
#endif

void ConfigClose(ConfigModeProc *PROC);
void ConfigTick(void *PROC);
void ConfigWaitForPictures(u8 *PROC);
void ConfigInit(ConfigModeProc *PROC);
void ConfigStore(ConfigModeProc *PROC);
void ConfigLoad(ConfigModeProc *PROC);
void ConfigDrawRow(ConfigModeProc *PROC, u32 INDEX, f32 X, f32 Y);
void ConfigDraw(ConfigModeProc *PROC);

PORT_C_END

// what comes next is nearer by -STEP
static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

static inline ResFixA *picture_header(ResFixHdr *PICTURES, s32 PICTURE) {
  return PORT_PTR(ResFixA, TexturesGet(PICTURES, PICTURE)->a);
}

static inline f32 right_of(f32 X, f32 DISTANCE) {
  return X + DISTANCE;
}

// the colour of a quad and its two other corners, the last calls for it
static inline void finish_quad(const GXColor *COLOR, u8 ALPHA) {
  Gfx2DSetColor(COLOR->r, COLOR->g, COLOR->b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// draws a picture of the sheet
static inline void draw_picture_scaled(ConfigModeProc *PROC, s32 PICTURE, f32 X, f32 Y, f32 SCALE, f32 U, f32 V, u8 ALPHA) {
  GXColor COLOR;
  ResFixA *HEADER;
  f32 HEIGHT;
  f32 WIDTH;

  HEADER = picture_header(PROC->W.TEXTURES, PICTURE);
  HEIGHT = HEADER->height * SCALE;
  WIDTH = HEADER->width * SCALE;
  COLOR = *TextColorGet(TEXT_WHITE);
  Gfx2DStateBegin();
  Gfx2DStatePicture(PROC->W.TEXTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, U, V);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U + WIDTH, V + HEIGHT);
  finish_quad(&COLOR, ALPHA);
}

static inline void draw_picture(ConfigModeProc *PROC, s32 PICTURE, f32 X, f32 Y, u8 ALPHA) {
  draw_picture_scaled(PROC, PICTURE, X, Y, 1.0f, 0.0f, 0.0f, ALPHA);
}

// draws a part of a picture, from its left upper corner
static inline void draw_picture_part(ConfigModeProc *PROC, s32 PICTURE, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  GXColor COLOR = *TextColorGet(TEXT_WHITE);
  Gfx2DStateBegin();
  Gfx2DStatePicture(PROC->W.TEXTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, WIDTH, HEIGHT);
  finish_quad(&COLOR, 0xFF);
}

#pragma push
#pragma force_active on
PORT_SECTION(".data") ConfigEntry ConfigRows[22] = {
  {0, 1, 0x3a, "MCFG_ANIM", "MCFG_ANIM_EX"},
  {0, 0, 0x3a, "MCFG_BTLCAM", "MCFG_BTLCAM_EX"},
  {0, 0, 0x3b, "MCFG_GAMESPEED", "MCFG_GAMESPEED_EX"},
  {0, 0, 0x3c, "MCFG_MESSSPEED", "MCFG_MESSSPEED_EX"},
  {0, 0, 0x3d, "MCFG_GRID", "MCFG_GRID_EX"},
  {0, 0, 0x3e, "MCFG_TERWIN", "MCFG_TERWIN_EX"},
  {0, 0, 0x3f, "MCFG_UNITWIN", "MCFG_UNITWIN_EX"},
  {0, 0, 0x41, "MCFG_BTLWIN", "MCFG_BTLWIN_EX"},
  {0, 0, 0x44, "MCFG_CTRLINFO", "MCFG_CTRLINFO_EX"},
  {0, 0, 0x45, "MCFG_HELP", "MCFG_HELP_EX"},
  {0, 0, 0x46, "MCFG_CAMUD", "MCFG_CAMUD_EX"},
  {0, 0, 0x47, "MCFG_CAMLR", "MCFG_CAMLR_EX"},
  {0, 1, 0x48, "MCFG_ADJUST", "MCFG_ADJUST_EX"},
  {0, 0, 0x49, "MCFG_AUTOCUR", "MCFG_AUTOCUR_EX"},
  {0, 0, 0x4a, "MCFG_AUTOTURNEND", "MCFG_AUTOTURNEND_EX"},
  {0, 0, 0x4b, "MCFG_UNITDIR", "MCFG_UNITDIR_EX"},
  {0, 0, 0x4e, "MCFG_TALKSFX", "MCFG_TALKSFX_EX"},
  {0, 1, 0x4c, "MCFG_SND_OUTPUT", "MCFG_SND_OUTPUT_EX"},
  {0, 1, 0x4d, "MCFG_BGM", "MCFG_BGM_EX"},
  {0, 1, 0x4e, "MCFG_SE", "MCFG_SE_EX"},
  {0, 0, 0x4e, "MCFG_RUMBLE", "MCFG_RUMBLE_EX"},
  {0, 0, 0x4e, "MCFG_ACHIEVE", "MCFG_ACHIEVE_EX"},
};
#pragma pop

#pragma force_active on
// opens the options screen
void ConfigOpen(void *PARENT) {
  ProcStartBlocking(ConfigScript, (Proc802B0BB8 *)PARENT);
}

// it shows again after a screen that lay over it
void ConfigShow(ConfigModeProc *PROC) {
  PROC->W.DRAW_FLAGS = (u8)(PROC->W.DRAW_FLAGS & 0xFE);
  MenuBackdropOpen(PROC);
}

void ConfigHide(ConfigModeProc *PROC) {
  PROC->W.DRAW_FLAGS |= CONFIG_HIDDEN;
  ProcEndByName("E_BackDraw");
}

// the end of the screen, called by the script and once more when the process ends
void ConfigClose(ConfigModeProc *PROC) {
  if ((u8)PROC->W.CLEANED == 0) {
    SideArrowDestroy(PROC->W.UP, 1);
    SideArrowDestroy(PROC->W.DOWN, 1);
    ConfigStore(PROC);
    ProcEnd(PROC->W.DRAW_PROC);
    if (PROC->W.TEXTURES != NULL) {
      TexturesReleaseSlot(&PROC->W.TEXTURES);
    }
    PROC->W.CLEANED = 1U;
  }
}

PORT_SECTION(".data") ProcWord ConfigScript[69] = {
  0x00002003, (ProcWord)"E_ConfigMode",
  0x0000100A,
  0x00632010, (ProcWord)&FadeIsBlack,
  0x00032102, 0x00000032,
  0x00001104,
  0x00631001,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000200F, (ProcWord)&MapWindowsHide,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0000200F, (ProcWord)&ConfigInit,
  0x00002004, (ProcWord)&ConfigClose,
  0x0000201A, (ProcWord)&ConfigWaitForPictures,
  0x0000200F, (ProcWord)&MenuBackdropOpen,
  0x00022102, 0x00000032,
  0x00001104,
  // LABEL_CHOOSE
  0x00001001,
  0x0000201A, (ProcWord)&ConfigTick,
  0x0003100C,
  // LABEL_UNIT_ANIMATIONS
  0x00011001,
  0x0000200F, (ProcWord)&ConfigHide,
  0x0000200F, (ProcWord)&UnitListOpenAnimation,
  0x0000200F, (ProcWord)&ConfigShow,
  0x00022102, 0x00000032,
  0x00001104,
  0x0000100C,
  // LABEL_SCREEN
  0x00021001,
  0x00032102, 0x00000032,
  0x00001104,
  0x0000200F, (ProcWord)&ConfigHide,
  0x0000200F, (ProcWord)&ScreenAdjustOpen,
  0x0000200F, (ProcWord)&ConfigShow,
  0x00022102, 0x00000032,
  0x0000100C,
  // LABEL_CLOSE
  0x00031001,
  0x00032102, 0x00000032,
  0x00001104,
  0x0000200F, (ProcWord)&ConfigClose,
  0x0000200F, (ProcWord)&MapWindowsSlideIn,
  0x0000200F, (ProcWord)&CtrlInfoSlideIn,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x00022102, 0x00000032,
  0x00000000
};

#pragma push
#pragma use_lmw_stmw on
#define KEYS_LEFT 0x01000001
#define KEYS_RIGHT 0x02000002
#define KEYS_DOWN 0x04000004
#define KEYS_UP 0x08000008

#define LESS(VALUE) { s32 NEXT = (VALUE) - 1; (VALUE) = NEXT < 0 ? 0 : NEXT; }
#define MORE(VALUE, LAST) { s32 NEXT = (VALUE) + 1; (VALUE) = NEXT > (LAST) ? (LAST) : NEXT; }

#define MOVED() SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100)

// a row with two choices
#define CHANGE_FLAG(FLAG) { \
  OLD = PROC->W.FLAGS; \
  if (REPEATED & KEYS_LEFT) { PROC->W.FLAGS = OLD | (FLAG); } \
  if (REPEATED & KEYS_RIGHT) { PROC->W.FLAGS &= ~(FLAG); } \
  if (PROC->W.FLAGS != OLD) { MOVED(); } \
  break; }

#define CHANGE_VALUE(VALUE, LAST) { \
  OLD = PROC->W.VALUE; \
  if (REPEATED & KEYS_LEFT) LESS(PROC->W.VALUE) \
  if (REPEATED & KEYS_RIGHT) MORE(PROC->W.VALUE, LAST) \
  if (PROC->W.VALUE != OLD) { MOVED(); } \
  break; }

// the hand is on its way to the row for some ticks
#define MOVE_HAND(PROC) \
  PROC->W.HAND_TICKS_LEFT = HAND_TICKS; \
  PROC->W.X0 = PROC->W.X; \
  PROC->W.Y0 = PROC->W.Y; \
  PROC->W.X1 = HAND_X; \
  PROC->W.Y1 = ((PROC->W.SELECTION - PROC->W.TOP) << 5) + HAND_Y;

// the input: up and down go to another row, left and right change the setting of this one, b closes the screen
void ConfigInput(ConfigModeProc *PROC) {
  s32 PRESSED;
  s32 REPEATED;
  s32 HELD;
  s32 START;
  s32 ROW;
  ConfigEntry *ENTRY;
  s32 OLD;

  START = PROC->W.SELECTION;
  HELD = PLAYER_PAD->held;
  REPEATED = PLAYER_PAD->trig;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if (PRESSED & PAD_KEY_B) {
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto(PROC_OF(PROC), LABEL_CLOSE);
    return;
  }
  if (REPEATED & KEYS_UP) {
    ROW = START;
    ENTRY = PORT_CONFIG_ENTRIES(PROC) + ROW;
    for (;;) {
      if (ROW <= 0) {
        break;
      }
      ENTRY--;
      ROW--;
      if (ENTRY->ENABLED != 0) {
        break;
      }
    }
    if (ROW >= 0) {
      PROC->W.SELECTION = ROW;
    }
    if (PROC->W.SELECTION - PROC->W.TOP <= 0 && PROC->W.TOP != 0) {
      PROC->W.TOP--;
      PROC->W.SCROLL = -1.0f;
      SideArrowPress(PROC->W.UP);
    }
    MOVE_HAND(PROC)
  }
  if (REPEATED & KEYS_DOWN) {
    ROW = PROC->W.SELECTION;
    ENTRY = PORT_CONFIG_ENTRIES(PROC) + ROW;
    for (;;) {
      if (ROW >= PORT_CONFIG_ROWS) {
        break;
      }
      ENTRY++;
      ROW++;
      if (ENTRY->ENABLED != 0) {
        break;
      }
    }
    if (ROW < PORT_CONFIG_ROWS) {
      PROC->W.SELECTION = ROW;
    }
    if (PROC->W.SELECTION - PROC->W.TOP >= VISIBLE_ROWS - 1 && PROC->W.TOP < PROC->W.ITEM_COUNT - VISIBLE_ROWS) {
      PROC->W.TOP++;
      PROC->W.SCROLL = 1.0f;
      SideArrowPress(PROC->W.DOWN);
    }
    MOVE_HAND(PROC)
  }
  if (START != PROC->W.SELECTION) {
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
  }
  PORT_CONFIG_INPUT(PROC, PRESSED)
  switch (PORT_CONFIG_ROW(PROC, PROC->W.SELECTION)) {
  case CONFIG_ANIMATION:
    if ((PRESSED & PAD_KEY_A) && PROC->W.ANIMATION == ANIMATION_BY_UNIT) {
      ProcGoto(PROC_OF(PROC), LABEL_UNIT_ANIMATIONS);
      SFXPlay("SFX_SYS_SELECT1", 100);
      break;
    }
    CHANGE_VALUE(ANIMATION, 2)
  case CONFIG_BATTLE_CAMERA:
    CHANGE_FLAG(FLAG_BATTLE_CAMERA)
  case CONFIG_GAME_SPEED:
    CHANGE_VALUE(GAME_SPEED, 1)
  case CONFIG_TEXT_SPEED:
    CHANGE_VALUE(TEXT_SPEED, 3)
  case CONFIG_GRID:
    if (PRESSED & PAD_KEY_X) {
      PROC->W.GRID = GRID_ALPHA_DEFAULT;
    }
    if (HELD & KEYS_LEFT) LESS(PROC->W.GRID)
    if (HELD & KEYS_RIGHT) MORE(PROC->W.GRID, 100)
    break;
  case CONFIG_TERRAIN_WINDOW:
    CHANGE_FLAG(FLAG_TERRAIN_WINDOW)
  case CONFIG_UNIT_WINDOW:
    CHANGE_FLAG(FLAG_UNIT_WINDOW)
  case CONFIG_COMBAT_WINDOW:
    CHANGE_VALUE(COMBAT_WINDOW, 2)
  case CONFIG_CONTROL_INFO:
    CHANGE_VALUE(CONTROL_INFO, 2)
  case CONFIG_LESSONS:
    CHANGE_FLAG(FLAG_LESSONS)
  case CONFIG_CAMERA_UP_DOWN:
    CHANGE_FLAG(FLAG_CAMERA_UP_DOWN)
  case CONFIG_CAMERA_LEFT_RIGHT:
    CHANGE_FLAG(FLAG_CAMERA_LEFT_RIGHT)
  case CONFIG_SCREEN:
    if (PRESSED & PAD_KEY_A) {
      ProcGoto(PROC_OF(PROC), LABEL_SCREEN);
      SFXPlay("SFX_SYS_SELECT1", 100);
    }
    break;
  case CONFIG_AUTO_CURSOR:
    CHANGE_FLAG(FLAG_AUTO_CURSOR)
  case CONFIG_AUTO_TURN_END:
    CHANGE_FLAG(FLAG_AUTO_TURN_END)
  case CONFIG_UNIT_DIRECTION:
    CHANGE_FLAG(FLAG_UNIT_DIRECTION)
  case CONFIG_TALK_SOUND:
    CHANGE_FLAG(FLAG_TALK_SOUND)
  case CONFIG_SOUND_OUTPUT:
    OLD = PROC->W.SOUND_OUTPUT;
    if (REPEATED & KEYS_LEFT) {
      LESS(PROC->W.SOUND_OUTPUT)
      SoundSetOutput(PROC->W.SOUND_OUTPUT);
    }
    if (REPEATED & KEYS_RIGHT) {
      MORE(PROC->W.SOUND_OUTPUT, 2)
      SoundSetOutput(PROC->W.SOUND_OUTPUT);
    }
    if (PROC->W.SOUND_OUTPUT != OLD) {
      MOVED();
      // mono or stereo is a setting of the console too
      switch (PROC->W.SOUND_OUTPUT) {
      case 0:
        OSSetSoundMode(0);
        break;
      case 1:
      case 2:
        OSSetSoundMode(1);
        break;
      }
    }
    break;
  // x puts the other volume at the same value while this one moves
  case CONFIG_MUSIC:
    OLD = PROC->W.MUSIC_VOLUME;
    if (HELD & KEYS_LEFT) {
      LESS(PROC->W.MUSIC_VOLUME)
      BGM_VOLUME = PROC->W.MUSIC_VOLUME;
    }
    if (HELD & KEYS_RIGHT) {
      MORE(PROC->W.MUSIC_VOLUME, 100)
      BGM_VOLUME = PROC->W.MUSIC_VOLUME;
    }
    if (HELD & PAD_KEY_X) {
      if (PROC->W.MUSIC_VOLUME != OLD) {
        PROC->W.EFFECT_VOLUME = PROC->W.MUSIC_VOLUME;
        SFX_VOLUME = PROC->W.EFFECT_VOLUME;
      }
    }
    break;
  case CONFIG_EFFECTS:
    OLD = PROC->W.EFFECT_VOLUME;
    if (HELD & KEYS_LEFT) {
      LESS(PROC->W.EFFECT_VOLUME)
      SFX_VOLUME = PROC->W.EFFECT_VOLUME;
    }
    if (HELD & KEYS_RIGHT) {
      MORE(PROC->W.EFFECT_VOLUME, 100)
      SFX_VOLUME = PROC->W.EFFECT_VOLUME;
    }
    if (HELD & PAD_KEY_X) {
      if (PROC->W.EFFECT_VOLUME != OLD) {
        PROC->W.MUSIC_VOLUME = PROC->W.EFFECT_VOLUME;
        BGM_VOLUME = PROC->W.MUSIC_VOLUME;
      }
    }
    break;
  case CONFIG_RUMBLE:
    OLD = PROC->W.FLAGS;
    if (REPEATED & KEYS_LEFT) {
      PROC->W.FLAGS = OLD | FLAG_RUMBLE;
    }
    if (REPEATED & KEYS_RIGHT) {
      PROC->W.FLAGS &= ~FLAG_RUMBLE;
    }
    if (PROC->W.FLAGS != OLD) {
      MOVED();
      if (PROC->W.FLAGS & FLAG_RUMBLE) {
        PadRumble(PLAYER_PAD, 8);
      }
    }
    break;
  case CONFIG_ARCHIVES:
    CHANGE_FLAG(FLAG_ARCHIVES)
  }
}
#pragma pop

void ConfigTick(void *PROC) {
  switch (((ConfigModeProc *)PROC)->W.STATE) {
  case 0:
    ConfigInput((ConfigModeProc *)PROC);
    break;
  }
}

// waits for the pictures, then the screen is drawn on every tick
void ConfigWaitForPictures(u8 *PROC) {
  char PATH[0x40];
  LanguagePath(PATH, "window/", "configmode.cms");
  if (CacheGetFlags(PATH) & 0x2000) {
    TexturesLoadSlot(&((ConfigModeProc *)PROC)->W.TEXTURES, PATH);
    ((ConfigModeProc *)PROC)->W.DRAW_PROC = (Proc802B0BB8 *)AutoCall((void *)ConfigDraw, (sptr)PROC);
    ProcWake((Proc802B0BB8 *)PROC);
  }
}

// makes an arrow of the scroll bar, for a side as in STEP_UP
#define MAKE_ARROW(ARROW, NEW, SIDE, Y) \
  NEW = __nw__FUl(sizeof(Arrow80057BE4)); \
  if (NEW != NULL) { \
    NEW = SideArrowConstruct((Arrow80057BE4 *)NEW, SIDE); \
  } \
  ARROW = NEW; \
  SideArrowSetPlace(ARROW, 554, Y); \
  SideArrowSetJumps(ARROW, 0); \
  SideArrowSetSmall(ARROW, 1); \
  SideArrowSetDepth(ARROW, 130.0f);

// the last row, the archive, is only there when the game has been won before
void ConfigInit(ConfigModeProc *PROC) {
  struct {
    u8 PATH[0x40];
  } FILE;
  int i;
  void *NEW;

  LanguagePath((char *)&FILE, "window/", "configmode.cms");
  PROC->W.DRAW_FLAGS = 0;
  PROC->W.STATE = 0;
  PROC->W.F34 = 0;
  PROC->W.HAND_TICKS_LEFT = 0;
  PROC->W.TOP = 0;
  PROC->W.SCROLL = 0.0f;
  PROC->W.SELECTION = 0;
  PROC->W.HAND_TICKS_LEFT = 0;
  PROC->W.PHASE = 0.0f;
  PROC->W.X = HAND_X;
  PROC->W.Y = HAND_Y;
  for (i = 0; i < PORT_CONFIG_ROWS; i++) {
    PORT_CONFIG_ENTRIES(PROC)[i].ENABLED = 1;
  }
  if (SystemIsFinished(&SYSTEM_RECORD) == 0) {
    PROC->W.ITEM_COUNT = PORT_CONFIG_ROWS - 1;
    PORT_CONFIG_ENTRIES(PROC)[PORT_CONFIG_ROWS - 1].ENABLED = 0;
  } else {
    PROC->W.ITEM_COUNT = PORT_CONFIG_ROWS;
  }
  ConfigLoad(PROC);
  MAKE_ARROW(PROC->W.UP, NEW, 8, 126)
  MAKE_ARROW(PROC->W.DOWN, NEW, 4, 374)
  CachePreload(&FILE);
  PROC->W.CLEANED = 0;
  PROC->W.TEXTURES = 0;
}

// a flag of the screen is the opposite of the bit that is saved
#define STORE_FLAG(FLAG, OPTION) \
  if (PROC->W.FLAGS & FLAG) { \
    STATE->OPT.F.OPTION = 0; \
  } else { \
    STATE->OPT.F.OPTION = 1; \
  }

// puts the settings of the screen into the state of the game
void ConfigStore(ConfigModeProc *PROC) {
  Glb8033A708 *STATE = &lbl_8033A708;
  STATE->OPT.F.ANIMATION = PROC->W.ANIMATION;
  STORE_FLAG(FLAG_BATTLE_CAMERA, SIDE_CAMERA)
  STATE->OPT.F.GAME_SPEED = PROC->W.GAME_SPEED;
  STATE->OPT.F.TEXT_SPEED = PROC->W.TEXT_SPEED;
  STATE->GRID_ALPHA = PROC->W.GRID;
  STORE_FLAG(FLAG_TERRAIN_WINDOW, TERRAIN_WINDOW_OFF)
  STORE_FLAG(FLAG_UNIT_WINDOW, UNIT_WINDOW_OFF)
  STORE_FLAG(FLAG_LOST_1, OPT_F)
  STATE->OPT.F.COMBAT_WINDOW = PROC->W.COMBAT_WINDOW;
  STORE_FLAG(FLAG_LOST_2, OPT_H)
  STORE_FLAG(FLAG_LOST_3, OPT_I)
  STATE->OPT.F.CONTROL_INFO = PROC->W.CONTROL_INFO;
  STORE_FLAG(FLAG_LESSONS, LESSONS_OFF)
  STORE_FLAG(FLAG_CAMERA_UP_DOWN, CAMERA_UP_DOWN_SWAPPED)
  STORE_FLAG(FLAG_CAMERA_LEFT_RIGHT, CAMERA_LEFT_RIGHT_SWAPPED)
  STORE_FLAG(FLAG_AUTO_CURSOR, AUTO_CURSOR_OFF)
  STORE_FLAG(FLAG_AUTO_TURN_END, AUTO_TURN_END_OFF)
  STORE_FLAG(FLAG_UNIT_DIRECTION, UNITS_KEEP_DIRECTION)
  STORE_FLAG(FLAG_TALK_SOUND, TALK_SOUND_OFF)
  STATE->OPT.F.SOUND_OUTPUT = PROC->W.SOUND_OUTPUT;
  STATE->MUSIC_VOLUME = PROC->W.MUSIC_VOLUME;
  STATE->EFFECT_VOLUME = PROC->W.EFFECT_VOLUME;
  STORE_FLAG(FLAG_RUMBLE, RUMBLE_OFF)
  STORE_FLAG(FLAG_ARCHIVES, ARCHIVES_OFF)
}

#define LOAD_FLAG(FLAG, OPTION) \
  if (!STATE->OPT.F.OPTION) { \
    PROC->W.FLAGS |= FLAG; \
  }

// takes them from there. the pad always rumbles while the screen is open, to try it
void ConfigLoad(ConfigModeProc *PROC) {
  Glb8033A708 *STATE = &lbl_8033A708;
  PROC->W.FLAGS = 0;
  PROC->W.ANIMATION = STATE->OPT.F.ANIMATION;
  LOAD_FLAG(FLAG_BATTLE_CAMERA, SIDE_CAMERA)
  PROC->W.GAME_SPEED = STATE->OPT.F.GAME_SPEED;
  PROC->W.TEXT_SPEED = STATE->OPT.F.TEXT_SPEED;
  PROC->W.GRID = STATE->GRID_ALPHA;
  LOAD_FLAG(FLAG_TERRAIN_WINDOW, TERRAIN_WINDOW_OFF)
  LOAD_FLAG(FLAG_UNIT_WINDOW, UNIT_WINDOW_OFF)
  LOAD_FLAG(FLAG_LOST_1, OPT_F)
  PROC->W.COMBAT_WINDOW = STATE->OPT.F.COMBAT_WINDOW;
  LOAD_FLAG(FLAG_LOST_2, OPT_H)
  LOAD_FLAG(FLAG_LOST_3, OPT_I)
  PROC->W.CONTROL_INFO = STATE->OPT.F.CONTROL_INFO;
  LOAD_FLAG(FLAG_LESSONS, LESSONS_OFF)
  LOAD_FLAG(FLAG_CAMERA_UP_DOWN, CAMERA_UP_DOWN_SWAPPED)
  LOAD_FLAG(FLAG_CAMERA_LEFT_RIGHT, CAMERA_LEFT_RIGHT_SWAPPED)
  LOAD_FLAG(FLAG_AUTO_CURSOR, AUTO_CURSOR_OFF)
  LOAD_FLAG(FLAG_AUTO_TURN_END, AUTO_TURN_END_OFF)
  LOAD_FLAG(FLAG_UNIT_DIRECTION, UNITS_KEEP_DIRECTION)
  LOAD_FLAG(FLAG_TALK_SOUND, TALK_SOUND_OFF)
  PROC->W.SOUND_OUTPUT = STATE->OPT.F.SOUND_OUTPUT;
  PROC->W.MUSIC_VOLUME = STATE->MUSIC_VOLUME;
  PROC->W.EFFECT_VOLUME = STATE->EFFECT_VOLUME;
  LOAD_FLAG(FLAG_RUMBLE, RUMBLE_OFF)
  LOAD_FLAG(FLAG_ARCHIVES, ARCHIVES_OFF)
  STATE->OPT.F.RUMBLE_OFF = 0;
}

#pragma opt_common_subs off
// draws the handle of the scroll bar, which goes 152 pixels down from the first row to the last
void ConfigDrawScrollBar(ConfigModeProc *PROC) {
  s32 Y;

  Y = (s32)(152.0f * (((f32)PROC->W.TOP - PROC->W.SCROLL) / (f32)(PROC->W.ITEM_COUNT - VISIBLE_ROWS)));
  draw_picture(PROC, PICTURE_BAR_TOP, 549.0f, Y + 136, 0xFF);
  draw_picture_part(PROC, PICTURE_BAR_MIDDLE, 549.0f, Y + 140, 16.0f, 62.0f);
  draw_picture(PROC, PICTURE_BAR_BOTTOM, 549.0f, Y + 202, 0xFF);
}

// one of the choices of a row, the one that counts pulses in green
#define CHOICE(IS_ON, X, LABEL) \
  TextQueueStyled(X, Y, (IS_ON) ? TEXT_DEEP_GREEN_PULSING : TEXT_WHITE, 0, 0, MessageGet(LABEL), 1.0f, 0.0f);

#define FLAG_CHOICES(FLAG, FIRST, SECOND_X, SECOND) \
  CHOICE(PROC->W.FLAGS & FLAG, CHOICES_X, FIRST) \
  CHOICE(!(PROC->W.FLAGS & FLAG), right_of(CHOICES_X, SECOND_X), SECOND)

// draws the frame of a slider. the one of the grid has its locals in another order
#define SLIDER_FRAME(NAME, LOCALS) \
static inline void NAME(ConfigModeProc *PROC, f32 X, f32 Y, f32 SCALE, f32 U, f32 V) { \
  GXColor COLOR; \
  ResFixA *HEADER; \
  LOCALS \
 \
  HEADER = picture_header(PROC->W.TEXTURES, PICTURE_SLIDER); \
  HEIGHT = HEADER->height * SCALE; \
  WIDTH = HEADER->width * SCALE; \
  COLOR = *TextColorGet(TEXT_WHITE); \
  Gfx2DStateBegin(); \
  Gfx2DStatePicture(PROC->W.TEXTURES, PICTURE_SLIDER, 0x11); \
  Gfx2DStateEnd(); \
  Gfx2DBeginDraw(1); \
  TOP = 8.0f + Y; \
  Gfx2DSetCorner1(X, TOP, U, V); \
  Gfx2DSetCorner2(X + WIDTH, TOP + HEIGHT, U + WIDTH, V + HEIGHT); \
  finish_quad(&COLOR, 0xFF); \
}

SLIDER_FRAME(draw_slider_frame, f32 HEIGHT; f32 WIDTH; f32 TOP;)
SLIDER_FRAME(draw_grid_slider_frame, f32 TOP; f32 HEIGHT; f32 WIDTH;)

// draws a slider, VALUE goes from 0 to 100
#define SLIDER(VALUE, DRAW_FRAME) { \
  GXColor FILL_COLOR; \
  f32 TOP; \
  f32 LEFT; \
  f32 FILL; \
  DRAW_FRAME(PROC, CHOICES_X, Y, 1.0f, 0.0f, 0.0f); \
  move_depth(-1.0f); \
  FILL = (VALUE) * 208 / 100; \
  FILL_COLOR = *TextColorGet(TEXT_WHITE); \
  Gfx2DStateBegin(); \
  Gfx2DStatePicture(PROC->W.TEXTURES, PICTURE_SLIDER_FILL, 0x11); \
  Gfx2DStateEnd(); \
  Gfx2DBeginDraw(1); \
  LEFT = 3.0f + CHOICES_X; \
  TOP = 11.0f + Y; \
  Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f); \
  Gfx2DSetCorner2(LEFT + FILL, right_of(TOP, 16.0f), right_of(0.0f, FILL), 16.0f); \
  finish_quad(&FILL_COLOR, 0xFF); \
  move_depth(1.0f); \
}

// draws a row: its name and its choices. where a choice begins depends on the words of the language
void ConfigDrawRow(ConfigModeProc *PROC, u32 INDEX, f32 X, f32 Y) {
  f32 CHOICES_X;
  f32 LAST;
  f32 SECOND;
  f32 THIRD;

  const ConfigEntry *ENTRY = &PORT_CONFIG_ENTRIES(PROC)[INDEX];
  PORT_CONFIG_DRAW_ROW(PROC, INDEX, X, Y)
  CHOICES_X = 238.0f + X;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  TextQueueStyled(18.0f + X, Y, TEXT_WHITE, 0, 0, MessageGet(ENTRY->NAME), 1.0f, 0.0f);
  switch (PORT_CONFIG_ROW(PROC, INDEX)) {
  case CONFIG_ANIMATION:
    CHOICE(PROC->W.ANIMATION == ANIMATION_ON, CHOICES_X, "MCFG_ON")
    CHOICE(PROC->W.ANIMATION == ANIMATION_OFF, right_of(CHOICES_X, 50.0f), "MCFG_OFF")
    CHOICE(PROC->W.ANIMATION == ANIMATION_BY_UNIT, right_of(CHOICES_X, 100.0f), "MCFG_IDENT")
    break;
  case CONFIG_BATTLE_CAMERA:
    if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
      LAST = 60.0f;
    } else {
      LAST = 100.0f;
    }
    FLAG_CHOICES(FLAG_BATTLE_CAMERA, "MCFG_NORMAL_2", LAST, "MCFG_HORIZON")
    break;
  case CONFIG_GAME_SPEED:
    if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
      LAST = 60.0f;
    } else {
      LAST = 100.0f;
    }
    CHOICE(PROC->W.GAME_SPEED == 0, CHOICES_X, "MCFG_NORMAL")
    CHOICE(PROC->W.GAME_SPEED == 1, right_of(CHOICES_X, LAST), "MCFG_FAST")
    break;
  case CONFIG_TEXT_SPEED:
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      SECOND = 60.0f;
      THIRD = 120.0f;
      LAST = 180.0f;
      break;
    case LANGUAGE_ENGLISH:
      SECOND = 58.0f;
      THIRD = 140.0f;
      LAST = 196.0f;
      break;
    case LANGUAGE_GERMAN:
      SECOND = 50.0f;
      THIRD = 144.0f;
      LAST = 196.0f;
      break;
    case LANGUAGE_FRENCH:
      SECOND = 59.0f;
      THIRD = 146.0f;
      LAST = 208.0f;
      break;
    case LANGUAGE_SPANISH:
      SECOND = 60.0f;
      THIRD = 136.0f;
      LAST = 196.0f;
      break;
    case LANGUAGE_ITALIAN:
      SECOND = 60.0f;
      THIRD = 140.0f;
      LAST = 196.0f;
      break;
    }
    CHOICE(PROC->W.TEXT_SPEED == 0, CHOICES_X, "MCFG_SLOW")
    CHOICE(PROC->W.TEXT_SPEED == 1, right_of(CHOICES_X, SECOND), "MCFG_NORMAL")
    CHOICE(PROC->W.TEXT_SPEED == 2, right_of(CHOICES_X, THIRD), "MCFG_FAST")
    CHOICE(PROC->W.TEXT_SPEED == 3, right_of(CHOICES_X, LAST), "MCFG_MAXSPEED")
    break;
  case CONFIG_GRID:
    SLIDER(PROC->W.GRID, draw_grid_slider_frame)
    break;
  case CONFIG_TERRAIN_WINDOW:
    FLAG_CHOICES(FLAG_TERRAIN_WINDOW, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  case CONFIG_UNIT_WINDOW:
    FLAG_CHOICES(FLAG_UNIT_WINDOW, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  case CONFIG_COMBAT_WINDOW:
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      LAST = 60.0f;
      SECOND = 120.0f;
      break;
    case LANGUAGE_GERMAN:
      LAST = 96.0f;
      SECOND = 200.0f;
      break;
    case LANGUAGE_FRENCH:
      LAST = 95.0f;
      SECOND = 200.0f;
      break;
    case LANGUAGE_SPANISH:
      LAST = 100.0f;
      SECOND = 200.0f;
      break;
    default:
      LAST = 90.0f;
      SECOND = 180.0f;
      break;
    }
    CHOICE(PROC->W.COMBAT_WINDOW == COMBAT_WINDOW_SIMPLE, CHOICES_X, "MCFG_SIMPLE")
    CHOICE(PROC->W.COMBAT_WINDOW == COMBAT_WINDOW_DETAILED, right_of(CHOICES_X, LAST), "MCFG_DETAIL")
    CHOICE(PROC->W.COMBAT_WINDOW == COMBAT_WINDOW_OFF, right_of(CHOICES_X, SECOND), "MCFG_OFF")
    break;
  case CONFIG_CONTROL_INFO:
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      LAST = 110.0f;
      SECOND = 160.0f;
      break;
    case LANGUAGE_GERMAN:
      LAST = 96.0f;
      SECOND = 200.0f;
      break;
    case LANGUAGE_FRENCH:
      LAST = 95.0f;
      SECOND = 200.0f;
      break;
    case LANGUAGE_SPANISH:
      LAST = 100.0f;
      SECOND = 200.0f;
      break;
    default:
      LAST = 90.0f;
      SECOND = 180.0f;
      break;
    }
    CHOICE(PROC->W.CONTROL_INFO == 0, CHOICES_X, "MCFG_WINDOW")
    CHOICE(PROC->W.CONTROL_INFO == 1, right_of(CHOICES_X, LAST), "MCFG_CAPTION")
    CHOICE(PROC->W.CONTROL_INFO == 2, right_of(CHOICES_X, SECOND), "MCFG_OFF")
    break;
  case CONFIG_LESSONS:
    FLAG_CHOICES(FLAG_LESSONS, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  case CONFIG_CAMERA_UP_DOWN:
    FLAG_CHOICES(FLAG_CAMERA_UP_DOWN, "MCFG_NORMAL_E", 95.0f, "MCFG_REVERSE")
    break;
  case CONFIG_CAMERA_LEFT_RIGHT:
    FLAG_CHOICES(FLAG_CAMERA_LEFT_RIGHT, "MCFG_NORMAL_E", 95.0f, "MCFG_REVERSE")
    break;
  case CONFIG_SCREEN:
    TextQueueStyled(CHOICES_X, Y, TEXT_WHITE, 0, 0, MessageGet("MCFG_ADJUST_A"), 1.0f, 0.0f);
    break;
  case CONFIG_AUTO_CURSOR:
    FLAG_CHOICES(FLAG_AUTO_CURSOR, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  case CONFIG_AUTO_TURN_END:
    FLAG_CHOICES(FLAG_AUTO_TURN_END, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  case CONFIG_UNIT_DIRECTION:
    FLAG_CHOICES(FLAG_UNIT_DIRECTION, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  case CONFIG_TALK_SOUND:
    FLAG_CHOICES(FLAG_TALK_SOUND, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  case CONFIG_SOUND_OUTPUT:
    CHOICE(PROC->W.SOUND_OUTPUT == 0, CHOICES_X, "MCFG_MONO")
    CHOICE(PROC->W.SOUND_OUTPUT == 1, right_of(CHOICES_X, 84.0f), "MCFG_STEREO")
    CHOICE(PROC->W.SOUND_OUTPUT == 2, right_of(CHOICES_X, 168.0f), "MCFG_SURROUND")
    break;
  case CONFIG_MUSIC:
    SLIDER(PROC->W.MUSIC_VOLUME, draw_slider_frame)
    break;
  case CONFIG_EFFECTS:
    SLIDER(PROC->W.EFFECT_VOLUME, draw_slider_frame)
    break;
  case CONFIG_RUMBLE:
    FLAG_CHOICES(FLAG_RUMBLE, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  case CONFIG_ARCHIVES:
    FLAG_CHOICES(FLAG_ARCHIVES, "MCFG_ON", 60.0f, "MCFG_OFF")
    break;
  }
}

#pragma opt_common_subs on
// draws the rows. while they scroll the next row at both ends shows in part, cut off at the frame
void ConfigDrawRows(ConfigModeProc *PROC) {
  extern void ConfigSetClip(void *UNUSED, RectXYWH16 *CLIP);
  s32 i;
  s32 ROW;

  if (!lbl_803764D0) {
    lbl_803764D0 = 1;
  }
  ConfigClip.x = 48;
  ConfigClip.y = 128;
  ConfigClip.w = 520;
  ConfigClip.h = 254;
  if (PROC->W.SCROLL > 0.0f) {
    PROC->W.SCROLL -= 0.25f;
    if (PROC->W.SCROLL < 0.0f) {
      PROC->W.SCROLL = 0.0f;
    }
  }
  if (PROC->W.SCROLL < 0.0f) {
    PROC->W.SCROLL += 0.25f;
    if (PROC->W.SCROLL > 0.0f) {
      PROC->W.SCROLL = 0.0f;
    }
  }
  Gfx2DStateBegin();
#ifdef __MWERKS__
  Gfx2DStateSetCall(ConfigSetClip, &ConfigClip);
#else
  port_gfx2d_state_action(port_gfx2d_801B0358, &ConfigClip);
#endif
  Gfx2DStateEnd();
  for (i = 0; i < VISIBLE_ROWS + 2; i++) {
    ROW = PROC->W.TOP + i - 1;
    if (ROW >= 0 && ROW < PROC->W.ITEM_COUNT && PORT_CONFIG_ENTRIES(PROC)[ROW].ENABLED == 1) {
      ConfigDrawRow(PROC, ROW, 48.0f, 32.0f * PROC->W.SCROLL + (32.0f * i + 95.0f));
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}

#pragma opt_common_subs off
// draws the frame with the list in it
void ConfigDrawList(ConfigModeProc *PROC) {
  move_depth(-1.0f);
  draw_picture(PROC, PICTURE_TOP_LEFT_SHADE, 32.0f, 108.0f, 0xDF);
  move_depth(-1.0f);
  draw_picture(PROC, PICTURE_TOP_LEFT, 32.0f, 107.0f, 0xFF);
  draw_picture_part(PROC, PICTURE_TOP, 68.0f, 108.0f, 474.0f, 8.0f);
  draw_picture(PROC, PICTURE_TOP_RIGHT, 542.0f, 108.0f, 0xFF);
  draw_picture(PROC, PICTURE_BOTTOM_LEFT, 30.0f, 373.0f, 0xFF);
  draw_picture_part(PROC, PICTURE_BOTTOM, 64.0f, 390.0f, 476.0f, 8.0f);
  draw_picture(PROC, PICTURE_BOTTOM_RIGHT, 540.0f, 373.0f, 0xFF);
  draw_picture_part(PROC, PICTURE_LEFT, 32.0f, 124.0f, 8.0f, 258.0f);
  draw_picture_part(PROC, PICTURE_RIGHT, 575.0f, 124.0f, 8.0f, 258.0f);
  ConfigDrawRows(PROC);
  ConfigDrawScrollBar(PROC);
  move_depth(2.0f);
}

static inline f32 full_size(void) {
  return 1.0f;
}

// a picture in its own size with its right edge at RIGHT, and with U1 and U2 for its sides
#define DRAW_PICTURE(COLOR, PICTURES, PICTURE, X, Y, U1, RIGHT, U2, V2) \
  { \
    ResFixA *HEADER = picture_header(PICTURES, PICTURE); \
    HEIGHT = HEADER->height * full_size(); \
    WIDTH = HEADER->width * full_size(); \
    COLOR = *TextColorGet(TEXT_WHITE); \
    Gfx2DStateBegin(); \
    Gfx2DStatePicture(PICTURES, PICTURE, 0x11); \
    Gfx2DStateEnd(); \
    Gfx2DBeginDraw(1); \
    Gfx2DSetCorner1(X, Y, U1, 0.0f); \
    EDGE = RIGHT; \
    Gfx2DSetCorner2(EDGE, Y + HEIGHT, U2, V2); \
    finish_quad(&COLOR, 0xFF); \
  }

// draws the title and the help line of the row the hand is on. its box is one picture and the same mirrored
void ConfigDrawTitle(ConfigModeProc *PROC) {
  GXColor TITLE_COLOR;
  GXColor LEFT_COLOR;
  GXColor RIGHT_COLOR;
  f32 HEIGHT;
  f32 WIDTH;
  f32 EDGE;

  move_depth(-2.0f);
  DRAW_PICTURE(TITLE_COLOR, PORT_CONFIG_PLAQUE(PROC), PICTURE_TITLE, 23.0f, 18.0f, 0.0f, 23.0f + WIDTH, right_of(0.0f, WIDTH), right_of(0.0f, HEIGHT))
  PORT_CONFIG_DRAW_TITLE(PROC)
  move_depth(2.0f);
  move_depth(-1.0f);
  DRAW_PICTURE(LEFT_COLOR, PROC->W.TEXTURES, PICTURE_HELP, 0.0f, 47.0f, 0.0f, right_of(0.0f, WIDTH), EDGE, right_of(0.0f, HEIGHT))
  DRAW_PICTURE(RIGHT_COLOR, PROC->W.TEXTURES, PICTURE_HELP, 304.0f, 47.0f, right_of(0.0f, WIDTH), 304.0f + WIDTH, 0.0f, right_of(0.0f, HEIGHT))
  move_depth(-1.0f);
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  TextQueueStyled(100, 61, TEXT_BLACK, 0, 0, MessageGet(PORT_CONFIG_ENTRIES(PROC)[PROC->W.SELECTION].HELP), 1.0f, 0.0f);
  move_depth(2.0f);
}

// draws the screen on every tick, the frame first, then the hints at the bottom, the hand and the glow of its row
void ConfigDraw(ConfigModeProc *PROC) {
  char HINTS[0x80];

  if (PROC->W.DRAW_FLAGS & CONFIG_HIDDEN) {
    return;
  }
  // nothing reads it
  PROC->W.PHASE += 0.1f;
  if (PROC->W.PHASE >= 6.283184f) {
    PROC->W.PHASE -= 6.283184f;
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateTransform(0.0f, 0.0f, 140.0f, 1.0f);
  Gfx2DStateEnd();
  ConfigDrawTitle(PROC);
  ConfigDrawList(PROC);
  strcpy(HINTS, MessageGet("MCFG_SELE_ITEMS"));
  strcat(HINTS, "\201@");
  strcat(HINTS, MessageGet("MCFG_SELE_CONTENTS"));
  strcat(HINTS, "\201@");
  strcat(HINTS, MessageGet("MCFG_RETURN"));
  DrawHintLine(HINTS, 0);
  if (PROC->W.HAND_TICKS_LEFT) {
    s32 TICK;
    PROC->W.HAND_TICKS_LEFT--;
    TICK = HAND_TICKS - PROC->W.HAND_TICKS_LEFT;
    PROC->W.X = Ease(4, PROC->W.X0, PROC->W.X1, TICK, 4.0f);
    PROC->W.Y = Ease(4, PROC->W.Y0, PROC->W.Y1, TICK, 4.0f);
  }
  move_depth(-10.0f);
  DrawMovingHand(PROC->W.X + 28, PROC->W.Y + 3, 1);
  move_depth(10.0f);
  move_depth(-1.5f);
  DrawMenuGlow(PROC->W.X + 145, PROC->W.Y + 13, 230, 24, 25, 75, 1);
  move_depth(1.5f);
  if (PROC->W.TOP == 0) {
    SideArrowSetShown(PROC->W.UP, 0);
  } else {
    SideArrowSetShown(PROC->W.UP, 1);
  }
  if (PROC->W.TOP == PROC->W.ITEM_COUNT - VISIBLE_ROWS) {
    SideArrowSetShown(PROC->W.DOWN, 0);
  } else {
    SideArrowSetShown(PROC->W.DOWN, 1);
  }
  SideArrowDraw(PROC->W.UP);
  SideArrowDraw(PROC->W.DOWN);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}

// what the 2d queue calls to cut off the rows
void ConfigSetClip(void *UNUSED, RectXYWH16 *CLIP) {
  PORT_SCISSOR_2D(CLIP->x, CLIP->y, CLIP->w, CLIP->h);
}

#ifndef __MWERKS__
void port_gfx2d_801B0358(void *ARGUMENT) {
  ConfigSetClip(NULL, (RectXYWH16 *)ARGUMENT);
}
#endif

#pragma push
// a virtual call needs c++
#pragma cplusplus on
#include "game/menu/vslots7.h"
#include "game/proto/map_functions.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/proto/fade.h"
#include "game/proto/video.h"
#pragma force_active on
extern "C" void CallV6(VSlots7 *OBJECT) {
  OBJECT->v6();
}
#pragma pop
