#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/system/ease_types.h"
#include "game/save/system_record.h"
#include "game/gfx/texture_palette.h"
#include "game/map/game_state.h"
#include "game/menu/unit_commands_script.h"
#include "game/map/ctrl_info_script.h"
#include "game/map/ctrl_info_work.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/map/ctrl_info_colors.h"
#include "game/gxcolor.h"
#include "game/port_button_icons.h"
#include "game/port_map_pace.h"
#include "game/port_wide.h"
#include "game/text/text_colors.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#pragma force_active off

// the button hints at the edge of the map (E_CtrlInfo). the option Control Info shows them as a box with the buttons where they are
// on the pad, as a line of text at the bottom, or not at all. lbl_8033A708.F51D says which hints they are (MapHint)

// the host doesn't read it by this name, but the generated tables point to it and take its type from here
extern u8 lbl_802836BC[];

#ifdef __MWERKS__
#define STRING_AT_802836BC(N, HOST) ((char *)lbl_802836BC + (N))
#else
PORT_C_BEGIN
extern char lbl_802837CF[];
PORT_C_END
#define STRING_AT_802836BC(N, HOST) (lbl_802837CF + (HOST))
#endif
#define STR_WINDOW STRING_AT_802836BC(0x11E, 0xB)
#define STR_CTRLINFO STRING_AT_802836BC(0x126, 0x13)
#define STR_ICON_Z STRING_AT_802836BC(0x133, 0x20)

void LanguagePath(void *PATH, char *FOLDER, char *FILE_NAME);
void TexturesLoadSlot(ResFixHdr **SLOT, char *PATH);
void CtrlInfoDraw(SidebarProc *HINTS);

// where the box is, and where it waits outside of the screen
#define HINTS_X 412.0f
#define HINTS_Y 324.0f
#define HINTS_OUT_X 630.0f

// what CONTROL_INFO says
#define CONTROL_INFO_BOX 0
#define CONTROL_INFO_TEXT 1
#define CONTROL_INFO_OFF 2

enum HintButton { HINT_A, HINT_B, HINT_X, HINT_Y, HINT_Z, HINT_START, HINT_BUTTONS };

// the pictures of window/ctrlinfo.tpl: the box, a light patch in it, the six buttons and then the words
enum HintPicture { HINT_PICTURE_BOX, HINT_PICTURE_PATCH, HINT_PICTURE_BUTTONS, HINT_PICTURE_WORDS = 8 };

#pragma push
#pragma force_active on
void CtrlInfoLoad(SidebarProc *HINTS) {
  char PATH[64];
  LanguagePath(PATH, STR_WINDOW, STR_CTRLINFO);
  if (CacheGetFlags(PATH) & CACHE_READY) {
    TexturesLoadSlot(&HINTS->W.RESOURCE, PATH);
    ProcWake(PROC_OF(HINTS));
    AutoCall((void *)CtrlInfoDraw, (sptr)HINTS);
  }
}
#pragma pop

#pragma push
#pragma force_active on
void CtrlInfoInit(SidebarProc *HINTS) {
  char PATH[64];

  LanguagePath(PATH, STR_WINDOW, STR_CTRLINFO);
  HINTS->W.FLAGS = 0;
  HINTS->W.DIRECTION = CTRL_INFO_OUT;
  HINTS->W.RESOURCE = NULL;
  HINTS->W.X = PORT_2D_RIGHT(HINTS_OUT_X);
  HINTS->W.Y = HINTS_Y;
  HINTS->W.COUNT = 0;
  HINTS->W.DELAY = 0;
  HINTS->W.ALPHA = 0;
  HINTS->W.IDS[HINT_A] = CTRL_INFO_NONE;
  HINTS->W.IDS[HINT_B] = CTRL_INFO_NONE;
  HINTS->W.IDS[HINT_X] = CTRL_INFO_NONE;
  HINTS->W.IDS[HINT_Y] = CTRL_INFO_NONE;
  HINTS->W.IDS[HINT_Z] = CTRL_INFO_NONE;
  HINTS->W.IDS[HINT_START] = CTRL_INFO_NONE;
  CachePreload(PATH);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#ifdef __MWERKS__
typedef struct { u16 VALUES[HINT_BUTTONS]; } HintWords;
typedef struct { HintWords ENTRIES[19]; } HintTable;
typedef struct { f32 VALUES[HINT_BUTTONS]; } HintDepths;
typedef struct { f32 VALUES[HINT_BUTTONS][2]; } HintPlaces;
typedef struct { char *VALUES[HINT_BUTTONS]; } HintIcons;
typedef struct { char *VALUES[15]; } HintTexts;
#else
#include "game/map/ctrl_info_tables.h"
typedef SidebarEnt80283410 HintWords;
typedef SidebarEntries80283410 HintTable;
typedef SidebarScale80283410 HintDepths;
typedef SidebarPositions80283410 HintPlaces;
typedef SidebarNames80283410 HintIcons;
typedef SidebarText80283410 HintTexts;
#endif

#ifdef PORT_GAME_SDK
char *strcat(char *DEST, const char *TEXT);
void *memcpy(void *DEST, const void *TEXT, u32 COUNT);
#endif
void Gfx2DStateBegin(void);
void Gfx2DStateAlpha(u8 ALPHA);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 SCALE);
void Gfx2DStateTexture(Gfx2DWords8 *TEXTURE, u16 FLAGS);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 TYPE);
void Gfx2DSetDrawDepth(f32 DEPTH);
void Gfx2DSetRect(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void Gfx2DSetCorner1(f32 X, f32 Y, f32 U, f32 V);
void Gfx2DSetCorner2(f32 X, f32 Y, f32 U, f32 V);
void Gfx2DSetColor(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA);
void Gfx2DSetCornerColors(GXColor FIRST, GXColor SECOND, GXColor THIRD, GXColor FOURTH);
void Gfx2DSetOtherCorners(void);
void Gfx2DEndDraw(void);
Color8037A9F8 *TextColorGet(u8 COLOR);
#ifdef __MWERKS__
ResFixPair *TexturesGet(ResFixHdr *PICTURES, u16 PICTURE);
void Gfx2DStatePalettePicture(void *PICTURES, u16 PICTURE, s32 PALETTE, s32 FLAGS);
void Gfx2DStatePicture(void *PICTURES, u16 PICTURE, u16 FLAGS);
#else
ResFixPair *TexturesGet(ResFixHdr *PICTURES, s32 PICTURE);
void Gfx2DStatePalettePicture(void *PICTURES, s32 PICTURE, s32 PALETTE, s32 FLAGS);
void Gfx2DStatePicture(void *PICTURES, s32 PICTURE, u16 FLAGS);
#endif

// eabi passes a colour by address, so this view of the corners compiles the same. a host takes them by value
#ifdef __MWERKS__
typedef void (*CornerCall)(const Color8037A9F8 *, const Color8037A9F8 *, const Color8037A9F8 *, const Color8037A9F8 *);
#define SET_CORNERS(A, B, C, D) ((CornerCall)Gfx2DSetCornerColors)(&A, &B, &C, &D)
#else
static inline GXColor corner_color(Color8037A9F8 COLOR) {
  GXColor RESULT = {COLOR.R, COLOR.G, COLOR.B, COLOR.A};
  return RESULT;
}
#include "game/port_dc1.h"
#define SET_CORNERS(A, B, C, D) \
  (Gfx2DSetCornerColors(corner_color(A), corner_color(B), corner_color(C), corner_color(D)), port_dc1_strip())
#endif

// the tables at 0x80283410
#ifdef __MWERKS__
extern u8 CTRL_INFO_TABLES[];
#define HINT_TABLE(FIELD, TYPE, OFFSET) (*(TYPE *)(TABLES + (OFFSET)))
#else
#define HINT_TABLE(FIELD, TYPE, OFFSET) (CTRL_INFO_TABLES.FIELD)
#endif

// at its own size
static inline void draw_quad(f32 X, f32 Y, u16 WIDTH, u16 HEIGHT, Color8037A9F8 *COLOR, u8 ALPHA) {
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, WIDTH, HEIGHT);
  Gfx2DSetColor(COLOR->R, COLOR->G, COLOR->B, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

static inline void draw_picture(SidebarProc *HINTS, s32 PICTURE, f32 DEPTH, f32 X, f32 Y, u8 TINT, u8 ALPHA) {
  Color8037A9F8 COLOR;
  ResFixPair *HEADERS;
  u16 WIDTH;
  u16 HEIGHT;
  COLOR = *TextColorGet(TINT);
  if ((u16)PICTURE == CTRL_INFO_NONE) {
    return;
  }
  HEADERS = TexturesGet(HINTS->W.RESOURCE, (u16)PICTURE);
  WIDTH = PORT_PTR(ResFixA, HEADERS->a)->width;
  HEIGHT = PORT_PTR(ResFixA, HEADERS->a)->height;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, DEPTH, 1.0f);
  if (PORT_PTR(ResFixB, HEADERS->b)) {
    Gfx2DStatePalettePicture(HINTS->W.RESOURCE, (u16)PICTURE, 0, 0x11);
  } else {
    Gfx2DStatePicture(HINTS->W.RESOURCE, (u16)PICTURE, 0x11);
  }
  Gfx2DStateEnd();
  draw_quad(X, Y, WIDTH, HEIGHT, &COLOR, ALPHA);
}

// the same for the words, whose numbers have 16 bits
static inline void draw_hint_word(SidebarProc *HINTS, u16 PICTURE, f32 DEPTH, f32 X, f32 Y, u8 TINT, u8 ALPHA) {
  Color8037A9F8 COLOR;
  ResFixPair *HEADERS;
  u16 WIDTH;
  u16 HEIGHT;
  COLOR = *TextColorGet(TINT);
  if ((u16)PICTURE == CTRL_INFO_NONE) {
    return;
  }
  HEADERS = TexturesGet(HINTS->W.RESOURCE, (u16)PICTURE);
  WIDTH = PORT_PTR(ResFixA, HEADERS->a)->width;
  HEIGHT = PORT_PTR(ResFixA, HEADERS->a)->height;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, DEPTH, 1.0f);
  if (PORT_PTR(ResFixB, HEADERS->b)) {
    Gfx2DStatePalettePicture(HINTS->W.RESOURCE, (u16)PICTURE, 0, 0x11);
  } else {
    Gfx2DStatePicture(HINTS->W.RESOURCE, (u16)PICTURE, 0x11);
  }
  Gfx2DStateEnd();
  draw_quad(X, Y, WIDTH, HEIGHT, &COLOR, ALPHA);
}

static inline u16 picture_width(SidebarProc *HINTS, u16 PICTURE) {
  return PORT_PTR(ResFixA, TexturesGet(HINTS->W.RESOURCE, PICTURE)->a)->width;
}

typedef struct {
  SidebarProc *HINTS;
  HintWords *WORDS;
} HintContext;

#pragma opt_loop_invariants off
#pragma opt_dead_assignments off
#pragma force_active on
void CtrlInfoDraw(SidebarProc *HINTS) {
#ifdef __MWERKS__
  u8 *TABLES = CTRL_INFO_TABLES;
#endif
  Glb8033A708 *GAME = &lbl_8033A708;
  u8 STYLE = GAME->F51D;
  HintContext CONTEXT;
  s32 i;
  f32 Y;
  f32 X;
  f32 DEPTH;
  f32 WORD_X;
  f32 WORD_Y;
  u16 PICTURE;
  PORT_ALIGNED(8, HintTable TABLE);
  char LINE[0x60];
  HintPlaces BUTTONS;
  HintPlaces WORDS;
  HintPlaces JAPANESE;
  HintPlaces ENGLISH;
  HintPlaces GERMAN;
  HintPlaces FRENCH;
  HintPlaces SPANISH;
  HintPlaces ITALIAN;
  HintTexts TEXTS;
  HintDepths DEPTHS;
  HintIcons ICONS;
  Color8037A9F8 TOP_LEFT;
  Color8037A9F8 TOP_RIGHT;
  Color8037A9F8 BOTTOM_LEFT;
  Color8037A9F8 BOTTOM_RIGHT;

  CONTEXT.HINTS = HINTS;

  if (GAME->OPT.F.CONTROL_INFO == CONTROL_INFO_OFF) {
    return;
  }

  // slide in or out
  if (CONTEXT.HINTS->W.DELAY <= 0) {
    switch (CONTEXT.HINTS->W.DIRECTION) {
    case CTRL_INFO_IN:
      CONTEXT.HINTS->W.COUNT++;
      if (CONTEXT.HINTS->W.COUNT > CTRL_INFO_TICKS) {
        CONTEXT.HINTS->W.COUNT = CTRL_INFO_TICKS;
      }
      break;
    case CTRL_INFO_OUT:
      CONTEXT.HINTS->W.COUNT--;
      if (CONTEXT.HINTS->W.COUNT < 0) {
        CONTEXT.HINTS->W.COUNT = 0;
      }
      break;
    }
  } else {
    CONTEXT.HINTS->W.DELAY--;
  }
  CONTEXT.HINTS->W.X = Ease(EASE_OUT_2, PORT_2D_RIGHT(HINTS_OUT_X), PORT_HUD_RIGHT(HINTS_X), CONTEXT.HINTS->W.COUNT, 8.0f);
  CONTEXT.HINTS->W.Y = HINTS_Y;
  if (CONTEXT.HINTS->W.FLAGS & CTRL_INFO_PLACED) {
    CONTEXT.HINTS->W.FLAGS &= ~CTRL_INFO_PLACED;
    CONTEXT.HINTS->W.X = CONTEXT.HINTS->W.PX;
    CONTEXT.HINTS->W.Y = CONTEXT.HINTS->W.PY;
  }

  TABLE = HINT_TABLE(STYLES, HintTable, 0xC);
  CONTEXT.WORDS = &TABLE.ENTRIES[STYLE];
  CONTEXT.HINTS->W.IDS[HINT_A] = CONTEXT.WORDS->VALUES[HINT_A];
  CONTEXT.HINTS->W.IDS[HINT_B] = CONTEXT.WORDS->VALUES[HINT_B];
  CONTEXT.HINTS->W.IDS[HINT_X] = CONTEXT.WORDS->VALUES[HINT_X];
  CONTEXT.HINTS->W.IDS[HINT_Y] = CONTEXT.WORDS->VALUES[HINT_Y];
  CONTEXT.HINTS->W.IDS[HINT_Z] = CONTEXT.WORDS->VALUES[HINT_Z];
  CONTEXT.HINTS->W.IDS[HINT_START] = CONTEXT.WORDS->VALUES[HINT_START];
  Gfx2DStateBegin();
  Gfx2DStateAlpha(255);
  Gfx2DStateEnd();
  PORT_CORNER_LAYOUT(CONTEXT.HINTS, STYLE)
  if (GAME->OPT.F.CONTROL_INFO == CONTROL_INFO_BOX) {
    Y = CONTEXT.HINTS->W.Y;
    X = CONTEXT.HINTS->W.X;
    draw_picture(CONTEXT.HINTS, HINT_PICTURE_BOX, 300.0f, X, Y, TEXT_BLACK, 255);
    Y = 35.0f + CONTEXT.HINTS->W.Y;
    X = 49.0f + CONTEXT.HINTS->W.X;
    draw_picture(CONTEXT.HINTS, HINT_PICTURE_PATCH, 299.5f, X, Y, TEXT_WHITE, 26);
    DEPTHS = HINT_TABLE(SCALE, HintDepths, 0xF0);
    BUTTONS = HINT_TABLE(ICONS, HintPlaces, 0x108);
    // the words have other places in each language
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      JAPANESE = HINT_TABLE(LABELS[0], HintPlaces, 0x138);
      memcpy(&WORDS, &JAPANESE, sizeof(WORDS));
      break;
    case LANGUAGE_ENGLISH:
      ENGLISH = HINT_TABLE(LABELS[1], HintPlaces, 0x168);
      memcpy(&WORDS, &ENGLISH, sizeof(WORDS));
      break;
    case LANGUAGE_GERMAN:
      GERMAN = HINT_TABLE(LABELS[2], HintPlaces, 0x198);
      memcpy(&WORDS, &GERMAN, sizeof(WORDS));
      break;
    case LANGUAGE_FRENCH:
      FRENCH = HINT_TABLE(LABELS[3], HintPlaces, 0x1C8);
      memcpy(&WORDS, &FRENCH, sizeof(WORDS));
      break;
    case LANGUAGE_SPANISH:
      SPANISH = HINT_TABLE(LABELS[4], HintPlaces, 0x1F8);
      memcpy(&WORDS, &SPANISH, sizeof(WORDS));
      break;
    case LANGUAGE_ITALIAN:
      ITALIAN = HINT_TABLE(LABELS[5], HintPlaces, 0x228);
      memcpy(&WORDS, &ITALIAN, sizeof(WORDS));
      break;
    }
    for (i = 0; i < HINT_BUTTONS; i++) {
      DEPTH = DEPTHS.VALUES[i];
      Y = CONTEXT.HINTS->W.Y + BUTTONS.VALUES[i][1];
      X = CONTEXT.HINTS->W.X + BUTTONS.VALUES[i][0];
      PORT_CORNER_BUTTON(CONTEXT.HINTS, i, X, Y, DEPTH)
      draw_picture(CONTEXT.HINTS, i + HINT_PICTURE_BUTTONS, DEPTH, X, Y, TEXT_WHITE, 255);
      PICTURE = CONTEXT.HINTS->W.IDS[i];
      WORD_Y = CONTEXT.HINTS->W.Y + WORDS.VALUES[i][1];
      WORD_X = CONTEXT.HINTS->W.X + WORDS.VALUES[i][0];
      if (PICTURE != CTRL_INFO_NONE) {
        WORD_X -= 0.5f * picture_width(CONTEXT.HINTS, PICTURE);
        draw_hint_word(CONTEXT.HINTS, PICTURE, 297.0f, WORD_X, WORD_Y, TEXT_WHITE, 255);
      }
    }
  } else {
    // the line of text fades in while the hints are in, a menu is open or somebody keeps it
    if (CONTEXT.HINTS->W.DELAY <= 0) {
      if (CONTEXT.HINTS->W.COUNT != 0 || ProcFind(UnitCommandsScript) != 0 || (CONTEXT.HINTS->W.FLAGS & CTRL_INFO_STAYS)) {
        CONTEXT.HINTS->W.ALPHA += 25;
        if (CONTEXT.HINTS->W.ALPHA > 255) {
          CONTEXT.HINTS->W.ALPHA = 255;
        }
      } else {
        CONTEXT.HINTS->W.ALPHA -= 25;
        if (CONTEXT.HINTS->W.ALPHA < 0) {
          CONTEXT.HINTS->W.ALPHA = 0;
        }
      }
    }
    if (CONTEXT.HINTS->W.ALPHA > 0) {
      s16 WIDTH;
      // the black strip under it, with an edge that fades out upwards
      Gfx2DStateBegin();
      Gfx2DStateTransform(0.0f, 0.0f, 300.0f, 1.0f);
      Gfx2DStateTexture(NULL, 0x12);
      Gfx2DStateAlpha(CONTEXT.HINTS->W.ALPHA);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(3);
      Gfx2DSetCorner1(0.0f, 390.0f, 0.0f, 0.0f);
      Gfx2DSetCorner2(608.0f, 420.0f, 0.0f, 0.0f);
      BOTTOM_RIGHT = lbl_80379134;
      BOTTOM_LEFT = lbl_80379130;
      TOP_RIGHT = lbl_8037A9FC;
      TOP_LEFT = lbl_8037A9F8;
      SET_CORNERS(TOP_LEFT, TOP_RIGHT, BOTTOM_LEFT, BOTTOM_RIGHT);
      Gfx2DSetOtherCorners();
      Gfx2DEndDraw();
      Gfx2DBeginDraw(1);
      Gfx2DSetRect(0.0f, 420.0f, 608.0f, 60.0f);
      Gfx2DSetColor(0, 0, 0, 255);
      Gfx2DEndDraw();
      Gfx2DStateBegin();
      Gfx2DStateTransform(0.0f, 0.0f, 299.0f, 1.0f);
      Gfx2DStateTexture(NULL, 0x13);
      Gfx2DStateEnd();
      ICONS = HINT_TABLE(NAMES, HintIcons, 0x258);
      TEXTS = HINT_TABLE(TEXT, HintTexts, 0x270);
      LINE[0] = 0;
      for (i = 0; i < HINT_BUTTONS; i++) {
        if (CONTEXT.HINTS->W.IDS[i] != CTRL_INFO_NONE) {
          strcat(LINE, ICONS.VALUES[i]);
          if (i == HINT_Z) {
            strcat(LINE, STR_ICON_Z);
          }
          strcat(LINE, MessageGet(TEXTS.VALUES[CONTEXT.WORDS->VALUES[i] - HINT_PICTURE_WORDS]));
        }
      }
      WIDTH = TextWidth(LINE, -1, 1.0f);
      TextQueueStyled(304 - WIDTH / 2, 407, TEXT_WHITE, 1, 0, LINE, 1.0f, 0.0f);
      Gfx2DStateBegin();
      Gfx2DStateAlpha(255);
      Gfx2DStateEnd();
    }
  }
#ifdef FEPOR_RUNTIME
  // the box is away in another army's phase, and the note for game.skip_enemy_phase takes the place of its text form
  // only that form counts ALPHA down
  fepor_pace_hint(CONTEXT.HINTS->W.COUNT == 0 && (GAME->OPT.F.CONTROL_INFO == CONTROL_INFO_BOX || CONTEXT.HINTS->W.ALPHA == 0));
#endif
}
#pragma pop

#pragma push
#pragma force_active on
#ifdef __MWERKS__
extern char lbl_802837CF[];
#endif
PORT_SECTION(".data") ProcWord CTRL_INFO_SCRIPT[10] = {
  // "E_CtrlInfo"
  0x00002003, (ProcWord)&lbl_802837CF,
  0x0000200F, (ProcWord)&CtrlInfoInit,
  0x00002004, (ProcWord)&CtrlInfoKill,
  0x0000201A, (ProcWord)&CtrlInfoLoad,
  0x0000100B,
  0
};
#pragma pop
