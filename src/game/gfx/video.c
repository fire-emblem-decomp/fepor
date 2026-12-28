#include "m2c/m2c_prelude.h"
#ifdef PORT_AURORA
#include "game/port_boot.h"
#include "game/port_video.h"
#define GXCopyDisp fepor_copy_display
#endif
#include "game/gfx/texture_palette.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/gfx/screen_adjust_work.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/gfx/display_flags.h"
#include "game/gfx/display_modes.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/port_button_icons.h"
#include "game/port_wide.h"
#include "game/text/text_colors.h"
#include "game/gfx/vfilter7.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/file_cache.h"
#include "game/proto/demo_init.h"
#include "game/proto/texture_image.h"
#include "game/proto/sound_manager.h"
#include "game/proto/video.h"
#include "game/proto/memory_card.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#include "game/proto/Prim2D.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the picture on the television: the screen of the options that moves it and makes it brighter (VIAdjustmentProc), and the start of
// the video output

// the strings of the file and those before it, in the original's order. the function itself is stripped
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
  P[16] = "\202\310\202\265";
  P[17] = "\203v\203\214\203C\203\204\201[";
  P[18] = "\202b\202o";
  P[19] = "window/monitor.cms";
  P[20] = "window/monitor_en.cms";
  P[21] = "window/monitor_de.cms";
  P[22] = "window/monitor_fr.cms";
  P[23] = "window/monitor_es.cms";
  P[24] = "window/monitor_it.cms";
  P[25] = "VIAdjustmentProc";
  P[26] = "\201{";
  P[27] = "\201|";
  P[28] = "SFX_SYS_SCREEN_YOKO1";
  P[29] = "SFX_SYS_SCREEN_TATE1";
  P[30] = "SFX_SYS_SCREEN_BRIGHT1";
  P[31] = "SFX_SYS_SELECT1";
  P[32] = "SFX_SYS_CANCEL1";
  P[33] = "video.cpp";
  P[34] = "DisplayInit: invalide TV format";
}

#ifdef PORT_GAME_SDK
typedef struct {
  u32 viTVmode;
  u16 fbWidth;
  u16 efbHeight;
  u16 xfbHeight;
  u16 viXOrigin;
  u16 viYOrigin;
  u16 viWidth;
  u16 viHeight;
  u32 xFBmode;
  u8 field_rendering;
  u8 aa;
  u8 sample_pattern[12][2];
  u8 vfilter[7];
} GXRenderModeObj;
#endif

// how far the picture can be moved, and how bright it can be. the brightness is the sum of the filter that makes a line of the
// television out of seven of the picture
#define SCREEN_X_LIMIT 20
#define SCREEN_Y_LIMIT 15
#define SCREEN_DARKEST 14
#define SCREEN_BRIGHTEST 114
#define SCREEN_NORMAL_BRIGHTNESS 64

extern "C" {
// where the picture is without the setting, -1 as long as it isn't known
extern s16 lbl_80375138;
extern s16 lbl_8037513A;
// the settings
extern s8 lbl_8037513C;
extern s8 lbl_80376560;
extern s8 lbl_80376561;
// the modes of the televisions, as words
extern u32 lbl_802A23A0[];
extern u32 lbl_802A23DC[];
extern u32 lbl_802A2418[];
extern u32 lbl_802A2454[];
extern u32 lbl_802A2490[];
extern char *lbl_802A24CC[];
extern ProcWord ScreenAdjustScript[];
// an empty filter
extern const u32 lbl_8037AA1C;
extern const u16 lbl_8037AA20;
extern const u8 lbl_8037AA22;
// black
extern const GXColor lbl_8037AA18;
// 1.0f, 0.0f, 0.25f and 3.0f
extern const f32 lbl_80379878;
extern const f32 lbl_80379898;
extern const f32 lbl_80379880;
extern const f32 lbl_80379884;
u32 OSGetResetCode(void);
char *itoa(s32 VALUE, char *TEXT, s32 BASE);
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
long labs(long VALUE);
void *memcpy(void *TO, const void *FROM, u32 SIZE);
void OSPanic(const char *FILE, int LINE, const char *MESSAGE, ...);
void VIInit(void);
void VIConfigure(void *MODE);
u32 VIGetTvFormat(void);
void GXFlush(void);
void GXCopyDisp(void *BUFFER, u8 CLEAR);
void GXSetCopyClear(GXColor COLOR, u32 DEPTH);
void GXSetCopyFilter(u8 ANTIALIAS, const u8 PATTERN[12][2], u8 IS_ON, const u8 FILTER[7]);
u16 GXGetTexObjHeight(TexObj *TEXTURE);
u16 GXGetTexObjWidth(TexObj *TEXTURE);
#endif
#ifdef __MWERKS__
void DemoInit(void *MODE);
void *__nw__FUl(u32 SIZE);
#else
void DemoInit(GXRenderModeObj *MODE);
#endif
}

// the brightness is shared out: the three lines in the middle get one part and the four around them the rest, in whole numbers
static inline void split_four(u8 **WEIGHT, u16 SUM) {
  s32 i;
  for (i = 0; i < 4; (*WEIGHT)++, i++) {
    if (i < SUM % 4) {
      **WEIGHT = (s32)(SUM * lbl_80379880 + lbl_80379878);
    } else {
      **WEIGHT = (s32)(SUM * lbl_80379880);
    }
  }
}

static inline void set_filter(GXRenderModeObj *MODE, const u8 *OUTER, const u8 *INNER) {
  VFilter7 FILTER;
  FILTER.PARTS.WORD = lbl_8037AA1C;
  FILTER.PARTS.HALF = lbl_8037AA20;
  FILTER.PARTS.BYTE = lbl_8037AA22;
  FILTER.BYTES[0] = OUTER[2];
  FILTER.BYTES[1] = OUTER[0];
  FILTER.BYTES[2] = INNER[1];
  FILTER.BYTES[3] = INNER[0];
  FILTER.BYTES[4] = INNER[2];
  FILTER.BYTES[5] = OUTER[1];
  FILTER.BYTES[6] = OUTER[3];
  GXSetCopyFilter(MODE->aa, MODE->sample_pattern, 1, FILTER.BYTES);
  memcpy(MODE->vfilter, FILTER.BYTES, sizeof(MODE->vfilter));
}

#pragma use_lmw_stmw on
extern "C" {
#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
// takes the three settings and gives them to the display
void ScreenSetAdjustment(s32 X, s32 Y, s32 BRIGHTNESS) {
  u8 OUTER[4];
  u8 INNER[3];
  u16 REST;
  u8 *OUTER_WEIGHT;
  GXRenderModeObj *MODE;
  f32 SHARE;
  s32 SHARP;
  s32 SHARP_SUM;
  s32 i;
  u8 *INNER_WEIGHT;

  MODE = (GXRenderModeObj *)DemoGetRenderMode();
  if (lbl_80375138 < 0 || lbl_8037513A < 0) {
    lbl_80375138 = MODE->viXOrigin;
    lbl_8037513A = MODE->viYOrigin;
  }
  lbl_80376560 = X;
  lbl_80376561 = Y;
  lbl_8037513C = BRIGHTNESS;
  PerfForgetFifo();
  MODE = (GXRenderModeObj *)DemoGetRenderMode();
  MODE->viXOrigin = lbl_80375138 + lbl_80376560;
  MODE->viYOrigin = lbl_8037513A + lbl_80376561;
  VIConfigure(MODE);
  // a progressive picture has nothing to smooth
  if (lbl_80376554 & DISPLAY_PROGRESSIVE) {
    SHARE = 1.0f;
  } else {
    SHARE = 0.5f;
  }
  SHARP = (s32)(lbl_8037513C * SHARE);
  SHARP_SUM = SHARP & 0xFFFF;
  REST = lbl_8037513C - SHARP_SUM;
  OUTER_WEIGHT = OUTER;
  split_four(&OUTER_WEIGHT, REST);
  INNER_WEIGHT = INNER;
  for (i = 0; i < 3; INNER_WEIGHT++, i++) {
    if (i < SHARP_SUM % 3) {
      *INNER_WEIGHT = (s32)(lbl_80379878 + (u16)SHARP / lbl_80379884);
    } else {
      *INNER_WEIGHT = (s32)((u16)SHARP / lbl_80379884);
    }
  }
  set_filter(MODE, OUTER, INNER);
  GXFlush();
}
#pragma pop

sptr ScreenAdjustOpenAndWait(sptr PARENT);
void ScreenAdjustConstruct(uptr PROC);
VIAdjustmentProc *ScreenAdjustInit(VIAdjustmentProc *PROC);

// opens the screen
void ScreenAdjustOpen(void *PARENT) {
  ScreenAdjustOpenAndWait((sptr)PARENT);
}

sptr ScreenAdjustOpenAndWait(sptr PARENT) {
  sptr PROC = (sptr)ProcStartBlocking(ScreenAdjustScript, (Proc802B0BB8 *)PARENT);
  ScreenAdjustConstruct(PROC);
  return PROC;
}

void ScreenAdjustConstruct(uptr PROC) {
  if (PROC != 0U) {
    ScreenAdjustInit((VIAdjustmentProc *)PROC);
  }
}
}

static inline void place_arrow(V8029F5E0 *ARROW, s16 X, s16 Y) {
  ARROW->set_position(X, Y, 0);
}

extern "C" {
// the constructor of its work area
VIAdjustmentProc *ScreenAdjustInit(VIAdjustmentProc *PROC) {
  PROC->W.PALETTE = 0;
  PROC->W.DIRTY = 0;
  PROC->W.BUTTONS[ARROW_UP] = new V8029F5E0(2, lbl_80379878, lbl_80379898);
  PROC->W.BUTTONS[ARROW_DOWN] = new V8029F5E0(3, lbl_80379878, lbl_80379898);
  PROC->W.BUTTONS[ARROW_LEFT] = new V8029F5E0(0, lbl_80379878, lbl_80379898);
  PROC->W.BUTTONS[ARROW_RIGHT] = new V8029F5E0(1, lbl_80379878, lbl_80379898);
  PROC->W.BUTTONS[ARROW_BRIGHTER] = new V8029F5E0(2, lbl_80379878, lbl_80379898);
  PROC->W.BUTTONS[ARROW_DARKER] = new V8029F5E0(3, lbl_80379878, lbl_80379898);
  place_arrow(PROC->W.BUTTONS[ARROW_UP], 232, 56);
  place_arrow(PROC->W.BUTTONS[ARROW_DOWN], 232, 120);
  place_arrow(PROC->W.BUTTONS[ARROW_LEFT], 184, 168);
  place_arrow(PROC->W.BUTTONS[ARROW_RIGHT], 280, 168);
  place_arrow(PROC->W.BUTTONS[ARROW_BRIGHTER], 232, 248);
  place_arrow(PROC->W.BUTTONS[ARROW_DARKER], 232, 312);
  return PROC;
}

// the end of the screen
void ScreenAdjustClose(VIAdjustmentProc *PROC) {
  if (PROC->W.PALETTE) {
    TexturesReleaseSlot(&PROC->W.PALETTE);
  }
  if (PROC) {
    delete PROC->W.BUTTONS[ARROW_LEFT];
    delete PROC->W.BUTTONS[ARROW_RIGHT];
    delete PROC->W.BUTTONS[ARROW_UP];
    delete PROC->W.BUTTONS[ARROW_DOWN];
    delete PROC->W.BUTTONS[ARROW_BRIGHTER];
    delete PROC->W.BUTTONS[ARROW_DARKER];
  }
}

// loads the picture with the words of the player's language
void ScreenAdjustLoad(void) {
  CachePreload(lbl_802A24CC[(u8)SYSTEM_RECORD.langS]);
}

void ScreenAdjustWaitLoad(Proc802B0BB8 *PROC) {
  if (CacheIsReady(lbl_802A24CC[(u8)SYSTEM_RECORD.lang])) {
    ProcWake(PROC);
  }
}

void ScreenAdjustBegin(VIAdjustmentProc *PROC) {
  VIAdjustmentProc *SCREEN = PROC;
  GXRenderModeObj *MODE;
  s32 i;

  MODE = (GXRenderModeObj *)DemoGetRenderMode();
  if (lbl_80375138 < 0 || lbl_8037513A < 0) {
    lbl_80375138 = MODE->viXOrigin;
    lbl_8037513A = MODE->viYOrigin;
    lbl_8037513C = 0;
    for (i = 0; i < 7; i++) {
      lbl_8037513C += MODE->vfilter[i];
    }
    SCREEN->W.DIRTY = 0;
  }
  TexturesLoadSlot(&SCREEN->W.PALETTE, lbl_802A24CC[(u8)SYSTEM_RECORD.langS]);
}

void ScreenAdjustApply(void);
}

// a part of the picture, the last two are its other corner
struct Rect {
  s16 LEFT;
  s16 TOP;
  s16 RIGHT;
  s16 BOTTOM;
  Rect() {}
  Rect(s16 X0, s16 Y0, s16 X1, s16 Y1) { LEFT = X0; TOP = Y0; RIGHT = X1; BOTTOM = Y1; }
};

static inline void draw_part(s16 X, s16 Y, Rect PART, s16 SHIFT) {
  PART.LEFT += SHIFT;
  PART.RIGHT += SHIFT;
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(X, Y, PART.LEFT, PART.TOP, (s16)(PART.RIGHT - PART.LEFT), (s16)(PART.BOTTOM - PART.TOP));
  Gfx2DEndDraw();
}

// draws a setting with its sign. the digits are beside each other in picture 1
static inline void draw_value(VIAdjustmentProc *PROC, s32 VALUE, s16 Y) {
  s16 WIDTH;
  s16 X;
  Tex TEXTURE;
  s32 LENGTH;
  char *DIGIT;
  Rect ZERO_PART;
  char TEXT[16];

  ZERO_PART.LEFT = 1;
  ZERO_PART.TOP = 1;
  ZERO_PART.RIGHT = 19;
  ZERO_PART.BOTTOM = 31;
  itoa(labs(VALUE), TEXT, 10);
  LENGTH = strlen(TEXT);
  TexturesInitTexObj(PROC->W.PALETTE, &TEXTURE.obj, 1);
  TEXTURE.w = GXGetTexObjWidth(&TEXTURE.obj);
  TEXTURE.h = GXGetTexObjHeight(&TEXTURE.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&TEXTURE.obj, 0x11);
  Gfx2DStateEnd();
  DIGIT = TEXT;
  WIDTH = (u32)(s16)(ZERO_PART.RIGHT - ZERO_PART.LEFT);
  X = 264 - (s16)(LENGTH * WIDTH);
  for (; *(const char *)DIGIT != 0; DIGIT++) {
    draw_part(X, ((48 - (s16)(ZERO_PART.BOTTOM - ZERO_PART.TOP)) >> 1) + Y, ZERO_PART, (*DIGIT - '0') * (WIDTH + 1));
    X += WIDTH;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
  Gfx2DStateEnd();
  {
    s16 TEXT_Y = ((48 - TextLineHeight(-1, 1.0f)) >> 1) + Y;
    // plus and minus
    if (VALUE > 0) {
      TextQueue(200, TEXT_Y, TEXT_GOLD, "\201{");
    } else if (VALUE < 0) {
      TextQueue(200, TEXT_Y, TEXT_GOLD, "\201|");
    }
  }
}

extern "C" {
#pragma push
#pragma opt_common_subs off
#pragma optimization_level 3
// draws the screen, and queues the change of the display first when there is one
void ScreenAdjustDraw(VIAdjustmentProc *PROC) {
  Tex TEXTURE;

  if (PROC->W.DIRTY != 0) {
    Gfx2DStateBegin();
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x410);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
    Gfx2DSetCall((sptr)ScreenAdjustApply, 0);
#else
    port_gfx2d_draw_action(port_gfx2d_801CBEC8, NULL);
#endif
    Gfx2DEndDraw();
    PROC->W.DIRTY = 0;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 10.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  TexturesInitTexObj(PROC->W.PALETTE, &TEXTURE.obj, 0);
  TEXTURE.w = GXGetTexObjWidth(&TEXTURE.obj);
  TEXTURE.h = GXGetTexObjHeight(&TEXTURE.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&TEXTURE.obj, 0x10);
  PORT_WIDE_ART("window/monitor");
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, TEXTURE.w, TEXTURE.h);
  Gfx2DEndDraw();
  PORT_SCREEN_SETTING_BUTTONS()
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateEnd();
  draw_value(PROC, -lbl_80376561, 64);
  draw_value(PROC, lbl_80376560, 144);
  draw_value(PROC, lbl_8037513C - SCREEN_NORMAL_BRIGHTNESS, 256);
  PROC->W.BUTTONS[0]->draw_arrow(0x10);
  PROC->W.BUTTONS[1]->draw_arrow(0x10);
  PROC->W.BUTTONS[2]->draw_arrow(0x10);
  PROC->W.BUTTONS[3]->draw_arrow(0x10);
  PROC->W.BUTTONS[4]->draw_arrow(0x10);
  PROC->W.BUTTONS[5]->draw_arrow(0x10);
}
#pragma pop

#pragma push
#pragma opt_loop_invariants off
// gives the settings to the display, from the drawing queue
void ScreenAdjustApply(void) {
  GXRenderModeObj *MODE;
  u8 INNER[3];
  u8 OUTER[4];
  f32 SHARE;
  s32 BRIGHTNESS;
  u16 SHARP;
  u16 REST;
  s32 ROUNDED_UP;
  s32 i;

  MODE = (GXRenderModeObj *)DemoGetRenderMode();
  MODE->viXOrigin = lbl_80375138 + lbl_80376560;
  MODE->viYOrigin = lbl_8037513A + lbl_80376561;
  VIConfigure(MODE);
  if (lbl_80376554 & DISPLAY_PROGRESSIVE) {
    SHARE = 1.0f;
  } else {
    SHARE = 0.5f;
  }
  BRIGHTNESS = lbl_8037513C;
  SHARP = BRIGHTNESS * SHARE;
  REST = BRIGHTNESS - SHARP;
  ROUNDED_UP = REST % 4;
  for (i = 0; i < 4; i++) {
    if (i < ROUNDED_UP) {
      OUTER[i] = REST * lbl_80379880 + lbl_80379878;
    } else {
      OUTER[i] = REST * lbl_80379880;
    }
  }
  ROUNDED_UP = SHARP % 3;
  for (i = 0; i < 3; i++) {
    if (i < ROUNDED_UP) {
      INNER[i] = lbl_80379878 + SHARP / lbl_80379884;
    } else {
      INNER[i] = SHARP / lbl_80379884;
    }
  }
  set_filter(MODE, OUTER, INNER);
}
#pragma pop

#ifndef __MWERKS__
void port_gfx2d_801CBEC8(void *) {
  ScreenAdjustApply();
}
#endif
}

static inline void press_arrow(VIAdjustmentProc *PROC, V8029F5E0 **ARROW, char *SOUND) {
  V8029F5E0 *PRESSED;
  PROC->W.DIRTY = 1;
  PRESSED = *ARROW;
  PRESSED->JUMP_TICK = 1;
  PRESSED->JUMPS = 0;
  SFXPlay(SOUND, 100);
}

extern "C" {
// the directions move the picture, the c stick makes it brighter or darker. a keeps the settings and b takes those from before
void ScreenAdjustInput(VIAdjustmentProc *PROC) {
  u32 HELD;
  u32 PRESSED;
  u32 REPEATED;
  Pad802F9918 *BUTTONS;
  u32 X;
  u32 BRIGHTNESS;
  BUTTONS = PLAYER_PAD;
  HELD = BUTTONS->held;
  PRESSED = HELD & (BUTTONS->prev ^ HELD);
  REPEATED = BUTTONS->trig;
  X = *(const u8 *)&lbl_80376560;

  if ((s8)X > -SCREEN_X_LIMIT && (REPEATED & PAD_ANY_LEFT)) {
    lbl_80376560 = X - 1;
    press_arrow(PROC, &PROC->W.BUTTONS[ARROW_LEFT], "SFX_SYS_SCREEN_YOKO1");
  } else if ((s8)X < SCREEN_X_LIMIT && (REPEATED & PAD_ANY_RIGHT)) {
    lbl_80376560++;
    press_arrow(PROC, &PROC->W.BUTTONS[ARROW_RIGHT], "SFX_SYS_SCREEN_YOKO1");
  }
  if (lbl_80376561 > -SCREEN_Y_LIMIT && (REPEATED & PAD_ANY_UP)) {
    lbl_80376561--;
    press_arrow(PROC, &PROC->W.BUTTONS[ARROW_UP], "SFX_SYS_SCREEN_TATE1");
  } else if (lbl_80376561 < SCREEN_Y_LIMIT && (REPEATED & PAD_ANY_DOWN)) {
    lbl_80376561++;
    press_arrow(PROC, &PROC->W.BUTTONS[ARROW_DOWN], "SFX_SYS_SCREEN_TATE1");
  }
  if (lbl_8037513C > SCREEN_DARKEST && (REPEATED & PAD_C_DOWN)) {
    lbl_8037513C--;
    press_arrow(PROC, &PROC->W.BUTTONS[ARROW_DARKER], "SFX_SYS_SCREEN_BRIGHT1");
  } else if (lbl_8037513C < SCREEN_BRIGHTEST && (REPEATED & PAD_C_UP)) {
    lbl_8037513C++;
    press_arrow(PROC, &PROC->W.BUTTONS[ARROW_BRIGHTER], "SFX_SYS_SCREEN_BRIGHT1");
  }
  if (PRESSED & PAD_KEY_A) {
    SystemSetScreen(&SYSTEM_RECORD, lbl_80376560, lbl_80376561, lbl_8037513C);
    BRIGHTNESS = *(const u8 *)&lbl_8037513C;
    lbl_8033A708.SCREEN_Y = lbl_80376561;
    lbl_8033A708.SCREEN_X = lbl_80376560;
    *(u8 *)&lbl_8033A708.SCREEN_BRIGHTNESS = BRIGHTNESS;
    SFXPlay("SFX_SYS_SELECT1", 100);
    ProcWake(PROC_OF(PROC));
  } else if (PRESSED & PAD_KEY_B) {
    lbl_80376560 = lbl_8033A708.SCREEN_X;
    lbl_80376561 = lbl_8033A708.SCREEN_Y;
    lbl_8037513C = lbl_8033A708.SCREEN_BRIGHTNESS;
    PROC->W.DIRTY = 1;
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcWake(PROC_OF(PROC));
  }
}
}

// starts in the usual mode, or after a reset in the one the game had, which two bits of the reset code say
static inline void start_display(u32 WAS_USUAL, u32 WAS_BETTER, u32 BETTER_MODE) {
  if ((OSGetResetCode() >> 31) == 0 || (OSGetResetCode() & WAS_USUAL)) {
    DemoInit((GXRenderModeObj *)DISPLAY_USUAL_MODE);
    lbl_80376554 &= ~BETTER_MODE;
  } else {
    if (!(OSGetResetCode() & WAS_BETTER)) {
      DemoInit((GXRenderModeObj *)DISPLAY_USUAL_MODE);
      lbl_80376554 &= ~BETTER_MODE;
    } else {
      DemoInit((GXRenderModeObj *)DISPLAY_BETTER_MODE);
      lbl_80376554 |= BETTER_MODE;
    }
    lbl_80376554 |= DISPLAY_PICKED | DISPLAY_DONT_ASK;
  }
}

#ifdef PORT_AURORA
static GXRenderModeObj NTSC_INTERLACED;
static GXRenderModeObj NTSC_PROGRESSIVE;
static GXRenderModeObj PAL_INTERLACED;
static GXRenderModeObj PAL_60_INTERLACED;
static GXRenderModeObj MPAL_INTERLACED;
#define USE_MODES(USUAL, BETTER) DISPLAY_USUAL_MODE = &USUAL, DISPLAY_BETTER_MODE = &BETTER
#else
#define NTSC_INTERLACED lbl_802A23A0
#define NTSC_PROGRESSIVE lbl_802A23DC
#define PAL_INTERLACED lbl_802A2418
#define PAL_60_INTERLACED lbl_802A2454
#define MPAL_INTERLACED lbl_802A2490
#define USE_MODES(USUAL, BETTER) DISPLAY_USUAL_MODE = USUAL, DISPLAY_BETTER_MODE = BETTER
#endif

extern "C" {
// starts the video output for the television
void DisplayInit(void) {
#ifdef PORT_AURORA
  NTSC_INTERLACED = fepor_unpack_render_mode(lbl_802A23A0);
  NTSC_PROGRESSIVE = fepor_unpack_render_mode(lbl_802A23DC);
  PAL_INTERLACED = fepor_unpack_render_mode(lbl_802A2418);
  PAL_60_INTERLACED = fepor_unpack_render_mode(lbl_802A2454);
  MPAL_INTERLACED = fepor_unpack_render_mode(lbl_802A2490);
#endif
  VIInit();
  // VI_NTSC, VI_PAL, VI_EURGB60 and VI_MPAL
  switch (VIGetTvFormat()) {
  case 0:
    USE_MODES(NTSC_INTERLACED, NTSC_PROGRESSIVE);
    lbl_80376554 |= DISPLAY_NTSC;
    break;
  case 1:
    USE_MODES(PAL_INTERLACED, PAL_60_INTERLACED);
    lbl_80376554 |= DISPLAY_PAL;
    break;
  case 5:
    USE_MODES(PAL_60_INTERLACED, PAL_60_INTERLACED);
    lbl_80376554 |= DISPLAY_PAL_60;
    break;
  case 2:
    USE_MODES(MPAL_INTERLACED, NTSC_PROGRESSIVE);
    lbl_80376554 |= DISPLAY_MPAL;
    break;
  default:
    OSPanic("video.cpp", 0xE2, "DisplayInit: invalide TV format");
    break;
  }
  if (lbl_80376554 & DISPLAY_NTSC) {
    start_display(2, 1, DISPLAY_PROGRESSIVE);
  } else if (lbl_80376554 & DISPLAY_MPAL) {
    start_display(2, 1, DISPLAY_PROGRESSIVE);
  } else if (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) {
    start_display(0x20, 0x10, DISPLAY_60_HZ);
  }
  GXSetCopyClear(lbl_8037AA18, 0xFFFFFF);
  GXCopyDisp(DemoGetCurrentBuffer(), 1);
}

// GXRenderModeObj: the mode, 608 by 448 points, the lines in memory, the corner and the size on the television, and the filter at
// the end. only the pal one has more lines, 530
PORT_SECTION(".data") u32 lbl_802A23A0[15] = {
  0x00000000, 0x026001C0, 0x01C0001B, 0x0010029A, 0x01C00000, 0x00000001, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060808, 0x0A0C0A08, 0x08000000
};

PORT_SECTION(".data") u32 lbl_802A23DC[15] = {
  0x00000002, 0x026001C0, 0x01C0001B, 0x0010029A, 0x01C00000, 0x00000000, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060000, 0x15161500, 0x00000000
};

PORT_SECTION(".data") u32 lbl_802A2418[15] = {
  0x00000004, 0x026001C0, 0x0212001B, 0x0016029A, 0x02120000, 0x00000001, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060808, 0x0A0C0A08, 0x08000000
};

PORT_SECTION(".data") u32 lbl_802A2454[15] = {
  0x00000014, 0x026001C0, 0x01C0001B, 0x0010029A, 0x01C00000, 0x00000001, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060808, 0x0A0C0A08, 0x08000000
};

PORT_SECTION(".data") u32 lbl_802A2490[15] = {
  0x00000008, 0x026001C0, 0x01C0001B, 0x0010029A, 0x01C00000, 0x00000001, 0x00000606, 0x06060606,
  0x06060606, 0x06060606, 0x06060606, 0x06060606, 0x06060808, 0x0A0C0A08, 0x08000000
};

// by language
PORT_SECTION(".data") char *lbl_802A24CC[7] = {
  "window/monitor.cms",
  "window/monitor_en.cms",
  "window/monitor_de.cms",
  "window/monitor_fr.cms",
  "window/monitor_es.cms",
  "window/monitor_it.cms",
  "window/monitor_en.cms"
};

PORT_SECTION(".data") ProcWord ScreenAdjustScript[22] = {
  0x00002003, (ProcWord)"VIAdjustmentProc",
  0x00002004, (ProcWord)&ScreenAdjustClose,
  0x54911001,
  0x0000200F, (ProcWord)&ScreenAdjustLoad,
  0x0000201A, (ProcWord)&ScreenAdjustWaitLoad,
  0x00022102, 0x00000032,
  0x0000200F, (ProcWord)&ScreenAdjustBegin,
  0x00002005, (ProcWord)&ScreenAdjustDraw,
  0x0000201A, (ProcWord)&ScreenAdjustInput,
  0x00032102, 0x00000032,
  0x00001104,
  0x00000000,
  0x00000000
};
}
