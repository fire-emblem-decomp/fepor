#include "m2c/m2c_prelude.h"
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
#include "game/save/system_record.h"
#include "game/map/game_state.h"
#include "game/map/unit_info_work.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gxcolor.h"
#include "game/map/map_grids.h"
#include "game/menu/unit_status_display.h"
#include "game/event/sprite.h"
#include "game/text/text_colors.h"
#include "game/vec3.h"
#include "game/proto/item_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/text_draw.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/icon_sheet.h"
#include "game/proto/file_cache.h"
#include "game/proto/face.h"
#include "game/proto/item_draw.h"
#include "game/proto/unit_info.h"

// the balloon over the unit under the cursor (E_UnitInfo): its face, name, level, hp, states and weapon, or the gauge of a laguz

s8 UnitGetMaxHP(Unit802BB9C4 *UNIT);
#ifdef __MWERKS__
s8 UnitGetGauge(Unit802BB9C4 *UNIT);
#else
PORT_C_ENTRY u8 UnitGetGauge(Unit802BB9C4 *UNIT);
#endif

#pragma readonly_strings on
#pragma pool_strings on
#pragma force_active off
// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "\223\372\226\173\214\352";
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
  P[23] = "E_UnitInfo";
  P[24] = "window/fukidasi.cms";
  P[25] = "window/fukidasi_ge.cms";
  P[26] = "window/fukidasi_fr.cms";
  P[27] = "window/fukidasi_sp.cms";
  P[28] = "window/fukidasi_it.cms";
  P[29] = "window/fukidasi_en.cms";
}

extern ProcWord UNIT_INFO_SCRIPT[42];

// the labels of the script
enum UnitInfoLabel {
  UNIT_INFO_IDLE,
  UNIT_INFO_FOLLOW,
  UNIT_INFO_FADE_IN,
  UNIT_INFO_FADE_OUT,
  // these four are for other files: they start or end the balloon, at once or with a fade
  UNIT_INFO_START_FADING,
  UNIT_INFO_END_FADING,
  UNIT_INFO_START,
  UNIT_INFO_END
};

// the pictures in window/fukidasi.tpl
enum BalloonPicture {
  BALLOON_FRAME,
  BALLOON_GAUGE,
  BALLOON_GAUGE_FILLING = 3,
  BALLOON_GAUGE_EMPTYING,
  BALLOON_BEAST,
  BALLOON_BIRD,
  BALLOON_DRAGON = 9
};

#pragma push
#pragma force_active on
// where the balloon is. returns 0 without one
u8 UnitInfoGetPosition(s32 *X, s32 *Y) {
  UnitInfoProc *PROC = PROC_VIEW_OF(UnitInfoProc, ProcFind(UNIT_INFO_SCRIPT));
  if (PROC != NULL) {
    *X = PROC->W.X;
    *Y = PROC->W.Y;
    return 1;
  }
  return 0;
}

static inline void go_to(s32 LABEL) {
  Proc802B0BB8 *PROC = ProcFind(UNIT_INFO_SCRIPT);
  if (PROC) {
    ProcGoto(PROC, LABEL);
  }
}

void UnitInfoHide(void) {
  go_to(UNIT_INFO_END);
}

void UnitInfoShow(void) {
  go_to(UNIT_INFO_START);
}

void UnitInfoFadeOut(void) {
  go_to(UNIT_INFO_END_FADING);
}

void UnitInfoFadeIn(void) {
  go_to(UNIT_INFO_START_FADING);
}

void UnitInfoClose(void) {
  ProcEndScript(UNIT_INFO_SCRIPT);
}

void UnitInfoOpen(sptr PARENT) {
  ProcStart(UNIT_INFO_SCRIPT, (Proc802B0BB8 *)PARENT);
}
#pragma pop

PORT_SECTION(".sdata2") GXColor lbl_80377DF0 = {255, 255, 255, 255};
PORT_SECTION(".sdata2") GXColor lbl_80377DF4 = {255, 255, 255, 255};
PORT_SECTION(".sdata2") GXColor lbl_80377DF8 = {255, 255, 255, 128};

#pragma push
#pragma force_active on
void UnitInfoFadingOut(UnitInfoProc *PROC) {
  if (PROC->W.FADE_FRAME != 0) {
    PROC->W.FADE_FRAME--;
  }
  PROC->W.ALPHA = EaseStraight(0.0f, PROC->W.TARGET_ALPHA, PROC->W.FADE_DURATION, PROC->W.FADE_FRAME);
  if (PROC->W.FADE_FRAME == 0) {
    ProcWake(PROC_OF(PROC));
    PROC->W.UNIT = NULL;
  }
}

static inline Unit802BB9C4 *unit_at(s8 X, s8 Y) {
  u8 ID = (lbl_802D49F8.units + X + (Y << 6))[0];
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// the number of the unit under the cursor
#define ID_AT_CURSOR ((lbl_802D49F8.units + (s8)lbl_8033A708.GRID_X)[(s8)lbl_8033A708.GRID_Y << 6])

// begins the fade that ends the balloon, there is none without a unit
void UnitInfoStartFadeOut(UnitInfoProc *PROC) {
  PROC->W.UNIT = unit_at(lbl_8033A708.GRID_X, lbl_8033A708.GRID_Y);
  if (PROC->W.UNIT == NULL) {
    ProcGoto(PROC_OF(PROC), UNIT_INFO_END);
  }
}

void UnitInfoFadingIn(UnitInfoProc *PROC) {
  if (PROC->W.FADE_FRAME < PROC->W.FADE_DURATION) {
    PROC->W.FADE_FRAME++;
  }
  PROC->W.ALPHA = EaseStraight(0.0f, PROC->W.TARGET_ALPHA, PROC->W.FADE_DURATION, PROC->W.FADE_FRAME);
  if (PROC->W.FADE_FRAME == PROC->W.FADE_DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}

void UnitInfoStartFadeIn(UnitInfoProc *PROC) {
  u8 ID = ID_AT_CURSOR;
  PROC->W.UNIT = ID != 0 ? &lbl_802BB9C4[ID - 1] : NULL;
  PROC->W.PORTRAIT = -1;
  if (PROC->W.UNIT == NULL) {
    ProcGoto(PROC_OF(PROC), UNIT_INFO_START);
  }
}

// follows the cursor from unit to unit, with a fade when it comes from or goes to an empty tile
void UnitInfoFollow(UnitInfoProc *PROC) {
  Unit802BB9C4 *UNIT = unit_by_id(ID_AT_CURSOR);
  if (UNIT != NULL) {
    if (PROC->W.UNIT == NULL) {
      ProcGoto(PROC_OF(PROC), UNIT_INFO_FADE_IN);
    }
    if (PROC->W.UNIT != UNIT) {
      PROC->W.PORTRAIT = -1;
    }
    PROC->W.UNIT = UNIT;
  } else if (PROC->W.UNIT != NULL) {
    ProcGoto(PROC_OF(PROC), UNIT_INFO_FADE_OUT);
  }
}

void UnitInfoShowNow(UnitInfoProc *PROC) {
  u8 ID = ID_AT_CURSOR;
  Unit802BB9C4 *UNIT = ID != 0 ? &lbl_802BB9C4[ID - 1] : NULL;
  if (UNIT != NULL) {
    PROC->W.FADE_FRAME = PROC->W.FADE_DURATION;
    PROC->W.ALPHA = PROC->W.TARGET_ALPHA;
    PROC->W.UNIT = UNIT;
  } else {
    PROC->W.FADE_FRAME = 0;
    PROC->W.ALPHA = 0;
    PROC->W.UNIT = NULL;
  }
}

void UnitInfoHideNow(UnitInfoProc *PROC) {
  PROC->W.FADE_FRAME = 0;
  PROC->W.ALPHA = 0;
  PROC->W.PORTRAIT = -1;
  PROC->W.UNIT = NULL;
}

void UnitInfoKill(UnitInfoProc *PROC) {
  struct ResFixHdr *PICTURES = PROC->W.PICTURES;
  if (PICTURES != NULL) {
    TexturesRelease(PICTURES);
  }
  PROC->W.PICTURES = NULL;
}

void UnitInfoLoad(UnitInfoProc *PROC);
void UnitInfoDraw(UnitInfoProc *PROC);
void UnitInfoDrawGauge(s32 X, s32 Y, UnitInfoProc *PROC);

static inline char *balloon_pictures(void) {
  char *PATH;
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    PATH = "window/fukidasi.cms";
    break;
  case LANGUAGE_GERMAN:
    PATH = "window/fukidasi_ge.cms";
    break;
  case LANGUAGE_FRENCH:
    PATH = "window/fukidasi_fr.cms";
    break;
  case LANGUAGE_SPANISH:
    PATH = "window/fukidasi_sp.cms";
    break;
  case LANGUAGE_ITALIAN:
    PATH = "window/fukidasi_it.cms";
    break;
  default:
    PATH = "window/fukidasi_en.cms";
    break;
  }
  return PATH;
}

void UnitInfoInit(UnitInfoProc *PROC) {
  PROC->W.PORTRAIT = -1;
  PROC->W.ALPHA = 0;
  PROC->W.FADE_FRAME = 0;
  PROC->W.TARGET_ALPHA = 224;
  PROC->W.FADE_DURATION = 4;
  PROC->W.F34 = 0;
  PROC->W.UNIT = NULL;
  PROC->W.X = -1;
  PROC->W.Y = -1;
  PROC->W.PICTURES = NULL;
  PreLoadOpen(balloon_pictures(), (void *)UnitInfoLoad, PROC);
  AutoCall((void *)UnitInfoDraw, (sptr)PROC);
}

void UnitInfoLoad(UnitInfoProc *PROC) {
  PROC->W.PICTURES = TexturesLoad(balloon_pictures());
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
// colours the frame by the army of the unit, with some light and shadow at the corners
static inline void set_army_colors(Unit802BB9C4 *UNIT) {
  s32 FACTION = (u8)UNIT->GROUP->FACTION;
  GXColor LIGHT[4] = {{191, 191, 191, 255}, {255, 255, 255, 255}, {127, 127, 127, 255}, {191, 191, 191, 255}};
  GXColor ARMY[4] = {{176, 176, 255, 255}, {255, 176, 176, 255}, {176, 255, 176, 255}, {255, 255, 128, 255}};
  GXColor CORNERS[4];
  s32 i;
  for (i = 0; i < 4; i++) {
    CORNERS[i].r = ARMY[FACTION].r * LIGHT[i].r / 255;
    CORNERS[i].g = ARMY[FACTION].g * LIGHT[i].g / 255;
    CORNERS[i].b = ARMY[FACTION].b * LIGHT[i].b / 255;
    CORNERS[i].a = ARMY[FACTION].a;
  }
  Gfx2DSetCornerColors(CORNERS[0], CORNERS[1], CORNERS[2], CORNERS[3]);
}

// everything is this deep, in front of the map
#define BALLOON_DEPTH 101.0f

static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

static inline void begin_text(void) {
  Gfx2DBeginDraw(6);
  Gfx2DSetScale(1.0f);
}

static inline void end_text(u8 RED, u8 GREEN, u8 BLUE) {
  Gfx2DSetTopColor(RED, GREEN, BLUE, 255);
  Gfx2DSetColor(RED, GREEN, BLUE, 255);
  Gfx2DEndDraw();
}

#pragma force_active on
void UnitInfoDraw(UnitInfoProc *PROC) {
  f32 X;
  SpriteInfo *FACE;
  f32 LEVEL_X;
  f32 LINE_Y;
  s32 LINE_YS;
  Unit802BB9C4Status *STATES;
  s32 INDEX;
  s32 i;
  s32 COUNT;
  s32 TURNS;
  s32 ICON_X;
  f32 Y;

  if (PROC->W.UNIT == NULL) {
    return;
  }
  {
    Vec PLACE = UnitGetScreenPos(PROC->W.UNIT, 1);
    X = (s32)(0.5f + PLACE.x);
    Y = (s32)(0.5f + PLACE.y);
  }
  PROC->W.X = X - 100.0f;
  PROC->W.Y = Y - 120.0f;
  if (PROC->W.ALPHA == 0) {
    return;
  }
  if (PROC->W.UNIT->FLAGS & (UNIT_DEAD | UNIT_BENCHED)) {
    return;
  }
  // the option Unit Window is off
  if ((u32)lbl_8033A708.OPT.F.UNIT_WINDOW_OFF == 1) {
    return;
  }
  if (PROC->W.PICTURES == NULL) {
    return;
  }
  // nothing is drawn before the face is there
  if (PROC->W.PORTRAIT < 0) {
    FACE = (SpriteInfo *)FaceGetData(UnitGetSmallPortrait(PROC->W.UNIT));
    if (FACE == NULL) {
      return;
    }
    if (FaceIsLoaded(FACE) == 0) {
      FaceRequest((u8 *)FACE, 0);
      return;
    }
    PROC->W.PORTRAIT = PORT_RD16(u16, FACE->SMALL_PICTURE);
  }

  // the states with the turns they last, from the right to the left
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, BALLOON_DEPTH, 1.0f);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  ICON_X = 110;
  STATES = &PROC->W.UNIT->ST;
  COUNT = UnitStatesGetCount(STATES);
  for (i = 0; i < COUNT; i++) {
    INDEX = COUNT - i - 1;
    IconSheetDraw(lbl_802FA7E8, ICON_X, -140, UnitStatesGetIcon(STATES, INDEX));
    switch (UnitStatesGetIcon(STATES, INDEX)) {
    case STATE_ICON_POISON:
      TURNS = STATES->POISON;
      break;
    case STATE_ICON_SLEEP:
      TURNS = STATES->SLEEP;
      break;
    case STATE_ICON_SILENCE:
      TURNS = STATES->SILENCE;
      break;
    case STATE_ICON_SHOCK:
      TURNS = STATES->SHOCK;
      break;
    case STATE_ICON_PARALYSE:
      TURNS = STATES->PARALYSE;
      break;
    default:
      TURNS = 0;
      break;
    }
    if (TURNS >= 1) {
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(-1.0f);
      Gfx2DStateTexture(NULL, 0x13);
      Gfx2DStateEnd();
      TextQueueStyled(ICON_X + 16, -140, TEXT_PINK, 0, 1, "%d", 1.0f, 0.0f, TURNS);
      move_depth(1.0f);
    }
    ICON_X -= 24;
  }

  if (UnitTstSkill(PROC->W.UNIT->SKILLS, SID_ANIMALIZE) == 0 && UnitGetWeapon(PROC->W.UNIT) != NULL) {
    DrawItemIcon(UnitGetWeapon(PROC->W.UNIT), -20, -72);
  }

  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, BALLOON_DEPTH, 1.0f);
  FaceUseSmallPicture(UnitGetSmallPortrait(PROC->W.UNIT), 0x11);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(-92.0f, -113.0f, 0.0f, 0.0f, 64.0f, 64.0f);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();

  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, BALLOON_DEPTH, 1.0f);
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  begin_text();
  Gfx2DSetTextPosition(-20.0f, -115.0f);
  Gfx2DSetText(PersonGetName(PROC->W.UNIT->PERSON));
  end_text(0, 0, 0);

  // the line with level and hp, where the frame of the language has room for it
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
  case LANGUAGE_ENGLISH:
    LEVEL_X = 25.0f;
    LINE_Y = -94.0f;
    break;
  case LANGUAGE_GERMAN:
  case LANGUAGE_ITALIAN:
    LEVEL_X = 27.0f;
    LINE_Y = -93.0f;
    break;
  case LANGUAGE_FRENCH:
  case LANGUAGE_SPANISH:
    LEVEL_X = 28.0f;
    LINE_Y = -92.0f;
    break;
  }
  begin_text();
  Gfx2DSetNumber(LEVEL_X, LINE_YS = LINE_Y, 0, 0, PROC->W.UNIT->SLEVEL);
  end_text(0, 0, 0);
  begin_text();
  Gfx2DSetTextPosition(90.0f, LINE_Y);
  Gfx2DSetText("/");
  end_text(0, 128, 0);
  begin_text();
  Gfx2DSetNumber(85, LINE_YS, 0, 0, PROC->W.UNIT->HP);
  end_text(0, 0, 0);
  begin_text();
  Gfx2DSetNumber(125, LINE_YS, 0, 0, UnitGetMaxHP(PROC->W.UNIT));
  end_text(0, 128, 0);

  if (UnitTstSkill(PROC->W.UNIT->SKILLS, SID_ANIMALIZE)) {
    UnitInfoDrawGauge(-100.0f + X, Y - 120.0f, PROC);
  } else if (UnitGetWeapon(PROC->W.UNIT) != NULL) {
    begin_text();
    Gfx2DSetTextPosition(10.0f, -72.0f);
    Gfx2DSetText(ItemSlotGetName(UnitGetWeapon(PROC->W.UNIT)));
    end_text(0, 0, 0);
  }

  Gfx2DStateBegin();
  Gfx2DStateTransform(PROC->W.X, PROC->W.Y, BALLOON_DEPTH, 1.0f);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStatePicture(PROC->W.PICTURES, BALLOON_FRAME, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetPiece(0.0f, 0.0f, 0.0f, 0.0f, 240.0f, 88.0f);
  Gfx2DSetOtherCorners();
  set_army_colors(PROC->W.UNIT);
  Gfx2DEndDraw();
  Gfx2DStateReset();
}

static inline void use_picture_at(s32 X, s32 Y, UnitInfoProc *PROC, s32 PICTURE) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, BALLOON_DEPTH, 1.0f);
  Gfx2DStatePicture(PROC->W.PICTURES, PICTURE, 0x11);
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
}

static inline void draw_quad(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT, GXColor *COLOR) {
  Gfx2DBeginDraw(2);
  Gfx2DSetPiece(X, Y, 0.0f, 0.0f, WIDTH, HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DSetGXColor(*COLOR);
  Gfx2DEndDraw();
}

// the gauge of a laguz with the sign of its tribe in place of the weapon
void UnitInfoDrawGauge(s32 X, s32 Y, UnitInfoProc *PROC) {
  s32 BAR;
  s32 TRIBE;
  s32 GAUGE;
  void *CLASS;

#ifdef __MWERKS__
  GAUGE = UnitGetGauge(PROC->W.UNIT);
#else
  GAUGE = (s8)UnitGetGauge(PROC->W.UNIT);
#endif
  CLASS = PROC->W.UNIT->CLASS;
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, BALLOON_DEPTH, 1.0f);
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  begin_text();
  Gfx2DSetNumber(222, 48, 0, 0, GAUGE);
  end_text(128, 64, 64);

  // the tribe is read from the class of the beast form
  BAR = BALLOON_GAUGE_FILLING;
  if (UnitTstSkill(PROC->W.UNIT->SKILLS, SID_LYCANTHROPE)) {
    BAR = BALLOON_GAUGE_EMPTYING;
  } else {
    CLASS = PORT_PTR(char, ((Unit802BB9C4Class *)CLASS)->COUNTERPART) ? IdentFind(PORT_PTR(char, ((Unit802BB9C4Class *)CLASS)->COUNTERPART)) : NULL;
  }
  use_picture_at(X, Y, PROC, BAR);
  draw_quad(113.0f, 60.0f, (GAUGE * 80) / TRANSFORM_FULL, 8.0f, &lbl_80377DF0);

  {
    u16 KINDS = ((Unit802BB9C4Class *)CLASS)->KINDS;
    TRIBE = 0;
    if (KINDS & CLASS_IS_BEAST) {
      TRIBE = BALLOON_BEAST;
    } else if (KINDS & CLASS_IS_BIRD) {
      TRIBE = BALLOON_BIRD;
    } else if (KINDS & CLASS_IS_DRAGON) {
      TRIBE = BALLOON_DRAGON;
    }
  }
  use_picture_at(X, Y, PROC, TRIBE);
  draw_quad(84.0f, 51.0f, 24.0f, 24.0f, &lbl_80377DF4);

  use_picture_at(X, Y, PROC, BALLOON_GAUGE);
  draw_quad(72.0f, 54.0f, 160.0f, 24.0f, &lbl_80377DF8);
  Gfx2DStateReset();
}
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord UNIT_INFO_SCRIPT[42] = {
  0x00002003, (ProcWord)"E_UnitInfo",
  0x00001007,
  0x00002004, (ProcWord)&UnitInfoKill,
  0x0000200F, (ProcWord)&UnitInfoInit,
  0x0000100A,
  // UNIT_INFO_IDLE
  0x00001001,
  0x0000100B,
  // UNIT_INFO_FOLLOW
  0x00011001,
  0x0000201A, (ProcWord)&UnitInfoFollow,
  // UNIT_INFO_FADE_IN
  0x00021001,
  0x0000201A, (ProcWord)&UnitInfoFadingIn,
  0x0001100C,
  // UNIT_INFO_FADE_OUT
  0x00031001,
  0x0000201A, (ProcWord)&UnitInfoFadingOut,
  0x0001100C,
  // UNIT_INFO_START_FADING
  0x00041001,
  0x0000200F, (ProcWord)&UnitInfoStartFadeIn,
  0x0000201A, (ProcWord)&UnitInfoFadingIn,
  0x0001100C,
  // UNIT_INFO_END_FADING
  0x00051001,
  0x0000200F, (ProcWord)&UnitInfoStartFadeOut,
  0x0000201A, (ProcWord)&UnitInfoFadingOut,
  0x0000100C,
  // UNIT_INFO_START
  0x00061001,
  0x0000200F, (ProcWord)&UnitInfoShowNow,
  0x0001100C,
  // UNIT_INFO_END
  0x00071001,
  0x0000200F, (ProcWord)&UnitInfoHideNow,
  0x0000100C,
  0x00000000
};
#pragma pop
