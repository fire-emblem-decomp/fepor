#include "m2c/m2c_prelude.h"
#include "game/map/terrain_info_work.h"
#include "game/system/proc_record.h"
#include "game/map/map_objects_list.h"
#include "game/system/database_tables.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/map/map_grids.h"
#include "game/port_wide.h"
#include "game/system/proc_commands.h"
#include "game/map/terrain_ids.h"
#include "game/text/text_colors.h"
#include "game/proto/text_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/map_object_find.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/gx_cache.h"
#include "game/proto/terrain_info.h"
#include "game/proto/bm_state.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the panel at the left edge of the map (E_TerInfo): the terrain under the cursor with what it gives, the goal of the chapter and
// the turns that are left

// the pictures of window/terrain.cms, one file for each language
typedef enum TerrainPicture {
  TERRAIN_PICTURE_BOX,
  // the two parts of the bar behind the goal and the turns
  TERRAIN_PICTURE_BAR_END,
  TERRAIN_PICTURE_BAR,
  // the words "goal" and "turn" and the large digits
  TERRAIN_PICTURE_WORDS,
  TERRAIN_PICTURE_DIGITS,
  TERRAIN_PICTURE_GOALS,
  TERRAIN_PICTURE_GOAL_DIGITS,
  TERRAIN_PICTURE_GOAL_TURNS,
  // the labels in front of the numbers: avoid, defense and resistance, shots, hp
  TERRAIN_PICTURE_BONUSES,
  TERRAIN_PICTURE_SHOTS,
  TERRAIN_PICTURE_HP
} TerrainPicture;

// the labels of lbl_80293F08
enum TerrainInfoLabel {
  LABEL_SLIDE_IN = 1,
  LABEL_SLIDE_OUT,
  LABEL_SHOW,
  LABEL_HIDE
};

#pragma push
#pragma force_active on
// names of the header for the events of the map, no code uses them here
PORT_SECTION(".rodata") const char *const lbl_802762F0[28] = {
  "-", "C", "B", "A", "\202\310\202\265", "\203v\203\214\203C\203\204\201[", "\202b\202o",
  "Terminate", "Skip", "Opened", "Mine", "Fragile", "Unused", "Torch", "Shooter", "Unused2", "Pit", "Rock", "Tmp",
  "DoorOpened", "RoofOpened", "TBoxOpened", "VillageVisited", "VillageDestroyed", "FalledPit", "FalledRock", "Animated", "Hide"
};
#pragma pop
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
  P[16] = "E_TerInfo";
}

EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 TYPE);
EvEntry80335B58 *MapObjectFindNear(void *LIST, s8 X, s8 Y, u8 TYPE);
void TerrainInfoEnd(TerrainInfoProc *PROC);
void TerrainInfoLoaded(void *CONTEXT);
void TerrainInfoDraw(TerrainInfoProc *PROC);
void TerrainInfoDrawTurn(ResFixHdr *PICTURES, s32 TURNS, s32 ALPHA, f32 X, f32 Y);
s32 TerrainInfoDrawGoal(ResFixHdr *PICTURES, s32 ALPHA, f32 X, f32 Y);
void TerrainInfoDrawTerrain(TerrainInfoProc *PROC, ResFixHdr *PICTURES, s32 ALPHA, f32 X, f32 Y);
void TerrainInfoDrawLabel(ResFixHdr *PICTURES, s32 WIDTH, s32 LABEL, f32 X, f32 Y);
extern ProcWord lbl_80293F08[];

/* tu file TerrainInfoHide */
#pragma push
#pragma force_active on
void TerrainInfoHide(void) {
  Proc802B0BB8 *PROC = ProcFind(lbl_80293F08);
  if (PROC) {
    ProcGoto(PROC, LABEL_HIDE);
  }
}
#pragma pop

/* tu file TerrainInfoShow */
#pragma push
#pragma force_active on
void TerrainInfoShow(void) {
  Proc802B0BB8 *PROC = ProcFind(lbl_80293F08);
  if (PROC) {
    ProcGoto(PROC, LABEL_SHOW);
  }
}
#pragma pop

/* tu file TerrainInfoSlideOut */
#pragma push
#pragma force_active on
void TerrainInfoSlideOut(void) {
  Proc802B0BB8 *PROC = ProcFind(lbl_80293F08);
  if (PROC) {
    ProcGoto(PROC, LABEL_SLIDE_OUT);
  }
}
#pragma pop

/* tu file TerrainInfoSlideIn */
#pragma push
#pragma force_active on
void TerrainInfoSlideIn(void) {
  Proc802B0BB8 *PROC = ProcFind(lbl_80293F08);
  if (PROC) {
    ProcGoto(PROC, LABEL_SLIDE_IN);
  }
}
#pragma pop

/* tu file TerrainInfoClose */
#pragma push
#pragma force_active on
void TerrainInfoClose(void) {
  ProcEndScript(lbl_80293F08);
}
#pragma pop

/* tu file TerrainInfoOpen */
#pragma push
#pragma force_active on
void TerrainInfoOpen(sptr PARENT) {
  ProcStart(lbl_80293F08, (void *)PARENT);
}
#pragma pop

/* tu file TerrainInfoPutAway */
#pragma push
#pragma force_active on
void TerrainInfoPutAway(TerrainInfoProc *PROC) {
  PROC->W.FRAME = 0;
  PROC->W.X = -255.0f;
  PROC->W.ALPHA = 0;
}
#pragma pop

/* tu file TerrainInfoPutInPlace */
#pragma push
#pragma force_active on
void TerrainInfoPutInPlace(TerrainInfoProc *PROC) {
  PROC->W.FRAME = PROC->W.DURATION;
  PROC->W.X = 0.0f;
  PROC->W.ALPHA = PROC->W.TARGET_ALPHA;
}
#pragma pop

/* tu file TerrainInfoSlideOutTick */
#pragma push
#pragma force_active on
void TerrainInfoSlideOutTick(TerrainInfoProc *PROC) {
  if (PROC->W.FRAME != 0) {
    PROC->W.FRAME--;
  }
  PROC->W.ALPHA = (s8)EaseStraight(0.0f, PROC->W.TARGET_ALPHA, PROC->W.DURATION, PROC->W.FRAME);
  PROC->W.X = EaseOut(2, -200.0f, 0.0f, PROC->W.DURATION, PROC->W.FRAME);
  if (PROC->W.FRAME == 0) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file TerrainInfoSlideInTick */
#pragma push
#pragma force_active on
void TerrainInfoSlideInTick(TerrainInfoProc *PROC) {
  if (PROC->W.FRAME < PROC->W.DURATION) {
    PROC->W.FRAME++;
  }
  PROC->W.ALPHA = (s8)EaseStraight(0.0f, PROC->W.TARGET_ALPHA, PROC->W.DURATION, PROC->W.FRAME);
  PROC->W.X = EaseOut(2, -200.0f, 0.0f, PROC->W.DURATION, PROC->W.FRAME);
  if (PROC->W.FRAME == PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file TerrainInfoEnd */
#pragma push
#pragma force_active on
void TerrainInfoEnd(TerrainInfoProc *PROC) {
  ResFixHdr *PICTURES = PROC->W.PICTURES;
  if (PICTURES != NULL) {
    TexturesRelease(PICTURES);
  }
}
#pragma pop

/* tu file TerrainInfoInit */
#pragma push
#pragma force_active on
void TerrainInfoInit(TerrainInfoProc *PROC) {
  char *PATH;

  PROC->W.X = 0.0f;
  PROC->W.Y = 0.0f;
  PROC->W.ALPHA = 0;
  PROC->W.TARGET_ALPHA = 0xC0;
  PROC->W.DURATION = 10;
  PROC->W.FRAME = 0;
  PROC->W.F3C = 0;
  PROC->W.SHOOTER_ITEMS[0] = 0;
  PROC->W.SHOOTER_NAMES[0] = 0;
  PROC->W.SHOOTER_ITEMS[1] = 0;
  PROC->W.SHOOTER_NAMES[1] = 0;
  PROC->W.SHOOTER_ITEMS[2] = 0;
  PROC->W.SHOOTER_NAMES[2] = 0;
  PROC->W.SHOOTER_ITEMS[3] = 0;
  PROC->W.SHOOTER_NAMES[3] = 0;
  PROC->W.PICTURES = 0;
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    PATH = "window/terrain.cms";
    break;
  case LANGUAGE_GERMAN:
    PATH = "window/terrain_ge.cms";
    break;
  case LANGUAGE_FRENCH:
    PATH = "window/terrain_fr.cms";
    break;
  case LANGUAGE_SPANISH:
    PATH = "window/terrain_sp.cms";
    break;
  case LANGUAGE_ITALIAN:
    PATH = "window/terrain_it.cms";
    break;
  case LANGUAGE_ENGLISH:
  default:
    PATH = "window/terrain_en.cms";
    break;
  }
  PreLoadOpen(PATH, TerrainInfoLoaded, PROC);
  AutoCall(TerrainInfoDraw, (sptr)PROC);
}
#pragma pop

/* tu file TerrainInfoLoaded */
#pragma push
#pragma force_active on
// the file is there
void TerrainInfoLoaded(void *CONTEXT) {
  TerrainInfoProc *PROC = (TerrainInfoProc *)CONTEXT;
  char *PATH;
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    PATH = "window/terrain.cms";
    break;
  case LANGUAGE_GERMAN:
    PATH = "window/terrain_ge.cms";
    break;
  case LANGUAGE_FRENCH:
    PATH = "window/terrain_fr.cms";
    break;
  case LANGUAGE_SPANISH:
    PATH = "window/terrain_sp.cms";
    break;
  case LANGUAGE_ITALIAN:
    PATH = "window/terrain_it.cms";
    break;
  default:
    PATH = "window/terrain_en.cms";
    break;
  }
  PROC->W.PICTURES = TexturesLoad(PATH);
}
#pragma pop

/* tu file TerrainInfoDraw */
#pragma push
#pragma use_lmw_stmw on

// what comes next is a picture, with its places counted from X and Y
static inline void use_picture(ResFixHdr *PICTURES, f32 X, f32 Y, s32 PICTURE) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, 100.0f, 1.0f);
  Gfx2DStatePicture(PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
}

static inline void use_faded_picture(ResFixHdr *PICTURES, f32 X, f32 Y, s32 PICTURE, s32 ALPHA) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, 100.0f, 1.0f);
  Gfx2DStatePicture(PICTURES, PICTURE, 0x11);
  Gfx2DStateAlpha(ALPHA);
  Gfx2DStateEnd();
}

static inline void use_picture_here(ResFixHdr *PICTURES, s32 PICTURE) {
  Gfx2DStateBegin();
  Gfx2DStatePicture(PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
}

// draws a part of the picture, the one of its size at PICTURE_X and PICTURE_Y
static inline void draw_part(f32 X, f32 Y, f32 PICTURE_X, f32 PICTURE_Y, f32 WIDTH, f32 HEIGHT) {
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(X, Y, PICTURE_X, PICTURE_Y, WIDTH, HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the bar behind the goal and the turns, made of PARTS pieces 8 pixels wide. the last one is its end
static inline void draw_bar(ResFixHdr *PICTURES, f32 X, f32 Y, s32 ALPHA, s32 PARTS) {
  s32 i;

  use_faded_picture(PICTURES, X, Y, TERRAIN_PICTURE_BAR, ALPHA);
  for (i = 0; i < PARTS - 1; i++) {
    draw_part(i * 8, 0.0f, 0.0f, 0.0f, 8.0f, 8.0f);
  }
  use_faded_picture(PICTURES, X, Y, TERRAIN_PICTURE_BAR_END, ALPHA);
  draw_part((PARTS - 1) * 8, -6.0f, 0.0f, 0.0f, 40.0f, 16.0f);
  Gfx2DStateReset();
}

#pragma force_active on
void TerrainInfoDraw(TerrainInfoProc *PROC) {
  s32 ALPHA;
  s32 TWICE;

  if (PROC->W.ALPHA != 0 && PROC->W.PICTURES != NULL && (u32)lbl_8033A708.OPT.F.TERRAIN_WINDOW_OFF != 1) {
    TWICE = PROC->W.ALPHA * 2;
    ALPHA = TWICE;
    if (TWICE > 0xFF) {
      ALPHA = 0xFF;
    }
    TerrainInfoDrawTerrain(PROC, PROC->W.PICTURES, ALPHA, 32.0f + PORT_HUD_LEFT(PROC->W.X), 32.0f + PROC->W.Y);
    draw_bar(PROC->W.PICTURES, PORT_HUD_LEFT(PROC->W.X), 107.0f + PROC->W.Y, ALPHA,
      (TerrainInfoDrawGoal(PROC->W.PICTURES, ALPHA, 24.0f + PORT_HUD_LEFT(PROC->W.X), 71.0f + PROC->W.Y) + 7) / 8);
    if (lbl_8033A708.TURN != 0) {
      draw_bar(PROC->W.PICTURES, PORT_HUD_LEFT(PROC->W.X), 147.0f + PROC->W.Y, ALPHA, 14);
      TerrainInfoDrawTurn(PROC->W.PICTURES, lbl_8033A708.TURN, ALPHA, 24.0f + PORT_HUD_LEFT(PROC->W.X), 117.0f + PROC->W.Y);
    }
    Gfx2DStateReset();
  }
}
#pragma pop

/* tu file TerrainInfoDrawTurn */
#pragma push
#pragma force_active on
// the word "turn" and the number of the turn, with its digits from right to left
void TerrainInfoDrawTurn(ResFixHdr *PICTURES, s32 TURN, s32 ALPHA, f32 X, f32 Y) {
  use_faded_picture(PICTURES, X, Y, TERRAIN_PICTURE_WORDS, ALPHA);
  Gfx2DBeginDraw(1);
  // X goes on as the place of the last digit
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    Gfx2DSetPiece(64.0f, 12.0f, 0.0f, 26.0f, 42.0f, 14.0f);
    X = 45.0f;
    break;
  case LANGUAGE_GERMAN:
    Gfx2DSetPiece(0.0f, 11.0f, 1.0f, 26.0f, 33.0f, 15.0f);
    X = 77.0f;
    break;
  case LANGUAGE_FRENCH:
    Gfx2DSetPiece(0.0f, 11.0f, 1.0f, 26.0f, 38.0f, 15.0f);
    X = 77.0f;
    break;
  case LANGUAGE_SPANISH:
    Gfx2DSetPiece(0.0f, 11.0f, 1.0f, 26.0f, 47.0f, 15.0f);
    X = 85.0f;
    break;
  case LANGUAGE_ITALIAN:
    Gfx2DSetPiece(0.0f, 11.0f, 1.0f, 26.0f, 47.0f, 15.0f);
    X = 85.0f;
    break;
  default:
    Gfx2DSetPiece(0.0f, 11.0f, 1.0f, 26.0f, 37.0f, 15.0f);
    X = 77.0f;
    break;
  }
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  while (TURN != 0) {
    draw_part(X, 0.0f, (TURN % 10) * 19, 0.0f, 19.0f, 24.0f);
    X -= 17.0f;
    TURN = TURN / 10;
  }
  Gfx2DStateReset();
}
#pragma pop

/* tu file TerrainInfoDrawGoal */
#pragma push
#pragma use_lmw_stmw on

// the width of the words for each GoalKind
typedef struct GoalWidths {
  u8 WIDTH[9];
} GoalWidths;

static const GoalWidths WIDTHS_JAPANESE = {0x60, 0x28, 0x50, 0x28, 0x28, 0x28, 0x28, 0x58, 0x40};
static const GoalWidths WIDTHS_ENGLISH = {0x70, 0x38, 0x38, 0x50, 0x48, 0x40, 0x40, 0x60, 0x2C};
static const GoalWidths WIDTHS_ITALIAN = {0x70, 0x60, 0x58, 0x50, 0x4C, 0x38, 0x40, 0x68, 0x2C};
static const GoalWidths WIDTHS_SPANISH = {0x60, 0x40, 0x70, 0x58, 0x60, 0x48, 0x40, 0x50, 0x28};
static const GoalWidths WIDTHS_GERMAN = {0x58, 0x58, 0x58, 0x6C, 0x60, 0x40, 0x50, 0x68, 0x2C};
static const GoalWidths WIDTHS_FRENCH = {0x84, 0x4E, 0x56, 0x58, 0x50, 0x28, 0x60, 0x74, 0x2C};

#pragma force_active on
// the word "goal", the goal of the chapter and the turns it is for. returns how wide all of it is
s32 TerrainInfoDrawGoal(ResFixHdr *PICTURES, s32 ALPHA, f32 X, f32 Y) {
  s8 GOAL;
  s8 TURNS;
  s32 END;
  s32 GOAL_WIDTH;
  u8 WIDTH;

  GOAL = 0;
  TURNS = 0;
  BMGetGoalKind(&lbl_8033A708, 0, &GOAL, (u8 *)&TURNS);
  use_faded_picture(PICTURES, X, Y, TERRAIN_PICTURE_WORDS, ALPHA);
  Gfx2DBeginDraw(1);
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    Gfx2DSetPiece(0.0f, 16.0f, 43.0f, 26.0f, 56.0f, 14.0f);
    END = 64;
    break;
  case LANGUAGE_GERMAN:
    Gfx2DSetPiece(0.0f, 16.0f, 34.0f, 26.0f, 79.0f, 15.0f);
    END = 56;
    break;
  case LANGUAGE_FRENCH:
    Gfx2DSetPiece(0.0f, 16.0f, 39.0f, 26.0f, 72.0f, 15.0f);
    END = 48;
    break;
  case LANGUAGE_SPANISH:
    Gfx2DSetPiece(0.0f, 16.0f, 48.0f, 26.0f, 89.0f, 19.0f);
    END = 56;
    break;
  case LANGUAGE_ITALIAN:
    Gfx2DSetPiece(0.0f, 16.0f, 48.0f, 26.0f, 92.0f, 18.0f);
    END = 56;
    break;
  default:
    Gfx2DSetPiece(0.0f, 14.0f, 39.0f, 26.0f, 37.0f, 17.0f);
    END = 48;
    break;
  }
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  {
    GoalWidths FRENCH;
    GoalWidths GERMAN;
    GoalWidths SPANISH;
    GoalWidths ITALIAN;
    GoalWidths ENGLISH;
    GoalWidths JAPANESE;
    s32 KIND;

    JAPANESE = WIDTHS_JAPANESE;
    ENGLISH = WIDTHS_ENGLISH;
    ITALIAN = WIDTHS_ITALIAN;
    SPANISH = WIDTHS_SPANISH;
    GERMAN = WIDTHS_GERMAN;
    FRENCH = WIDTHS_FRENCH;
    KIND = GOAL;

    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      WIDTH = JAPANESE.WIDTH[KIND];
      break;
    case LANGUAGE_GERMAN:
      WIDTH = GERMAN.WIDTH[KIND];
      break;
    case LANGUAGE_FRENCH:
      WIDTH = FRENCH.WIDTH[KIND];
      break;
    case LANGUAGE_SPANISH:
      WIDTH = SPANISH.WIDTH[KIND];
      break;
    case LANGUAGE_ITALIAN:
      WIDTH = ITALIAN.WIDTH[KIND];
      break;
    default:
      WIDTH = ENGLISH.WIDTH[KIND];
      break;
    }
  }
  GOAL_WIDTH = WIDTH;
  use_picture_here(PICTURES, TERRAIN_PICTURE_GOALS);
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(END - 8, 10.0f, 0.0f, GOAL * 25, GOAL_WIDTH, 25.0f);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  END += GOAL_WIDTH;
  if (TURNS != 0) {
    use_picture_here(PICTURES, TERRAIN_PICTURE_GOAL_DIGITS);
    END += Gfx2DDrawNumber(END - 8, 11, 0, 0, 16, 24, 12, TURNS, 1) * 8;
    use_picture_here(PICTURES, TERRAIN_PICTURE_GOAL_TURNS);
    draw_part(END + 4, 11.0f, 0.0f, 0.0f, 56.0f, 24.0f);
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      END += 0x48;
      break;
    case LANGUAGE_GERMAN:
      END += 0x44;
      break;
    case LANGUAGE_FRENCH:
      END += 0x44;
      break;
    case LANGUAGE_SPANISH:
      END += 0x48;
      break;
    case LANGUAGE_ITALIAN:
      END += 0x20;
      break;
    default:
      END += 0x48;
      break;
    }
  }
  Gfx2DStateReset();
  return END;
}
#pragma pop

/* tu file TerrainInfoDrawTerrain */
#pragma push
#pragma use_lmw_stmw on
#define BOX_WIDTH 144
// the digits of the small numbers
#define DIGIT_WIDTH 11
#define DIGIT_HEIGHT 26
#define DIGIT_STEP 9

static inline void draw_number(ResFixHdr *PICTURES, f32 X, f32 Y, s32 NUMBER_X, s32 NUMBER) {
  use_picture(PICTURES, X, Y, TERRAIN_PICTURE_DIGITS);
  Gfx2DDrawNumber(NUMBER_X, 26, 0, 0, DIGIT_WIDTH, DIGIT_HEIGHT, DIGIT_STEP, NUMBER, 0);
}

static inline void draw_hp(ResFixHdr *PICTURES, f32 X, f32 Y, s32 NUMBER_X, EvEntry80335B58 *EVENT) {
  use_picture(PICTURES, X, Y, TERRAIN_PICTURE_DIGITS);
  Gfx2DDrawNumber(NUMBER_X, 26, 0, 0, DIGIT_WIDTH, DIGIT_HEIGHT, DIGIT_STEP, EVENT->HP, 0);
}

#pragma force_active on
// the box with the terrain: its name, and below it what the tile gives, the hp of a wall or a door that can be broken, or the shots of a
// ballista
void TerrainInfoDrawTerrain(TerrainInfoProc *PROC, ResFixHdr *PICTURES, s32 ALPHA, f32 X, f32 Y) {
  s8 TILE_Y;
  Tbl8037548C *TERRAIN;
  char *NAME;
  s8 TILE_X;
  u8 ID;
  EvEntry80335B58 *EVENT;
  ResFixA *LABEL;
  s32 PLACE;
  u8 SHOTS;
  s32 i;

  NAME = NULL;
  Gfx2DStateBegin();
  Gfx2DStateAlpha(ALPHA);
  Gfx2DStateEnd();
  TILE_X = (s32)lbl_8033A708.GRID_X;
  TILE_Y = (s32)lbl_8033A708.GRID_Y;
  ID = lbl_802D49F8.terrain[TILE_X + (TILE_Y << 6)];
  if ((s32)ID >= 0) {
    TERRAIN = TerrainGet(ID);
    switch (ID) {
    case TERRAIN_GATE:
    case TERRAIN_DOOR:
    case TERRAIN_BREAKABLE_DOOR:
      NAME = TerrainGetMessage(TERRAIN);
      EVENT = MapObjectFind(&MAP_OBJECTS, TILE_X, TILE_Y, MAP_EVENT_FRAGILE);
      if (EVENT != NULL && EVENT->HP != 0) {
        LABEL = TexturesGetImage(PICTURES, TERRAIN_PICTURE_HP);
        PLACE = (112 - LABEL->width) / 2;
        TerrainInfoDrawLabel(PICTURES, LABEL->width, 2, X + PLACE, 24.0f + Y);
        PLACE += LABEL->width + 16;
        draw_hp(PICTURES, X, Y, PLACE, EVENT);
        break;
      }
      goto bonuses;
    case TERRAIN_BALLISTA:
    case TERRAIN_ONAGER:
      EVENT = MapObjectFindNear(&MAP_OBJECTS, TILE_X, TILE_Y, MAP_EVENT_SHOOTER);
      if (EVENT != NULL) {
        SHOTS = EVENT->SHOTS;
        LABEL = TexturesGetImage(PICTURES, TERRAIN_PICTURE_SHOTS);
        PLACE = (112 - LABEL->width) / 2;
        TerrainInfoDrawLabel(PICTURES, LABEL->width, 1, X + PLACE, 24.0f + Y);
        PLACE += LABEL->width + 16;
        draw_number(PICTURES, X, Y, PLACE, SHOTS);
        if (PROC->W.SHOOTER_ITEMS[0] == 0) {
          PROC->W.SHOOTER_ITEMS[0] = ((ItemRec *)ItemGetByIID("IID_LONGARCH"))->uidx;
          PROC->W.SHOOTER_ITEMS[1] = ((ItemRec *)ItemGetByIID("IID_IRONARCH"))->uidx;
          PROC->W.SHOOTER_ITEMS[2] = ((ItemRec *)ItemGetByIID("IID_KILLERARCH"))->uidx;
          PROC->W.SHOOTER_ITEMS[3] = ((ItemRec *)ItemGetByIID("IID_ONAGER"))->uidx;
          PROC->W.SHOOTER_NAMES[0] = MessageGet("MT_\203A\201[\203`\202\353");
          PROC->W.SHOOTER_NAMES[1] = MessageGet("MT_\203A\201[\203`\202\240");
          PROC->W.SHOOTER_NAMES[2] = MessageGet("MT_\203A\201[\203`\202\253");
          PROC->W.SHOOTER_NAMES[3] = MessageGet("MT_\223\212\220\316\212\355");
        }
        for (i = 0; i < 4; i++) {
          if (PROC->W.SHOOTER_ITEMS[i] == EVENT->ITEM) {
            NAME = PROC->W.SHOOTER_NAMES[i];
            break;
          }
        }
      } else {
        // "no shooter placed", for whoever makes the map
        NAME = "\203V\203\205\201[\203^\201[\226\242\224z\222u!";
      }
      break;
    default:
    bonuses: {
      const Tbl8037548CStats *STATS = PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS);
      s32 AVOID = STATS->a;
      s32 DEFENSE = STATS->b;
      s32 RESISTANCE = STATS->c;
      TerrainInfoDrawLabel(PICTURES, -1, 0, X, Y);
      use_picture(PICTURES, X, Y, TERRAIN_PICTURE_DIGITS);
      Gfx2DDrawNumber(40, 26, 0, 0, DIGIT_WIDTH, DIGIT_HEIGHT, DIGIT_STEP, AVOID, 0);
      Gfx2DDrawNumber(80, 26, 0, 0, DIGIT_WIDTH, DIGIT_HEIGHT, DIGIT_STEP, DEFENSE, 0);
      Gfx2DDrawNumber(128, 26, 0, 0, DIGIT_WIDTH, DIGIT_HEIGHT, DIGIT_STEP, RESISTANCE, 0);
      NAME = TerrainGetMessage(TERRAIN);
      break;
    }
    }
  }
  if (NAME != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(X, 1.0f + Y, 100.0f, 1.0f);
    Gfx2DStateTexture(NULL, 0x13);
    Gfx2DStateEnd();
    {
      s32 WIDTH = TextWidth(NAME, -1, 1.0f);
      TextQueueStyled((BOX_WIDTH - WIDTH) / 2, -1, TEXT_WHITE, 0, 1, NAME, 1.0f, 0.0f);
    }
  }
  use_picture(PICTURES, X, Y, TERRAIN_PICTURE_BOX);
  draw_part(0.0f, 0.0f, 0.0f, 0.0f, 144.0f, 48.0f);
  // the dark field behind the name
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(2);
  Gfx2DSetCorner1(4.0f, 3.0f, 0.0f, 0.0f);
  Gfx2DSetCorner2(142.0f, 23.0f, 0.0f, 0.0f);
  Gfx2DSetColor(0, 0, 0x2C, 0x66);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateReset();
}
#pragma pop

/* tu file TerrainInfoDrawLabel */
#pragma push
#pragma force_active on
// the labels in front of the numbers: 0 the three bonuses of a tile, 1 the shots of a ballista, 2 hp
void TerrainInfoDrawLabel(ResFixHdr *PICTURES, s32 WIDTH, s32 LABEL, f32 X, f32 Y) {
  switch (LABEL) {
  case 0:
    use_picture(PICTURES, X, Y, TERRAIN_PICTURE_BONUSES);
    draw_part(6.0f, 24.0f, 0.0f, 0.0f, 25.0f, 16.0f);
    draw_part(51.0f, 24.0f, 26.0f, 0.0f, 21.0f, 16.0f);
    draw_part(92.0f, 24.0f, 48.0f, 0.0f, 24.0f, 16.0f);
    return;
  case 1:
    use_picture(PICTURES, X, Y, TERRAIN_PICTURE_SHOTS);
    draw_part(0.0f, 0.0f, 0.0f, 0.0f, WIDTH, 16.0f);
    return;
  case 2:
    use_picture(PICTURES, X, Y, TERRAIN_PICTURE_HP);
    draw_part(0.0f, 0.0f, 0.0f, 0.0f, WIDTH, 24.0f);
    return;
  }
}
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_80293F08[28] = {
  0x00002003, (ProcWord)"E_TerInfo",
  0x00001007,
  0x00002004, (ProcWord)&TerrainInfoEnd,
  0x0000200F, (ProcWord)&TerrainInfoInit,
  0x0000100A,
  // waits for the next command
  0x00001001,
  0x0000100B,
  0x00011001,
  0x0000201A, (ProcWord)&TerrainInfoSlideInTick,
  0x0000100C,
  0x00021001,
  0x0000201A, (ProcWord)&TerrainInfoSlideOutTick,
  0x0000100C,
  0x00031001,
  0x0000200F, (ProcWord)&TerrainInfoPutInPlace,
  0x0000100C,
  0x00041001,
  0x0000200F, (ProcWord)&TerrainInfoPutAway,
  0x0000100C,
  0x00000000,
  0x00000000
};
#pragma pop
