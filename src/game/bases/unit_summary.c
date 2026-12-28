#include "m2c/m2c_prelude.h"
#include "game/port_wide.h"
#include "game/proto/Prim2D.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/native_vtbl.h"
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
#include "game/menu/ref_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/gfx/gfx2d_actions.h"
#ifndef __MWERKS__
#include "game/menu/ui_constructors.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/unit_get_def.h"
#include "game/proto/unit_get_luck.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_quick.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/unit_get_weight.h"
#include "game/proto/unit_summary_slots.h"
PORT_C_BEGIN
s32 TextLetterWidth(const char *arg0, s32 arg1, f32 farg0);
PORT_C_END
#endif
#include "game/game_new.h"
#include "game/event/face_work.h"
#include "game/unit/unit_record.h"
#include "game/proto/text_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/item_kind_get_name.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/unit_status.h"
#include "game/proto/unit_summary.h"
#include "game/proto/window_brightness.h"
#include "game/gxcolor.h"
#include "game/menu/window_names.h"
#include "game/model/node.h"
#include "game/item/item_ids.h"
#include "game/unit/skill_ids.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/save/system_record.h"
#include "game/proto/unit_stats.h"
#include "game/proto/GActor.h"
#include "game/proto/face.h"
#include "game/proto/icon_sheet.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
PORT_C_BEGIN
extern const f32 lbl_803789F8;
PORT_C_END
PORT_SECTION(".sdata2") u32 lbl_803789A0__raw = 0x00180060;
#define lbl_803789A0 (*(u32 (*))&lbl_803789A0__raw)
PORT_SECTION(".sdata2") u32 lbl_803789A4__raw = 0x00180060;
#define lbl_803789A4 (*(u32 (*))&lbl_803789A4__raw)
PORT_SECTION(".sdata2") u32 lbl_803789A8__raw = 0x00340034;
#define lbl_803789A8 (*(u32 (*))&lbl_803789A8__raw)
PORT_SECTION(".sdata2") u32 lbl_803789AC__raw = 0x00540054;
#define lbl_803789AC (*(u32 (*))&lbl_803789AC__raw)
static void tu_pool_lbl_8027FEA8(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\223\372\226{\214\352";
  P[5] = "English";
  P[6] = "German";
  P[7] = "French";
  P[8] = "Spanish";
  P[9] = "Italian";
  P[10] = "Dutch";
  P[11] = "";
  P[12] = "D_";
  P[13] = "F_";
  P[14] = "S_";
  P[15] = "I_";
  P[16] = "_D";
  P[17] = "_F";
  P[18] = "_S";
  P[19] = "_I";
  P[20] = "MIK_RDLT";
  P[21] = "%2d";
  P[22] = "MP_HP";
  P[23] = "MP_STR";
  P[24] = "MP_MPOW";
  P[25] = "MP_TECH";
  P[26] = "MP_IDO";
  P[27] = "MP_QUICK";
  P[28] = "MP_LUCK";
  P[29] = "MP_DEF";
  P[30] = "MP_MDEF";
  P[31] = "MP_BUILD";
  P[32] = " ";
  P[33] = "BMI_LV";
  P[34] = "BMI_EX";
  P[35] = "\201|\201|";
  P[36] = "BMI_HP";
  P[37] = "/%2d";
  P[38] = "BMI_SKL";
}

static void tu_seed_leading_float(f32 *OUT) { *OUT = 255.990005f; }

/* tu file UnitRanksDraw */
#pragma push
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#include "game/menu/window_record_view.h"

extern "C" {
void WeaponPlateDraw(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 FLAGS);
s32 TextLineHeight(s32 FONT, f32 SCALE);
#ifdef __MWERKS__
void TextQueue(s16 X, s32 Y, s32 COLOR, char *FORMAT, ...);
#else
void TextQueue(s16 X, s16 Y, s32 COLOR, const char *FORMAT, ...);
#endif
#ifdef __MWERKS__
s8 UnitGetMove(void *UNIT);
s8 UnitGetWeight(void *UNIT);
s8 UnitGetBuild(void *UNIT);
#endif
s32 TextWidth(char *, s32, f32);
// four coordinates that are read as the two words of the pool
typedef union { u32 W[2]; s16 H[4]; } COORDINATES;
}

/* string pool order of the real TU: this helper only reproduces the literal offsets */
#pragma pool_strings on
extern "C" {
#pragma push
#pragma force_active off
void UnitRanksDraw_strings(void) {
  MessageGet("-");
  MessageGet("C");
  MessageGet("B");
  MessageGet("A");
  MessageGet("\x93\xfa\x96{\x8c\xea");
  MessageGet("English");
  MessageGet("German");
  MessageGet("French");
  MessageGet("Spanish");
  MessageGet("Italian");
  MessageGet("Dutch");
  MessageGet("");
  MessageGet("D_");
  MessageGet("F_");
  MessageGet("S_");
  MessageGet("I_");
  MessageGet("_D");
  MessageGet("_F");
  MessageGet("_S");
  MessageGet("_I");
}
#pragma pop

#ifdef __MWERKS__
#define COORDINATE_VALUES(P) ((P).H)
static inline void read_place(const s16 *XS, const s16 *YS, s32 INDEX, s32 *X, s32 *Y) {
  *X = (s16)XS[INDEX];
  *Y = (s16)YS[INDEX];
}
#else
#define COORDINATE_VALUES(P) ((P).W)
static inline void read_place(const u32 *XS, const u32 *YS, s32 INDEX, s32 *X, s32 *Y) {
  const u32 SHIFT = (INDEX & 1) ? 0 : 16;
  *X = (s16)(XS[INDEX / 2] >> SHIFT);
  *Y = (s16)(YS[INDEX / 2] >> SHIFT);
}
#endif
}

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
extern "C" {
#pragma push
#pragma force_active on
// draws the weapon ranks a unit has, four at most, each with the icon of the weapon. in japanese the name of the weapon stands
// there too. below are movement, weight and build
void UnitRanksDraw(V8029B9B8 *WINDOW, BasesListProc *OWNER) {
  s8 SHOWN;
  Sys8033BFB8 * SYSTEM;
  u8 KIND;
  Unit802BB9C4 * UNIT;
  s32 PLACE;
  char * RANK;
  s32 Y;
  s32 DRAW_FLAGS;
  s32 X;
  u8 ICON;
  char * NAME;
  s32 i;
  s32 WIDTH;
  s32 NAME_X;

  WINDOW->V2(OWNER);
  WeaponPlateDraw(0, 0, (s16)(WINDOW->RIGHT - WINDOW->LEFT), (s16)(WINDOW->BOTTOM - WINDOW->TOP), 0x10);
  WINDOW->V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateEnd();
  SYSTEM = &SYSTEM_RECORD;
  SHOWN = 0;
  for (i = ITEM_KIND_SWORD; i < ITEM_KIND_ROD + 1; i++) {
    UNIT = WINDOW->UNIT;
    COORDINATES YS;
    COORDINATES XS;
    XS.W[0] = lbl_803789A0;
    XS.W[1] = lbl_803789A4;
    DRAW_FLAGS = WINDOW->DRAW_FLAGS;
    YS.W[0] = lbl_803789A8;
    YS.W[1] = lbl_803789AC;
    KIND = i;
    RANK = RankGetLetter(UnitGetWeaponRank(UNIT, KIND));
    if (*RANK != '-') {
      PLACE = SHOWN;
      PLACE = (s8)PLACE;

      read_place(COORDINATE_VALUES(XS), COORDINATE_VALUES(YS), PLACE, &X, &Y);

      // with lumina the rank of staves counts for light magic too
      if ((s8)i == ITEM_KIND_ROD && UnitTstSkill(UNIT->SKILLS, SID_EQUIPLIGHT)) {
        ICON = 0x53;
        NAME = MessageGet("MIK_RDLT");
      } else {
        ICON = IconOfWeaponKind(lbl_802FA7E8, KIND, 0);
        NAME = ItemKindGetName(KIND, 0);
      }
      IconSheetDraw(lbl_802FA7E8, (X = (s16)X), ((s16)Y + ((TextLineHeight(-1, (1.0f)) - 0x18) >> 1)), ICON);
      Gfx2DStateBegin();
      Gfx2DStateTexture(0, DRAW_FLAGS | 3);
      Gfx2DStateEnd();
      if (SYSTEM->lang == 0) {
        WIDTH = TextWidth(NAME, -1, (1.0f)) + 8;
        WIDTH = (s16)WIDTH;

        if (WIDTH < 0x18) {
          WIDTH = 0x18;
        }
        NAME_X = X + 0x18;
        TextQueue(NAME_X, Y, TEXT_BLACK, NAME);
        TextQueue(WIDTH + NAME_X, Y, TEXT_BLACK, RANK);
      } else {
        TextQueue(X + 0x20, Y, TEXT_BLACK, RANK);
      }
      SHOWN = (s8)(PLACE + 1);
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  TextQueue(0xE0, 0x12, TEXT_BLACK, "%2d", UnitGetMove(WINDOW->UNIT));
  TextQueue(0xE0, 0x34, TEXT_BLACK, "%2d", UnitGetWeight(WINDOW->UNIT));
  TextQueue(0xE0, 0x54, TEXT_BLACK, "%2d", UnitGetBuild(WINDOW->UNIT));
}
#pragma pop
}
#pragma pop

#ifndef __MWERKS__
void V8029B9B8::V4(BasesListProc *) { UnitRanksDraw(this, 0); }
#endif

/* tu file UnitStatsDraw */
#pragma push
#pragma cplusplus on

#include "game/bases/unit_summary_sprite.h"
extern "C" {
void StatsFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
#ifdef __MWERKS__
s32 UnitGetMaxHP(Unit802BB9C4 *);
s32 UnitGetBaseMaxHP(Unit802BB9C4 *);
s32 UnitGetStr(Unit802BB9C4 *);
s32 UnitGetBaseStr(Unit802BB9C4 *);
s32 UnitGetMpow(Unit802BB9C4 *);
s32 UnitGetBaseMpow(Unit802BB9C4 *);
s32 UnitGetTech(Unit802BB9C4 *);
s32 UnitGetBaseTech(Unit802BB9C4 *);
#endif
s8 UnitGetItemMove(void *UNIT);
#ifdef __MWERKS__
s32 UnitGetQuick(Unit802BB9C4 *);
s32 UnitGetBaseQuick(Unit802BB9C4 *);
s32 UnitGetLuck(Unit802BB9C4 *);
s32 UnitGetBaseLuck(Unit802BB9C4 *);
s32 UnitGetDef(Unit802BB9C4 *);
s32 UnitGetBaseDef(Unit802BB9C4 *);
s32 UnitGetMdef(Unit802BB9C4 *);
s32 UnitGetBaseMdef(Unit802BB9C4 *);
#endif
s8 UnitGetItemBuild(void *UNIT);

// a face looks towards the middle of the screen
static inline void turn_face(FaceProc *FACE, s16 X) {
  s16 FLIP = X < 0x130 ? 1 : 0;
  FACE->W.FLAGS &= ~1;
  FACE->W.FLAGS |= (u16)FLIP;
}

static inline void draw_face(FaceProc *FACE, s16 WIDTH, s16 HEIGHT) {
  StillFaceDraw((s16)(WIDTH >> 1), (s16)(HEIGHT + PORT_RD16(s16, FACE->W.INFO->LOWER)), 0x7F, FACE);
}
}

// the stat of the movement and build rows is read as a whole word through the native call view
#ifdef __MWERKS__
#define STAT_WORD(FN, UNIT) (*(s32 (*)(Unit802BB9C4 *))&(*(s32 (*)(Unit802BB9C4 *))&FN))(UNIT)
#else
#define STAT_WORD(FN, UNIT) FN(UNIT)
#endif

#ifdef __MWERKS__
extern "C" {
static inline void set_clip(V8029B9E4 *WINDOW, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  WINDOW->CLIP_START.X = LEFT;
  WINDOW->CLIP_START.Y = TOP;
  WINDOW->CLIP_END.X = RIGHT;
  WINDOW->CLIP_END.Y = BOTTOM;
}
}
#else
static void set_clip(const V8029C298 &WINDOW, Pt8014071C &CLIP_START, Pt8014071C &CLIP_END) {
  const CtorSize START = WINDOW.client_position(CtorSize{0, 0});
  const CtorSize END = WINDOW.client_position(CtorSize{
    (s16)(WINDOW.CLIENT_RIGHT - WINDOW.CLIENT_LEFT), (s16)(WINDOW.CLIENT_BOTTOM - WINDOW.CLIENT_TOP)});
  CLIP_START.X = START.x;
  CLIP_START.Y = START.y;
  CLIP_END.X = END.x;
  CLIP_END.Y = END.y;
}
#endif

extern "C" {
#pragma push
#pragma force_active on
// draws a unit's stats, the plain value first and then what its weapon and other things add or take away. its face stands behind
// them
void UnitStatsDraw(V8029B9E4 *const SELF, BasesListProc *OWNER) {
  V8029B9E4 *WINDOW = SELF;
  Unit802BB9C4 *UNIT;
  WINDOW->V2(OWNER);
  StatsFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xFF, 0x10);
  WINDOW->V3(OWNER);
#ifdef __MWERKS__
  set_clip(WINDOW, 0, 0, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_START, &WINDOW->CLIP_START);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_END, &WINDOW->CLIP_END);
#else
  set_clip(*WINDOW, WINDOW->CLIP_START, WINDOW->CLIP_END);
#endif
  Gfx2DStateBegin();
#ifdef __MWERKS__
  Gfx2DStateSetCall(Gfx2DCallSetClip, &WINDOW->CLIP_START);
#else
  port_gfx2d_clip(&WINDOW->CLIP_START);
#endif
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  UNIT = WINDOW->UNIT;
  WINDOW->V9(0xC, 0x22, "MP_HP", UnitGetBaseMaxHP(UNIT), UnitGetMaxHP(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_HP]);
  WINDOW->V9(0xC, 0x42, "MP_STR", UnitGetBaseStr(UNIT), UnitGetStr(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_STRENGTH]);
  WINDOW->V9(0xC, 0x62, "MP_MPOW", UnitGetBaseMpow(UNIT), UnitGetMpow(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_MAGIC]);
  WINDOW->V9(0xC, 0x82, "MP_TECH", UnitGetBaseTech(UNIT), UnitGetTech(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_SKILL]);
  WINDOW->V9(0xC, 0xA2, "MP_IDO", (s8)((s32)UnitGetMove(UNIT) - (s32)UnitGetItemMove(UNIT)), STAT_WORD(UnitGetMove, UNIT), MOVE_CAP);
  WINDOW->V9(0x8C, 0x22, "MP_QUICK", UnitGetBaseQuick(UNIT), UnitGetQuick(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_SPEED]);
  WINDOW->V9(0x8C, 0x42, "MP_LUCK", UnitGetBaseLuck(UNIT), UnitGetLuck(UNIT), LUCK_CAP);
  WINDOW->V9(0x8C, 0x62, "MP_DEF", UnitGetBaseDef(UNIT), UnitGetDef(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_DEFENSE]);
  WINDOW->V9(0x8C, 0x82, "MP_MDEF", UnitGetBaseMdef(UNIT), UnitGetMdef(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_RESISTANCE]);
  WINDOW->V9(0x8C, 0xA2, "MP_BUILD", (s8)((s32)UnitGetBuild(UNIT) - (s32)UnitGetItemBuild(UNIT)), STAT_WORD(UnitGetBuild, UNIT), BUILD_CAP);
  if (WINDOW->SHOW_FACE) {
    FaceProc *FACE;
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.5f);
    Gfx2DStateEnd();
    FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(UnitGetSmallPortrait(UNIT), 0x100));
    turn_face(FACE, WINDOW->LEFT + ((s16)(WINDOW->RIGHT - WINDOW->LEFT) >> 1));
    draw_face(FACE, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
    StillFaceClose(FACE);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#pragma pop
}
#ifndef __MWERKS__
void V8029B9E4::V4(BasesListProc *OWNER) { UnitStatsDraw(this, OWNER); }
#endif
#pragma pop

/* tu file UnitStatsDrawStat */
#pragma push
#pragma use_lmw_stmw on
#ifdef __MWERKS__
void TextQueueStyled(s16 X, s16 Y, u8 COLOR, s32 SHADOW, s32 OUTLINE, char *FORMAT, f32 SCALE, f32 SPACING, ...);
#else
PORT_C_BEGIN
void TextQueueStyled(s16 X, s16 Y, s32 COLOR, u8 SHADOW, u8 OUTLINE, const char *FORMAT, f32 SCALE, f32 SPACING, ...);
PORT_C_END
#endif

#pragma push
#pragma force_active on
// draws a stat: the label, the plain value, green when it is at its limit, and how much it is above or below that now
PORT_C_ENTRY void UnitStatsDrawStat(struct V8029C298 *WINDOW, s16 X, s16 Y, const char *LABEL, s32 PLAIN, s32 NOW, s32 LIMIT) {
  s32 COLOR;
  s16 LEFT;
  s8 VALUE;

  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  TextQueueStyled(X, Y, TEXT_YELLOW, 1, 0, MessageGet(LABEL), (1.0f), (0.0f));
  COLOR = TEXT_DARK_GREEN_PULSING;
  if ((s8)PLAIN < (s8)LIMIT) {
    COLOR = TEXT_WHITE;
  }
  LEFT = X;
  VALUE = PLAIN;
  TextQueueStyled(LEFT + 0x2F, Y, COLOR, 1, 0, "%2d", (1.0f), (0.0f), VALUE);
  WindowDrawBonus(LEFT + 0x46, Y + 4, (s8)NOW - VALUE);
}
#pragma pop
#ifndef __MWERKS__
void V8029B9E4::V9(s32 X, s32 Y, const char *LABEL, s32 PLAIN, s32 NOW, s32 LIMIT) {
  UnitStatsDrawStat(this, X, Y, LABEL, PLAIN, NOW, LIMIT);
}
#endif
#pragma pop

/* tu file UnitStatsSetUnit */
#pragma push
#pragma force_active on
// gives the window another unit
void UnitStatsSetUnit(void *WINDOW, sptr UNIT) {
    ((struct V8029B9E4 *)WINDOW)->UNIT = (Unit802BB9C4 *)UNIT;
}
#pragma pop

/* tu file UnitStatsDestroy */
#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *OBJ);
#endif

// inlined base-class destructor chain, each with its own null check
inline void dtor_base2(void **OBJ) {
  if (OBJ != NULL) {
    *OBJ = __vt__9V80299D84;
  }
}

inline void dtor_base1(void **OBJ) {
  if (OBJ != NULL) {
    *OBJ = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
    dtor_base2(OBJ);
  }
}

#pragma force_active on
// the destructor of the window with all stats
PORT_C_ENTRY void **UnitStatsDestroy(void **WINDOW, s16 DELETES) {
  if (WINDOW != NULL) {
    *WINDOW = VTABLE_ADDRESS8028EBB8(__vt__9V8029B9E4);
    dtor_base1(WINDOW);
    if (DELETES > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
#pragma pop

/* tu file UnitStatsNoHpDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#ifdef __MWERKS__
static inline void set_corners(Pt8014071C *START, Pt8014071C *END, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  START->X = LEFT;
  START->Y = TOP;
  END->X = RIGHT;
  END->Y = BOTTOM;
}
#endif

#pragma push
#pragma force_active on
// draws the stats that are in this window the same way
void UnitStatsNoHpDraw(V8029BA14 *const SELF, BasesListProc *OWNER) {
  V8029BA14 *WINDOW = SELF;
  FaceProc *FACE;
  Unit802BB9C4 *UNIT;

  WINDOW->V2(OWNER);
  StatsFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xFF, 0x10);
  WINDOW->V3(OWNER);
#ifdef __MWERKS__
  set_corners(&WINDOW->CLIP_START, &WINDOW->CLIP_END, 0, 0, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_START, &WINDOW->CLIP_START);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_END, &WINDOW->CLIP_END);
#else
  set_clip(*WINDOW, WINDOW->CLIP_START, WINDOW->CLIP_END);
#endif
  Gfx2DStateBegin();
#ifdef __MWERKS__
  Gfx2DStateSetCall(Gfx2DCallSetClip, &WINDOW->CLIP_START);
#else
  port_gfx2d_clip(&WINDOW->CLIP_START);
#endif
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  UNIT = WINDOW->UNIT;
  WINDOW->V9(0xC, 0x29, "MP_STR", UnitGetBaseStr(UNIT), UnitGetStr(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_STRENGTH]);
  WINDOW->V9(0xC, 0x48, "MP_MPOW", UnitGetBaseMpow(UNIT), UnitGetMpow(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_MAGIC]);
  WINDOW->V9(0xC, 0x67, "MP_TECH", UnitGetBaseTech(UNIT), UnitGetTech(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_SKILL]);
  WINDOW->V9(0x8C, 0xA, "MP_QUICK", UnitGetBaseQuick(UNIT), UnitGetQuick(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_SPEED]);
  WINDOW->V9(0x8C, 0x29, "MP_LUCK", UnitGetBaseLuck(UNIT), UnitGetLuck(UNIT), LUCK_CAP);
  WINDOW->V9(0x8C, 0x48, "MP_DEF", UnitGetBaseDef(UNIT), UnitGetDef(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_DEFENSE]);
  WINDOW->V9(0x8C, 0x67, "MP_MDEF", UnitGetBaseMdef(UNIT), UnitGetMdef(UNIT), (s8)UNIT->CLASS->UCAPS[STAT_RESISTANCE]);
  if (WINDOW->SHOW_FACE != 0) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.5f);
    Gfx2DStateEnd();
    FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(UnitGetSmallPortrait(UNIT), 0x100));
    turn_face(FACE, (s16)(WINDOW->LEFT + ((s16)(WINDOW->RIGHT - WINDOW->LEFT) >> 1)));
    draw_face(FACE, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
    StillFaceClose(FACE);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#pragma pop
}
#ifndef __MWERKS__
void V8029BA14::V4(BasesListProc *OWNER) { UnitStatsNoHpDraw(this, OWNER); }
#endif
#pragma pop

/* tu file UnitStatsNoHpDrawStat */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// the same as UnitStatsDrawStat, for the window without the hp
PORT_C_ENTRY void UnitStatsNoHpDrawStat(struct V8029BA14 *WINDOW, s16 X, s16 Y, const char *LABEL, s32 PLAIN, s32 NOW, s32 LIMIT) {
  s32 COLOR;
  s16 LEFT;
  s8 VALUE;

  Gfx2DStateBegin();
  Gfx2DStateTexture(0, ((struct V8029C298 *)WINDOW)->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  TextQueueStyled(X, Y, TEXT_YELLOW, 1, 0, MessageGet(LABEL), (1.0f), (0.0f));
  COLOR = TEXT_DARK_GREEN_PULSING;
  if ((s8)PLAIN < (s8)LIMIT) {
    COLOR = TEXT_WHITE;
  }
  LEFT = X;
  VALUE = PLAIN;
  TextQueueStyled(LEFT + 0x2F, Y, COLOR, 1, 0, "%2d", (1.0f), (0.0f), VALUE);
  WindowDrawBonus(LEFT + 0x46, Y + 4, (s8)NOW - VALUE);
}
#ifndef __MWERKS__
void V8029BA14::V9(s32 X, s32 Y, const char *LABEL, s32 PLAIN, s32 NOW, s32 LIMIT) {
  UnitStatsNoHpDrawStat(this, X, Y, LABEL, PLAIN, NOW, LIMIT);
}
#endif
#pragma pop

/* tu file UnitStatsNoHpSetUnit */
#pragma push
#pragma force_active on
// gives the window another unit
#ifdef __MWERKS__
void UnitStatsNoHpSetUnit(void *WINDOW, void *UNIT) {
    ((struct V8029BA14 *)WINDOW)->UNIT = (Unit802BB9C4 *)UNIT;
}
#else
void UnitStatsNoHpSetUnit(V8029BA14 *WINDOW, Unit802BB9C4 *UNIT) {
  WINDOW->UNIT = UNIT;
}
#endif
#pragma pop

/* tu file UnitStatsNoHpDestroy */
#pragma push
#pragma force_active on
// the destructor of the one without the hp
PORT_C_ENTRY void **UnitStatsNoHpDestroy(void **WINDOW, s16 DELETES) {
  if (WINDOW != NULL) {
    *WINDOW = VTABLE_ADDRESS8028EBB8(__vt__9V8029BA14);
    dtor_base1(WINDOW);
    if (DELETES > 0) {
      __dl__FPv(WINDOW);
    }
  }
  return WINDOW;
}
#pragma pop

/* tu file UnitSummaryDraw */
#pragma push
#pragma cplusplus on

#include "game/vec3.h"

extern "C" {
void ModelPlateDraw(s16 X, s16 Y, bool AT_LEFT, u16 FLAGS);
#ifdef __MWERKS__
s32 TextLetterWidth(char *TEXT, s32 FONT, f32 SCALE);
#endif
char *PersonGetName(void *PERSON);
char *ClassGetName(void *CLASS);
s32 UnitGetTakenCapacity(Unit802BB9C4 *UNIT);
#ifdef PORT_GAME_SDK
void PSMTXRotRad(f32 (*)[4], s32, f32);
void PSMTXConcat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void PSMTXScaleApply(f32 (*)[4], f32 (*)[4], f32, f32, f32);
void PSMTXTransApply(f32 (*)[4], void *, f32, f32, f32);
#endif

static inline const s32 *larger(const s32 *A, const s32 *B) {
  return *A < *B ? B : A;
}

static inline const s32 *smaller(const s32 *A, const s32 *B) {
  return *A < *B ? A : B;
}

// one color of the model
static inline u8 to_byte(s32 COLOR) {
  s32 HIGHEST = 0xFF;
  s32 LOWEST = 0;
  s32 VALUE = COLOR;
  const s32 *BYTE = smaller(larger(&LOWEST, &VALUE), &HIGHEST);
  return *BYTE;
}

static inline u8 to_byte_at_once(s32 COLOR) {
  s32 HIGHEST = 0xFF;
  s32 LOWEST = 0;
  s32 VALUE = COLOR;
  return *smaller(larger(&LOWEST, &VALUE), &HIGHEST);
}

// numbers go through a declaration of TextQueue with a halfword for y, as in the original
#ifdef __MWERKS__
#define DRAW_NUMBER (*(void (*)(s16 X, s16 Y, s32 COLOR, const char *FORMAT, ...))&(*(void (*)(s16 X, s16 Y, s32 COLOR, const char *FORMAT, ...))&TextQueue))
#define WINDOW_ALPHA(WINDOW) (*(u8 (*)(V8029BA44 *))&(*(u8 (*)(V8029BA44 *))&WindowAlpha))(WINDOW)
#else
#define DRAW_NUMBER TextQueue
#define WINDOW_ALPHA(WINDOW) (u8)WindowAlpha(WINDOW)
#endif

#pragma push
#pragma force_active on
#ifndef __MWERKS__
PORT_C_ENTRY void UnitSummaryFillAlpha(void);
#endif
// draws the summary: a line each for the name and the class, then level and experience beside each other, and hp and the skills'
// capacity in the last. a number is black and what it is counted up to green
void UnitSummaryDraw(V8029BA44 *WINDOW, BasesListProc *OWNER) {
#ifdef __MWERKS__
  extern void UnitSummaryFillAlpha();
#endif

  Unit802BB9C4 *UNIT;
  f32 X;
  f32 Y;
  f32 GAP;
  char *LABEL;
  s32 WIDTH;

  WINDOW->V2(OWNER);
  ModelPlateDraw(0, 0, WINDOW->MODEL_LEFT == 0, 0x10);
  WINDOW->V3(OWNER);
  UNIT = WINDOW->UNIT;
#ifdef __MWERKS__
  {
    s16 BOTTOM = WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP;
    s16 RIGHT = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
    WINDOW->CLIP_START.X = 0;
    WINDOW->CLIP_START.Y = 0;
    WINDOW->CLIP_END.X = RIGHT;
    WINDOW->CLIP_END.Y = BOTTOM;
  }
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_START, &WINDOW->CLIP_START);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_END, &WINDOW->CLIP_END);
#else
  set_clip(*WINDOW, WINDOW->CLIP_START, WINDOW->CLIP_END);
#endif
  Gfx2DStateBegin();
#ifdef __MWERKS__
  Gfx2DStateSetCall(Gfx2DCallSetClip, &WINDOW->CLIP_START);
#else
  port_gfx2d_clip(&WINDOW->CLIP_START);
#endif
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  if (WINDOW->MODEL_LEFT == 0) {
    X = (16.0f);
  } else {
    X = (100.0f);
  }
  Y = 0.0f;
  GAP = TextLetterWidth(" ", -1, (1.0f));
  if (WINDOW->SHOWS & SUMMARY_NAME) {
    TextQueue(X, Y, TEXT_BLACK, PersonGetName(UNIT->PERSON));
    Y += (24.0f);
  }
  if (WINDOW->SHOWS & SUMMARY_CLASS) {
    TextQueue(X, Y, TEXT_BLACK, ClassGetName(UNIT->CLASS));
    Y += (24.0f);
  }
  if (WINDOW->SHOWS & SUMMARY_LEVEL) {
    LABEL = MessageGet("BMI_LV");
    WIDTH = TextWidth(LABEL, -1, (1.0f));
    TextQueue(X, Y, TEXT_LABEL, LABEL);
    X += WIDTH + GAP;
    DRAW_NUMBER(X, Y, TEXT_BLACK, "%2d", UNIT->SLEVEL);
    X += (32.0f);
  }
  if (WINDOW->SHOWS & SUMMARY_EXP) {
    LABEL = MessageGet("BMI_EX");
    WIDTH = TextWidth(LABEL, -1, (1.0f));
    TextQueue(X, Y, TEXT_LABEL, LABEL);
    X += WIDTH + GAP;
    if (UnitGetExp(UNIT) != EXP_NONE) {
      DRAW_NUMBER(X, Y, TEXT_BLACK, "%2d", UnitGetExp(UNIT));
    } else {
      DRAW_NUMBER(X, Y, TEXT_BLACK, "\201|\201|");
    }
    X += (32.0f);
  }
  if (WINDOW->SHOWS & (SUMMARY_LEVEL | SUMMARY_EXP)) {
    if (WINDOW->MODEL_LEFT == 0) {
      X = (16.0f);
    } else {
      X = (100.0f);
    }
    Y += (24.0f);
  }
  if (WINDOW->SHOWS & SUMMARY_HP) {
    LABEL = MessageGet("BMI_HP");
    WIDTH = TextWidth(LABEL, -1, (1.0f));
    TextQueue(X, Y, TEXT_LABEL, LABEL);
    X += WIDTH + GAP;
    DRAW_NUMBER(X, Y, TEXT_BLACK, "%2d", UNIT->HP);
    DRAW_NUMBER((24.0f) + X, Y, TEXT_DARK_GREEN, "/%2d", (s8)UnitGetMaxHP(UNIT));
    X += (64.0f);
  }
  if (WINDOW->SHOWS & SUMMARY_SKILLS) {
    LABEL = MessageGet("BMI_SKL");
    WIDTH = TextWidth(LABEL, -1, (1.0f));
    TextQueue(X, Y, TEXT_LABEL, LABEL);
    X += WIDTH + GAP;
    DRAW_NUMBER(X, Y, TEXT_BLACK, "%2d", (u16)UnitGetTakenCapacity(UNIT));
    DRAW_NUMBER((26.0f) + X, Y, TEXT_DARK_GREEN, "/%2d", UNIT->CLASS->CAPACITY);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  if (WINDOW->SHOWS & SUMMARY_MODEL) {
    f32 VIEW[3][4];
    f32 TURN[3][4];
    Vec POSITION;
    s32 COLOR;
    s32 CENTER;

    // turned 30 degrees to the side and seen from 30 degrees above, at four times the size on the map
    if (WINDOW->MODEL_LEFT == 0) {
      CENTER = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - 0x38;
    } else {
      CENTER = 0x38;
    }
    X = CENTER;
    Y = (s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
    X += WINDOW->LEFT;
    Y += WINDOW->TOP;
    UnitGetModelShift(UNIT, &POSITION, (4.0f));
    Y += POSITION.y;
    X += POSITION.x;
    Y += (6.0f);
    PSMTXRotRad(TURN, 'y', (-0.52359879f));
    PSMTXRotRad(VIEW, 'x', (3.66519141f));
    PSMTXConcat(VIEW, TURN, VIEW);
    PSMTXScaleApply(VIEW, VIEW, (4.0f), (4.0f), (4.0f));
    PSMTXTransApply(VIEW, WINDOW->MODEL->m10, X, Y, WINDOW->DEPTH);
    // as bright and as solid as the window
    COLOR = lbl_803789F8 * WindowBrightness(WINDOW);
    {
      u8 RED = to_byte_at_once(COLOR);
      u8 GREEN = to_byte_at_once(COLOR);
      ActorSetColor(WINDOW->MODEL, RED, GREEN, to_byte(COLOR));
    }
    ActorSetAlpha(WINDOW->MODEL, WINDOW_ALPHA(WINDOW));
    ActorSetOpaqueAlpha(WINDOW->MODEL, 0xFF);
    ActorAdvance(WINDOW->MODEL);
    ActorUpdate(WINDOW->MODEL);
    UnitOutlinesDrawFlat(WINDOW->DEPTH - 2);
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x400);
    Gfx2DStateMoveDepth(1.0f);
    Gfx2DStateAlpha(WINDOW_ALPHA(WINDOW));
    Gfx2DStateEnd();
    Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
    Gfx2DSetCall((sptr)ActorDrawNow, WINDOW->MODEL);
#else
    port_gfx2d_draw_action(port_gfx2d_80069E24, WINDOW->MODEL);
#endif
    Gfx2DEndDraw();
    // clears the alpha the model left, the colours stay
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(1.0f);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
    Gfx2DSetCall((sptr)(UnitSummaryFillAlpha), 0);
#else
    port_gfx2d_draw_action(port_gfx2d_80139780, NULL);
#endif
    Gfx2DEndDraw();
  }
}
#ifndef __MWERKS__
}
void V8029BA44::V4(BasesListProc *OWNER) { UnitSummaryDraw(this, OWNER); }
extern "C" {
#endif
#pragma pop
}
#pragma pop

/* tu file UnitSummarySetUnit */
#pragma push
#include "game/proto/GAnim.h"

#pragma force_active on
// gives the window another unit, with a copy of its map model
#ifdef __MWERKS__
void UnitSummarySetUnit(void *OBJECT, u8 *SHOWN) {
  struct V8029BA44 *WINDOW = (struct V8029BA44 *)OBJECT;
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SHOWN;
#else
void UnitSummarySetUnit(V8029BA44 *WINDOW, Unit802BB9C4 *UNIT) {
#endif
  Unit802BB9C4 *SELECTED;

  WINDOW->UNIT = UNIT;
  SELECTED = WINDOW->UNIT;
  if (WINDOW->MODEL != NULL) {
    ActorDelete(WINDOW->MODEL);
  }
  WINDOW->MODEL = GActorCreate();
#ifdef __MWERKS__
  WINDOW->MODEL->parent = (GNode *)&SELECTED->SPR;
#else
  WINDOW->MODEL->parent = &SELECTED->SPR.NODE;
#endif
  WINDOW->MODEL->flags |= 0x50028400;
  WINDOW->MODEL->ANIMATION = AnimLoad(UnitGetAnimPath(SELECTED, 0));
  ActorPrepare((Obj__34_8005EB40 *)WINDOW->MODEL);
}
#pragma pop

/* tu file UnitSummarySetSize */
#pragma push
#pragma force_active on
// the size of the summary
PORT_C_ENTRY void UnitSummarySetSize(struct V8029C298 *WINDOW) {
    WINDOW->RIGHT = (s16) (WINDOW->LEFT + 0x108);
    WINDOW->BOTTOM = (s16) (WINDOW->TOP + 0x55);
    WINDOW->CLIENT_LEFT = 0;
    WINDOW->CLIENT_TOP = 7;
    WINDOW->CLIENT_RIGHT = 0x108;
    WINDOW->CLIENT_BOTTOM = 0x4F;
}
#pragma pop

/* tu file UnitSummaryFillAlpha */
#pragma push
#pragma force_active on
PORT_C_ENTRY void UnitSummaryFillAlpha(void) {
    GfxFillAlpha(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(0x260), 0x1C0, 0);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_80139780(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitSummaryFillAlpha();
}
#endif
#pragma pop

/* tu file WindowAlpha */
#pragma push
#include "game/proto/window_opacity.h"

#pragma force_active on
// how solid a window is, 0 to 255
s32 WindowAlpha(struct V8029C298 *WINDOW) {
    return (s32) ((255.990005f) * WindowOpacity(WINDOW));
}
#pragma pop
