#include "m2c/m2c_prelude.h"
#include "game/port_float.h"
#include "game/port_wide.h"
#include "game/proto/text_draw.h"
#include "game/proto/gfx_functions.h"
#include "game/system/proc_record.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gfx/texture_palette.h"
#include "game/proto/help_window.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"
#include "game/item/item_slot.h"
// the clear stops before the last word
#ifdef __MWERKS__
#define HELP_CLEAR_BYTES 0x124
#else
#define HELP_CLEAR_BYTES PORT_OFFSET(Help8033AD68, pad124)
#endif
#include "game/system/cache_flags.h"
#include "game/system/ease_types.h"
#include "game/text/text_colors.h"
#include "game/item/item_ids.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/item_kind_get_name.h"
#include "game/proto/file_cache.h"
#include "game/proto/menu_frames.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/system/pad_record.h"
#include "game/save/system_record.h"
#include "game/menu/help_window_record.h"
#pragma readonly_strings on
#pragma pool_strings on
#pragma force_active off
// the colour of a note
PORT_SECTION(".sdata2") const u32 lbl_80378CC0__raw = 0xE9B799FF;
#ifdef __MWERKS__
#define NOTE_COLOR (*(const GXColor *)&lbl_80378CC0__raw)
#else
#define NOTE_COLOR port_gxcolor_from_word(lbl_80378CC0__raw)
#endif
static const u32 lbl_80378CD0__raw = HELP_CLOSING;
#define K_CLOSING (*(const u32 (*))&lbl_80378CD0__raw)
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif
void HelpDraw_pad(void) {
  strcpy(0, "-");
  strcpy(0, "C");
  strcpy(0, "B");
  strcpy(0, "A");
  strcpy(0, "\223\372\226\173\214\352");
  strcpy(0, "English");
  strcpy(0, "German");
  strcpy(0, "French");
  strcpy(0, "Spanish");
  strcpy(0, "Italian");
  strcpy(0, "Dutch");
  strcpy(0, "");
  strcpy(0, "D_");
  strcpy(0, "F_");
  strcpy(0, "S_");
  strcpy(0, "I_");
  strcpy(0, "_D");
  strcpy(0, "_F");
  strcpy(0, "_S");
  strcpy(0, "_I");
  strcpy(0, "E_Help");
  strcpy(0, "window/");
  strcpy(0, "help.tpl");
  strcpy(0, "SFX_SYS_HELP_WINDOW_OPEN1");
  strcpy(0, "SFX_SYS_HELP_WINDOW_CLOSE1");
}

/* tu file HelpOpenNote */
#pragma push
void LanguagePath(void *OUT, char *FOLDER, char *FILE);

#ifdef PORT_GAME_SDK
void *memset(void *, s32, u32);
#endif
void HelpWaitForButton(void *PROC);
void HelpWaitForPicture(void *PROC);
void HelpUpdate(void *PROC);
// the process of the window: loads the picture, then draws on every tick until it has closed
PORT_SECTION(".data") ProcWord lbl_8029DE40[8] = {
  0x2003, (ProcWord)"E_Help", 0x1007, 0x201A,
  (ProcWord)&HelpWaitForPicture, 0x201A, (ProcWord)&HelpUpdate, 0
};
// waits a tick, then for the button that ends a note
PORT_SECTION(".data") ProcWord lbl_8029DE60[4] = {
  0x1100A, 0x201A, (ProcWord)&HelpWaitForButton, 0
};

static inline u8 is_open(u8 *PROC) {
  if (PROC == NULL) {
    return 0;
  }
  if (((Proc802B0BB8 *)PROC)->FREEZE != 0) {
    return 0;
  }
  return 1;
}

#pragma force_active on
// shows a note at the thing the hand is on, why it can't be picked for one. PARENT stands still until a button closes it
void HelpOpenNote(s32 X, s32 Y, void *TEXT, void *PARENT) {
  u8 PATH[0x40];
  u8 *MESSAGE;

  ProcStartBlocking(lbl_8029DE60, PARENT);
  MESSAGE = (u8 *)MessageGet(TEXT);
  if (!is_open((u8 *)ProcFind(lbl_8029DE40))) {
    LanguagePath(PATH, "window/", "help.tpl");
    ProcStart(lbl_8029DE40, PARENT);
    memset(&lbl_8033AD68, 0, HELP_CLEAR_BYTES);
    lbl_8033AD68.HAND_X = X;
    lbl_8033AD68.HAND_Y = Y;
    lbl_8033AD68.FRAME_X = X;
    lbl_8033AD68.FRAME_Y = Y;
    lbl_8033AD68.WIDTH = (0.0f);
    lbl_8033AD68.HEIGHT = (0.0f);
    CachePreload(PATH);
    SFXPlay("SFX_SYS_HELP_WINDOW_OPEN1", 0x64);
    HelpGoToText(&lbl_8033AD68, MESSAGE, X, Y);
  }
  lbl_8033AD68.KIND = HELP_NOTE;
  lbl_8033AD68.FLAGS |= lbl_803770D4;
}
#pragma pop

/* tu file HelpWaitForButton */
#pragma push
#pragma force_active on
// closes a note with any button or direction. the frame shrinks into the hand
void HelpWaitForButton(void *PROC) {
  u32 HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & 0x0F001F7F) {
    if (!(lbl_8033AD68.FLAGS & HELP_CLOSING)) {
      lbl_8033AD68.FLAGS |= K_CLOSING;
      lbl_8033AD68.FROM_X = lbl_8033AD68.FRAME_X;
      lbl_8033AD68.FROM_Y = lbl_8033AD68.FRAME_Y;
      lbl_8033AD68.TO_X = (24.0f) + lbl_8033AD68.HAND_X;
      lbl_8033AD68.TO_Y = (25.0f) + lbl_8033AD68.HAND_Y;
      lbl_8033AD68.FROM_WIDTH = lbl_8033AD68.WIDTH;
      lbl_8033AD68.FROM_HEIGHT = lbl_8033AD68.HEIGHT;
      lbl_8033AD68.TO_HEIGHT = lbl_8033AD68.TO_WIDTH = (0.0f);
      lbl_8033AD68.TICKS = HELP_SLIDE_TICKS;
      SFXPlay("SFX_SYS_HELP_WINDOW_CLOSE1", 0x64);
    }
    ProcWake(PROC);
  }
}
#pragma pop

/* tu file HelpIsOpen */
#pragma push
#pragma force_active on
// whether the help window is open
s32 HelpIsOpen(void *HELP) {
  u8 *PROC = (unsigned char *)ProcFind(lbl_8029DE40);
  if (PROC == NULL) {
    return 0;
  }
  return ((Proc802B0BB8 *)PROC)->FREEZE == 0;
}
#pragma pop

/* tu file HelpGoToItem */
#pragma push
#ifdef PORT_GAME_SDK
void *memcpy(void *, const void *, u32);
#endif

// cuts a message into its lines and measures them
static inline void set_text(Help8033AD68 *HELP, u8 *KEY) {
  s32 LINE;
  s32 WIDEST;
  s32 LENGTH;
  char *START;
  char *AT;
  AT = MessageGet((char *)KEY);
  LINE = LENGTH = WIDEST = 0;
  HELP->LINES[0][0] = 0;
  HELP->LINES[1][0] = 0;
  HELP->LINES[2][0] = 0;
  START = AT;
  for (;;) {
    if (*AT == 0 || *AT == '\n') {
      s32 WIDTH;
      if (LENGTH > 0) {
        memcpy(HELP->LINES[LINE], START, LENGTH);
      }
      HELP->LINES[LINE][LENGTH] = 0;
      WIDTH = TextWidth(HELP->LINES[LINE], -1, 1.0f);
      LINE++;
      if (WIDTH > WIDEST) {
        WIDEST = WIDTH;
      }
      if (*AT == 0) {
        break;
      }
      AT++;
      LENGTH = 0;
      START = AT;
    } else {
      AT++;
      LENGTH++;
    }
  }
  HELP->LINE_COUNT = LINE;
  HELP->TEXT_WIDTH = WIDEST;
}

#include "game/item/item_record.h"

static inline u8 kind_of(ItemRec *ITEM) {
  return ITEM != NULL ? ITEM->TYPE : ITEM_KIND_NONE;
}

#pragma use_lmw_stmw on
#pragma force_active on
// slides the window to an item at X, Y and explains that one. it goes below the hand, or above it at the bottom of the screen
void HelpGoToItem(Help8033AD68 *HELP, ItemSlot *SLOT, f32 X, f32 Y) {
  f32 FRAME_X;
  f32 FRAME_Y;
  f32 WIDTH;
  f32 HEIGHT;
  f32 STAFF_WIDTH;
  f32 FANG_WIDTH;
  f32 WEAPON_WIDTH;

  if (!(HELP->FLAGS & HELP_CLOSING)) {
    HELP->HAND_FROM_X = HELP->HAND_X;
    HELP->HAND_FROM_Y = HELP->HAND_Y;
    HELP->HAND_TO_X = X;
    HELP->HAND_TO_Y = Y;
    HELP->ITEM = SLOT;
    set_text(HELP, ItemGetHelp(SLOT->ITEM));
    if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
      STAFF_WIDTH = 270.0f;
      FANG_WIDTH = 412.0f;
      WEAPON_WIDTH = 472.0f;
    } else {
      STAFF_WIDTH = 325.0f;
      FANG_WIDTH = 412.0f;
      WEAPON_WIDTH = 515.0f;
    }
    // a line with the stats goes above the text, but for tools and accessories. claws have no rank in it
    if (kind_of(SLOT->ITEM) == ITEM_KIND_ROD && (*ItemGetFlags(SLOT) & ITEM_STAFF)) {
      if (HELP->TEXT_WIDTH < STAFF_WIDTH) {
        HELP->TEXT_WIDTH = STAFF_WIDTH;
      }
      HELP->LINE_COUNT++;
    } else {
      ItemRec *ITEM = SLOT->ITEM;
      if (kind_of(ITEM) != ITEM_KIND_ACC && kind_of(ITEM) != ITEM_KIND_ITEM) {
        if (kind_of(ITEM) == ITEM_KIND_FANG) {
          if (HELP->TEXT_WIDTH < FANG_WIDTH) {
            HELP->TEXT_WIDTH = FANG_WIDTH;
          }
        } else if (HELP->TEXT_WIDTH < WEAPON_WIDTH) {
          HELP->TEXT_WIDTH = WEAPON_WIDTH;
        }
        HELP->LINE_COUNT++;
      }
    }
    WIDTH = HELP->TEXT_WIDTH + 30;
    HEIGHT = 24.0f * HELP->LINE_COUNT + 64.0f;
    if (WIDTH < 128.0f) {
      WIDTH = 128.0f;
    }
    if (HEIGHT < 64.0f) {
      HEIGHT = 64.0f;
    }
    FRAME_X = (16.0f + X) - 0.5f * WIDTH;
    FRAME_Y = 25.0f + Y;
    if (FRAME_X < 32.0f) {
      FRAME_X = 16.0f;
    }
    if (FRAME_X + WIDTH > 592.0f) {
      FRAME_X = 592.0f - WIDTH;
    }
    if (FRAME_Y + HEIGHT > 450.0f) {
      FRAME_Y = FRAME_Y - 25.0f - HEIGHT;
    }
    HELP->FROM_X = HELP->FRAME_X;
    HELP->FROM_Y = HELP->FRAME_Y;
    HELP->TO_X = FRAME_X;
    HELP->TO_Y = FRAME_Y;
    HELP->FROM_WIDTH = HELP->WIDTH;
    HELP->FROM_HEIGHT = HELP->HEIGHT;
    HELP->TO_WIDTH = WIDTH;
    HELP->TO_HEIGHT = HEIGHT;
    HELP->TICKS = HELP_SLIDE_TICKS;
  }
}
#pragma pop

/* tu file HelpGoToText */
#pragma push
// set_text once more. the function below only comes out the same with the numbers in this order
static inline void set_message(Help8033AD68 *HELP, u8 *KEY) {
  s32 LINE;
  s32 LENGTH;
  s32 WIDEST;
  char *START;
  char *AT;
  AT = MessageGet((char *)KEY);
  LINE = LENGTH = WIDEST = 0;
  HELP->LINES[0][0] = 0;
  HELP->LINES[1][0] = 0;
  HELP->LINES[2][0] = 0;
  START = AT;
  for (;;) {
    if (*AT == 0 || *AT == '\n') {
      s32 WIDTH;
      if (LENGTH > 0) {
        memcpy(HELP->LINES[LINE], START, LENGTH);
      }
      HELP->LINES[LINE][LENGTH] = 0;
      WIDTH = TextWidth(HELP->LINES[LINE], -1, 1.0f);
      LINE++;
      if (WIDTH > WIDEST) {
        WIDEST = WIDTH;
      }
      if (*AT == 0) {
        break;
      }
      AT++;
      LENGTH = 0;
      START = AT;
    } else {
      AT++;
      LENGTH++;
    }
  }
  HELP->LINE_COUNT = LINE;
  HELP->TEXT_WIDTH = WIDEST;
}

#pragma use_lmw_stmw on
#pragma force_active on
// the same with a message
void HelpGoToText(Help8033AD68 *HELP, u8 *TEXT, f32 X, f32 Y) {
  f32 FRAME_X;
  f32 FRAME_Y;
  f32 WIDTH;
  f32 HEIGHT;

  if (!(HELP->FLAGS & HELP_CLOSING)) {
    HELP->HAND_FROM_X = HELP->HAND_X;
    HELP->HAND_FROM_Y = HELP->HAND_Y;
    HELP->HAND_TO_X = X;
    HELP->HAND_TO_Y = Y;
    HELP->ITEM = NULL;
    if (TEXT != NULL) {
      set_message(HELP, TEXT);
    } else {
      HELP->LINES[0][0] = 0;
    }
    WIDTH = HELP->TEXT_WIDTH + 30;
    HEIGHT = 24.0f * HELP->LINE_COUNT + 64.0f;
    if (WIDTH < 128.0f) {
      WIDTH = 128.0f;
    }
    if (HEIGHT < 64.0f) {
      HEIGHT = 64.0f;
    }
    FRAME_X = (16.0f + X) - 0.5f * WIDTH;
    FRAME_Y = 25.0f + Y;
    if (FRAME_X < 32.0f) {
      FRAME_X = 16.0f;
    }
    if (FRAME_X + WIDTH > 592.0f) {
      FRAME_X = 592.0f - WIDTH;
    }
    if (FRAME_Y + HEIGHT > 450.0f) {
      FRAME_Y = FRAME_Y - 25.0f - HEIGHT;
    }
    HELP->FROM_X = HELP->FRAME_X;
    HELP->FROM_Y = HELP->FRAME_Y;
    HELP->TO_X = FRAME_X;
    HELP->TO_Y = FRAME_Y;
    HELP->FROM_WIDTH = HELP->WIDTH;
    HELP->FROM_HEIGHT = HELP->HEIGHT;
    HELP->TO_WIDTH = WIDTH;
    HELP->TO_HEIGHT = HEIGHT;
    HELP->TICKS = HELP_SLIDE_TICKS;
  }
}
#pragma pop

/* tu file HelpClose */
#pragma push
#pragma force_active on
// closes the window, which shrinks into its hand
void HelpClose(Help8033AD68 *HELP) {
  u32 FLAGS;

  FLAGS = HELP->FLAGS;
  if (!(FLAGS & HELP_CLOSING)) {
    HELP->FLAGS = FLAGS | ((s32)K_CLOSING);
    HELP->FROM_X = HELP->FRAME_X;
    HELP->FROM_Y = HELP->FRAME_Y;
    HELP->TO_X = (24.0f) + HELP->HAND_X;
    HELP->TO_Y = (25.0f) + HELP->HAND_Y;
    HELP->FROM_WIDTH = HELP->WIDTH;
    HELP->FROM_HEIGHT = HELP->HEIGHT;
    HELP->TO_WIDTH = (0.0f);
    HELP->TO_HEIGHT = (0.0f);
    HELP->TICKS = HELP_SLIDE_TICKS;
    SFXPlay("SFX_SYS_HELP_WINDOW_CLOSE1", 0x64);
  }
}
#pragma pop

/* tu file HelpOpenItem */
#pragma push
typedef struct { u8 b[0x48]; } HelpPath;

#pragma force_active on
// opens the window at an item
void HelpOpenItem(Help8033AD68 *HELP, Proc802B0BB8 *PARENT, ItemSlot *ITEM, f32 X, f32 Y) {
  HelpPath PATH;

  if (is_open((u8 *)ProcFind(lbl_8029DE40))) {
    return;
  }
  LanguagePath(&PATH, "window/", "help.tpl");
  ProcStart(lbl_8029DE40, PARENT);
  memset(&lbl_8033AD68, 0, HELP_CLEAR_BYTES);
  HELP->HAND_X = X;
  HELP->HAND_Y = Y;
  HELP->FRAME_X = X;
  HELP->FRAME_Y = Y;
  HELP->WIDTH = (0.0f);
  HELP->HEIGHT = (0.0f);
  CachePreload(&PATH);
  SFXPlay("SFX_SYS_HELP_WINDOW_OPEN1", 0x64);
  HelpGoToItem(HELP, ITEM, X, Y);
}
#pragma pop

/* tu file HelpOpenText */
#pragma push
#pragma force_active on
// opens it at X, Y with a message
void HelpOpenText(Help8033AD68 *HELP, Proc802B0BB8 *PARENT, u8 *TEXT, f32 X, f32 Y) {
  HelpPath PATH;

  if (is_open((u8 *)ProcFind(lbl_8029DE40))) {
    return;
  }
  LanguagePath(&PATH, "window/", "help.tpl");
  ProcStart(lbl_8029DE40, PARENT);
  memset(&lbl_8033AD68, 0, HELP_CLEAR_BYTES);
  HELP->HAND_X = X;
  HELP->HAND_Y = Y;
  HELP->FRAME_X = X;
  HELP->FRAME_Y = Y;
  HELP->WIDTH = (0.0f);
  HELP->HEIGHT = (0.0f);
  CachePreload(&PATH);
  SFXPlay("SFX_SYS_HELP_WINDOW_OPEN1", 0x64);
  HelpGoToText(HELP, TEXT, X, Y);
}
#pragma pop

/* tu file HelpDraw */
#pragma push
#pragma use_lmw_stmw on

#include "game/gxcolor.h"

f32 Ease(s32, f32, f32, f32, f32);

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
int strcmp(const char *, const char *);
#endif

static inline void draw_piece(Help8033AD68 *HELP, s32 PIECE, GXColor COLOR, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  ResFixA *IMAGE;
  u16 IMAGE_WIDTH;
  u16 IMAGE_HEIGHT;

  IMAGE = PORT_PTR(ResFixA, TexturesGet(HELP->TEXTURE, PIECE)->a);
  IMAGE_WIDTH = IMAGE->width;
  IMAGE_HEIGHT = IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(HELP->TEXTURE, PIECE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, IMAGE_WIDTH, IMAGE_HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

#ifdef __MWERKS__
// the native view of the power is an already narrowed byte
#define POWER_OF(SLOT) (*(u8 (*)(ItemSlot *))&ItemSlotGetMight)(SLOT)
#else
#define POWER_OF(SLOT) ((u8)ItemSlotGetMight(SLOT))
#endif

static inline u8 slot_kind(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? SLOT->ITEM->TYPE : ITEM_KIND_NONE;
}

static inline u8 slot_rank(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? SLOT->ITEM->RANK : 0;
}

static inline u8 min_range(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? SLOT->ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 item_min_range(ItemRec *ITEM) {
  return ITEM != NULL ? ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline char *slot_name(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? SLOT->ITEM->name : NULL;
}

static inline u8 max_range(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? (u8)ItemGetMaxRange(SLOT->ITEM) : 0;
}

#pragma force_active on
// draws the help window: slides it on by a tick, then the hand, the frame and the text. it ends its process when it has closed
void HelpDraw(Help8033AD68 *HELP, void *PROC) {
  extern void HelpSetClip();
  char BUFFER[0x18];
  GXColor COLOR;
  f32 SCALE_X;
  f32 SCALE_Y;
  f32 WIDTH;
  f32 HEIGHT;
  s32 TICK;
  s16 X;
  s16 Y;
  s16 LEFT;
  s16 TEXT_WIDTH;
  s32 i;

  if ((HELP->FLAGS & HELP_CLOSING) && HELP->TICKS <= 0) {
    memset(&lbl_8033AD68, 0, HELP_CLEAR_BYTES);
    ProcWake(PROC);
    return;
  }
  if (HELP->TICKS > 0) {
    HELP->TICKS--;
    TICK = HELP_SLIDE_TICKS - HELP->TICKS;
    HELP->HAND_X = Ease(EASE_OUT_2, HELP->HAND_FROM_X, HELP->HAND_TO_X, TICK, 8.0f);
    HELP->HAND_Y = Ease(EASE_OUT_2, HELP->HAND_FROM_Y, HELP->HAND_TO_Y, TICK, 8.0f);
    HELP->FRAME_X = Ease(EASE_OUT_2, HELP->FROM_X, HELP->TO_X, TICK, 8.0f);
    HELP->FRAME_Y = Ease(EASE_OUT_2, HELP->FROM_Y, HELP->TO_Y, TICK, 8.0f);
    HELP->WIDTH = Ease(EASE_OUT_2, HELP->FROM_WIDTH, HELP->TO_WIDTH, TICK, 8.0f);
    HELP->HEIGHT = Ease(EASE_OUT_2, HELP->FROM_HEIGHT, HELP->TO_HEIGHT, TICK, 8.0f);
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  if (!(HELP->FLAGS & HELP_CLOSING) && !(HELP->FLAGS & HELP_NO_HAND)) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, 3.0f, 1.0f);
    Gfx2DStateEnd();
    DrawMovingHand(36.0f + HELP->HAND_X - 8.0f, 3.0f + HELP->HAND_Y, 1);
  }
  SCALE_Y = SCALE_X = 1.0f;
  WIDTH = HELP->WIDTH;
  HEIGHT = HELP->HEIGHT;
  switch (HELP->KIND) {
  case HELP_NOTE: {
    GXColor NOTE = NOTE_COLOR;
    COLOR.r = NOTE.r;
    COLOR.g = NOTE.g;
    COLOR.b = NOTE.b;
    COLOR.a = NOTE.a;
    break;
  }
  default:
    {
      GXColor *WHITE = TextColorGet(TEXT_WHITE);
      COLOR.r = WHITE->r;
      COLOR.g = WHITE->g;
      COLOR.b = WHITE->b;
      COLOR.a = WHITE->a;
    }
    break;
  }
  // the frame in nine pieces, squeezed when it is smaller than its corners. a note has another corner at the top left
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 2.0f, 1.0f);
  Gfx2DStateEnd();
  if (HELP->WIDTH < 128.0f) {
    WIDTH = 128.0f;
    SCALE_X = HELP->WIDTH / 128.0f;
  }
  if (HELP->HEIGHT < 64.0f) {
    HEIGHT = 64.0f;
    SCALE_Y = HELP->HEIGHT / 64.0f;
  }
  if (HELP->KIND == HELP_NOTE) {
    draw_piece(HELP, 9, COLOR, HELP->FRAME_X, HELP->FRAME_Y, 64.0f * SCALE_X, 32.0f * SCALE_Y);
  } else {
    draw_piece(HELP, 0, COLOR, HELP->FRAME_X, HELP->FRAME_Y, 64.0f * SCALE_X, 32.0f * SCALE_Y);
  }
  draw_piece(HELP, 1, COLOR, HELP->FRAME_X + 64.0f * SCALE_X, HELP->FRAME_Y, (WIDTH - 96.0f) * SCALE_X, 32.0f * SCALE_Y);
  draw_piece(HELP, 2, COLOR, HELP->FRAME_X + (WIDTH - 32.0f) * SCALE_X, HELP->FRAME_Y, 32.0f * SCALE_X, 32.0f * SCALE_Y);
  draw_piece(HELP, 3, COLOR, HELP->FRAME_X, HELP->FRAME_Y + 32.0f * SCALE_Y, 32.0f * SCALE_X, (HEIGHT - 64.0f) * SCALE_Y);
  draw_piece(HELP, 4, COLOR, HELP->FRAME_X + 32.0f * SCALE_X, HELP->FRAME_Y + 32.0f * SCALE_Y, (WIDTH - 64.0f) * SCALE_X, (HEIGHT - 64.0f) * SCALE_Y);
  draw_piece(HELP, 5, COLOR, HELP->FRAME_X + (WIDTH - 32.0f) * SCALE_X, HELP->FRAME_Y + 32.0f * SCALE_Y, 32.0f * SCALE_X, (HEIGHT - 64.0f) * SCALE_Y);
  draw_piece(HELP, 6, COLOR, HELP->FRAME_X, HELP->FRAME_Y + (HEIGHT - 32.0f) * SCALE_Y, 32.0f * SCALE_X, 32.0f * SCALE_Y);
  draw_piece(HELP, 7, COLOR, HELP->FRAME_X + 32.0f * SCALE_X, HELP->FRAME_Y + (HEIGHT - 32.0f) * SCALE_Y, (WIDTH - 64.0f) * SCALE_X, 32.0f * SCALE_Y);
  draw_piece(HELP, 8, COLOR, HELP->FRAME_X + (WIDTH - 32.0f) * SCALE_X, HELP->FRAME_Y + (HEIGHT - 32.0f) * SCALE_Y, 32.0f * SCALE_X, 32.0f * SCALE_Y);
  if (HELP->FLAGS & HELP_CLOSING) {
    return;
  }
  // the text, cut off at the frame
  X = 15.0f + HELP->FRAME_X;
  Y = 33.0f + HELP->FRAME_Y;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 1.0f, 1.0f);
  Gfx2DStateTexture(0, 0x13);
#ifdef __MWERKS__
  Gfx2DStateSetCall(HelpSetClip, 0);
#else
  port_gfx2d_state_action(port_gfx2d_8016A25C, NULL);
#endif
  Gfx2DStateEnd();
  if (HELP->ITEM != NULL) {
    // a staff: rank, weight and range, then the text
    if (slot_kind(HELP->ITEM) == ITEM_KIND_ROD && (*ItemGetFlags(HELP->ITEM) & ITEM_STAFF)) {
      TextQueueStyled(X, Y, TEXT_YELLOW, 0, 1, MessageGet(ItemKindGetName(slot_kind(HELP->ITEM), 0)), 1.0f, 0.0f);
      LEFT = (s32)X + (TextWidth(MessageGet(ItemKindGetName(slot_kind(HELP->ITEM), 0)), -1, 1.0f) + 6);
      TextQueueStyled(LEFT, Y, TEXT_BLACK, 0, 0, "%s", 1.0f, 0.0f, RankGetLetter(slot_rank(HELP->ITEM)));
      sprintf(BUFFER, "%d", ItemSlotGetWeight(HELP->ITEM));
      TEXT_WIDTH = TextWidth(BUFFER, -1, 1.0f);
      TextQueueStyled(LEFT + 0x1E, Y, TEXT_YELLOW, 0, 1, MessageGet("MP_WGT"), 1.0f, 0.0f);
      TextQueueStyled((s16)(LEFT + 0x55) - TEXT_WIDTH / 2, Y, TEXT_BLACK, 0, 0, "%d", 1.0f, 0.0f, ItemSlotGetWeight(HELP->ITEM));
      TextQueueStyled(LEFT + 0x6E, Y, TEXT_YELLOW, 0, 1, MessageGet("MP_RNG"), 1.0f, 0.0f);
      TICK = LEFT + 0xB4;
      if (strcmp(slot_name(HELP->ITEM), "IID_GODDESSROD") == 0) {
        strcpy(BUFFER, MessageGet("MP_RNG_ALL"));
      } else if (min_range(HELP->ITEM) == ItemGetMaxRangeByte(HELP->ITEM->ITEM)) {
        sprintf(BUFFER, " %d", min_range(HELP->ITEM));
      } else {
        if (ItemGetMaxRangeByte(HELP->ITEM->ITEM) != ITEM_RANGE_MAGIC) {
          sprintf(BUFFER, "%d\x81]%d", item_min_range(HELP->ITEM->ITEM), ItemGetMaxRangeByte(HELP->ITEM->ITEM));
        } else {
          sprintf(BUFFER, "%d\x81]%s", min_range(HELP->ITEM), MessageGet("MP_MPOW_HF"));
        }
        TICK += 0xC;
      }
      TEXT_WIDTH = TextWidth(BUFFER, -1, 1.0f);
      TextQueueStyled(TICK - TEXT_WIDTH / 2, Y, TEXT_BLACK, 0, 0, BUFFER, 1.0f, 0.0f);
      for (i = 0; i < 2; i++) {
        if (HELP->LINES[i] != NULL) {
          TextQueueStyled(X, Y + (i + 1) * 0x18, TEXT_BLACK, 0, 0, HELP->LINES[i], 1.0f, 0.0f);
        }
      }
    } else if (slot_kind(HELP->ITEM) == ITEM_KIND_ACC || slot_kind(HELP->ITEM) == ITEM_KIND_ITEM) {
      for (i = 0; i < HELP_LINES; i++) {
        if (HELP->LINES[i] != NULL) {
          TextQueueStyled(X, Y + i * 0x18, TEXT_BLACK, 0, 0, HELP->LINES[i], 1.0f, 0.0f);
        }
      }
    } else {
      // a weapon: rank, might, hit, critical, weight and range, then the text
      LEFT = X;
      if (slot_kind(HELP->ITEM) != ITEM_KIND_FANG) {
        TextQueueStyled(X, Y, TEXT_YELLOW, 0, 1, MessageGet(ItemKindGetName(slot_kind(HELP->ITEM), POWER_OF(HELP->ITEM))), 1.0f, 0.0f);
        LEFT += TextWidth(MessageGet(ItemKindGetName(slot_kind(HELP->ITEM), POWER_OF(HELP->ITEM))), -1, 1.0f) + 6;
        TextQueueStyled(LEFT, Y, TEXT_BLACK, 0, 0, "%s", 1.0f, 0.0f, RankGetLetter(slot_rank(HELP->ITEM)));
        LEFT += 0x1E;
      }
      sprintf(BUFFER, "%d", POWER_OF(HELP->ITEM));
      TEXT_WIDTH = TextWidth(BUFFER, -1, 1.0f);
      TextQueueStyled(LEFT, Y, TEXT_YELLOW, 0, 1, MessageGet("MP_POW"), 1.0f, 0.0f);
      TextQueueStyled((s16)(LEFT + 0x37) - TEXT_WIDTH / 2, Y, TEXT_BLACK, 0, 0, BUFFER, 1.0f, 0.0f);
      sprintf(BUFFER, "%d", ItemSlotGetHit(HELP->ITEM));
      TEXT_WIDTH = TextWidth(BUFFER, -1, 1.0f);
      TextQueueStyled(LEFT + 0x50, Y, TEXT_YELLOW, 0, 1, MessageGet("MP_HIT"), 1.0f, 0.0f);
      TextQueueStyled((s16)(LEFT + 0x87) - TEXT_WIDTH / 2, Y, TEXT_BLACK, 0, 0, BUFFER, 1.0f, 0.0f);
      sprintf(BUFFER, "%d", ItemSlotGetCritical(HELP->ITEM));
      TEXT_WIDTH = TextWidth(BUFFER, -1, 1.0f);
      TextQueueStyled(LEFT + 0xA0, Y, TEXT_YELLOW, 0, 1, MessageGet("MP_CRIT"), 1.0f, 0.0f);
      TextQueueStyled((s16)(LEFT + 0xD7) - TEXT_WIDTH / 2, Y, TEXT_BLACK, 0, 0, BUFFER, 1.0f, 0.0f);
      sprintf(BUFFER, "%d", ItemSlotGetWeight(HELP->ITEM));
      TEXT_WIDTH = TextWidth(BUFFER, -1, 1.0f);
      TextQueueStyled(LEFT + 0xF0, Y, TEXT_YELLOW, 0, 1, MessageGet("MP_WGT"), 1.0f, 0.0f);
      TextQueueStyled((s16)(LEFT + 0x127) - TEXT_WIDTH / 2, Y, TEXT_BLACK, 0, 0, "%d", 1.0f, 0.0f, ItemSlotGetWeight(HELP->ITEM));
      TextQueueStyled(LEFT + 0x140, Y, TEXT_YELLOW, 0, 1, MessageGet("MP_RNG"), 1.0f, 0.0f);
      if (min_range(HELP->ITEM) == max_range(HELP->ITEM)) {
        sprintf(BUFFER, " %d", min_range(HELP->ITEM));
      } else {
        sprintf(BUFFER, " %d\x81]%d", min_range(HELP->ITEM), max_range(HELP->ITEM));
      }
      TEXT_WIDTH = TextWidth(BUFFER, -1, 1.0f);
      TextQueueStyled((s16)(LEFT + 0x17C) - TEXT_WIDTH / 2, Y, TEXT_BLACK, 0, 0, BUFFER, 1.0f, 0.0f);
      for (i = 0; i < 2; i++) {
        if (HELP->LINES[i] != NULL) {
          TextQueueStyled(X, Y + (i + 1) * 0x18, TEXT_BLACK, 0, 0, HELP->LINES[i], 1.0f, 0.0f);
        }
      }
    }
  } else {
    for (i = 0; i < HELP_LINES; i++) {
      if (HELP->LINES[i] != NULL) {
        TextQueueStyled(X, Y + i * 0x18, TEXT_BLACK, 0, 0, HELP->LINES[i], 1.0f, 0.0f);
      }
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#pragma pop

/* tu file HelpUpdate */
#pragma push
#pragma force_active on
void HelpUpdate(void *PROC) {
  HelpDraw(&lbl_8033AD68, PROC);
}
#pragma pop

/* tu file HelpWaitForPicture */
#pragma push
static inline u8 load_texture(char *PATH) {
  if (!(CacheGetFlags(PATH) & CACHE_READY)) {
    return 0;
  }
  TexturesLoadSlot(&lbl_8033AD68.TEXTURE, PATH);
  return 1;
}

#pragma force_active on
// waits until the picture is there
void HelpWaitForPicture(void *PROC) {
  char PATH[0x40];

  LanguagePath(PATH, "window/", "help.tpl");
  if (load_texture(PATH)) {
    ProcWake(PROC);
  }
}
#pragma pop

/* tu file HelpSetClip */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
#endif

#pragma force_active on
// cuts what follows off at the inside of the frame, called while the 2d queue draws
void HelpSetClip(void) {
  PORT_SCISSOR_2D(PORT_F2U(8.0f + lbl_8033AD68.FRAME_X), PORT_F2U(8.0f + lbl_8033AD68.FRAME_Y), PORT_F2U(lbl_8033AD68.WIDTH - 16.0f),
    PORT_F2U(lbl_8033AD68.HEIGHT - 32.0f));
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_8016A25C(void *ARGUMENT) {
  (void)ARGUMENT;
  HelpSetClip();
}
#endif
#pragma pop
