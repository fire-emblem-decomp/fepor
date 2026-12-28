#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/save/system_record.h"
#include "game/item/item_ids.h"
#include "game/unit/skill_ids.h"
#include "game/unit/unit_ids.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_get_gauge.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/ident_base.h"
#include "game/proto/item_kind_get_name.h"
#include "game/gfx/icon_sheet_class.h"
#ifdef __MWERKS__
void IconSheetDraw(IconSheet8005A498Native *SHEET, s32 X, s32 Y, u8 ICON);
s32 IconOfWeaponKind(IconSheet8005A498Native *SHEET, u8 KIND, u8 STAFF);
#else
#include "game/proto/icon_sheet.h"
#endif
#pragma force_active off
#pragma pool_strings on
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);

char *strcpy(char *, const char *);
#endif
/* earlier strings of the real tu: only reproduces the pool offsets */
void UnitStatusDrawRanks_pad(void) {
  strcpy(0, "\202\310\202\265");
  strcpy(0, "\203v\203\214\203C\203\204\201[");
  strcpy(0, "\202b\202o");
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
  strcpy(0, "MH_IDO");
  strcpy(0, "MH_WEIGHT");
  strcpy(0, "MH_LINK");
  strcpy(0, "MH_COND");
  strcpy(0, "MH_Xface");
  strcpy(0, "MH_LV");
  strcpy(0, "MH_EX");
  strcpy(0, "MH_HP");
  strcpy(0, "MH_STR");
  strcpy(0, "MH_MPOW");
  strcpy(0, "MH_TECH");
  strcpy(0, "MH_QUICK");
  strcpy(0, "MH_LUCK");
  strcpy(0, "MH_DEF");
  strcpy(0, "MH_MDEF");
  strcpy(0, "MH_ATK");
  strcpy(0, "MH_CRIT");
  strcpy(0, "MH_SFX");
  strcpy(0, "MH_HIT");
  strcpy(0, "MH_CRIAVO");
  strcpy(0, "MH_AVO");
  strcpy(0, "MH_RNG");
  strcpy(0, "MH_BUILD");
  strcpy(0, "MH_XTYPE");
  strcpy(0, "MH_SKILLCP");
  strcpy(0, "MH_DIV");
  strcpy(0, "MH_BIO");
  strcpy(0, "MH_SUP");
  strcpy(0, "MH_SUPC");
  strcpy(0, "MH_AS");
  strcpy(0, "E_Xinfo");
  strcpy(0, "SFX_SYS_INFO_WINDOW_OPEN1");
  strcpy(0, "MH_CPOISON");
  strcpy(0, "MH_CPARA");
  strcpy(0, "MH_CSLEEP");
  strcpy(0, "MH_CSILENCE");
  strcpy(0, "MH_CSHOCK");
  strcpy(0, "MH_WL");
  strcpy(0, "MH_BLV");
  strcpy(0, "SFX_SYS_INFO_WINDOW_MOVE1");
  strcpy(0, "#P036");
  strcpy(0, "MD_PAGE");
  strcpy(0, " #P02A");
  strcpy(0, "MD_HLP");
  strcpy(0, " #P028");
  strcpy(0, "MD_RTN");
  strcpy(0, " #P035");
  strcpy(0, "MD_NXTCHA");
  strcpy(0, " #P027");
  strcpy(0, "MD_LNKCHA");
  strcpy(0, "ML_C");
  strcpy(0, "ML_B");
  strcpy(0, "ML_A");
  strcpy(0, "\201\173%d");
  strcpy(0, "%d");
  strcpy(0, "MD_ORDER");
  strcpy(0, "\201F");
  strcpy(0, ":");
  strcpy(0, "MD_DEMAND");
  strcpy(0, "MD_BIO_E");
  strcpy(0, "MD_ATTR_E");
  strcpy(0, "%2d");
  strcpy(0, "/%2d");
  strcpy(0, "MD_SKILL_E");
  strcpy(0, "MD_JOB");
  strcpy(0, "MD_PSN");
  strcpy(0, "MIK_RDLT");
}

// the rank in one kind of weapon, in the next free place of four. only the japanese window has room for the name of the kind
static inline void draw_rank(const Disp8008A00C *WINDOW, s32 KIND, f32 X, f32 Y, s32 *PLACE) {
  f32 LEFT[4] = {30.0f, 130.0f, 30.0f, 130.0f};
  f32 TOP[4] = {40.0f, 40.0f, 70.0f, 70.0f};
  char *LETTER;
  char *NAME;
  s32 ICON;
  s16 WIDTH;
  f32 RANK_Y;
  f32 RANK_X;

  LETTER = RankGetLetter(UnitGetWeaponRank(WINDOW->UNIT, (u8)KIND));
  if (strcmp(LETTER, "-") != 0) {
    RANK_X = X + LEFT[*PLACE];
    RANK_Y = Y + TOP[*PLACE];
    if (KIND == ITEM_KIND_ROD && UnitTstSkill(WINDOW->UNIT->SKILLS, SID_EQUIPLIGHT)) {
      ICON = 0x53;
      NAME = MessageGet("MIK_RDLT");
    } else {
      ICON = (u8)IconOfWeaponKind(lbl_802FA7E8, KIND, 0);
      NAME = ItemKindGetName(KIND, 0);
    }
    IconSheetDraw(lbl_802FA7E8, RANK_X, 2.0f + RANK_Y, ICON);
    use_text();
    WIDTH = TextWidth(NAME, -1, 1.0f) + 12;
    if (WIDTH < 30) {
      WIDTH = 30;
    }
    if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
      TextQueueStyled(30.0f + RANK_X, RANK_Y, TEXT_WHITE, 1, 0, NAME, 1.0f, 0.0f);
      TextQueueStyled(30.0f + RANK_X + (f32)WIDTH, RANK_Y, TEXT_WHITE, 1, 0, LETTER, 1.0f, 0.0f);
    } else {
      TextQueueStyled(36.0f + RANK_X, RANK_Y, TEXT_WHITE, 1, 0, LETTER, 1.0f, 0.0f);
    }
    (*PLACE)++;
  }
}

// the second page's lower panel. for a human the weapon ranks, for a laguz the gauge that fills up until it takes its beast form
void UnitStatusDrawRanks(const Disp8008A00C *WINDOW) {
  Unit802BB9C4Class *CLASS = WINDOW->UNIT->CLASS;
  Unit802BB9C4Class *BEAST = CLASS;
  f32 X = WINDOW->PAGE_X;
  f32 Y = 141.0f + WINDOW->PAGE_Y;
  s32 i;
  s32 PLACE;
  s32 PICTURE;

  DrawPanel(PANEL_ALPHA, 0, X, Y, 242.0f, 115.0f);
  move_depth(-1.0f);
  if (CLASS->KINDS & CLASS_IS_HUMAN) {
    draw_title(4.0f + X, 10.0f + Y, 134.0f, TEXT_STEEL_BLUE, MessageGet("MD_WLV_E"));
    use_text();
    PLACE = 0;
    for (i = 0; i < 8; i++) {
      draw_rank(WINDOW, i, X, Y, &PLACE);
    }
  } else {
    f32 PART;
    f32 GAUGE_X;
    f32 GAUGE_Y;
    ResFixA *HEADER;
    ResFixHdr *PICTURES;
    u16 WIDTH;
    u16 HEIGHT;
    // the gauge has the head of the beast form
    if (!UnitTstSkill(WINDOW->UNIT->SKILLS, SID_LYCANTHROPE)) {
      BEAST = PORT_PTR(char, CLASS->COUNTERPART) ? IdentFind(PORT_PTR(char, CLASS->COUNTERPART)) : NULL;
    }
    draw_title(4.0f + X, 10.0f + Y, 160.0f, TEXT_STEEL_BLUE, MessageGet("MD_TRANS_E"));
    if (BEAST->KINDS & CLASS_IS_BIRD) {
      PICTURE = XINFO_GAUGE_BIRD;
    } else if (BEAST->KINDS & CLASS_IS_BEAST) {
      PICTURE = XINFO_GAUGE_BEAST;
    } else if (BEAST->KINDS & CLASS_IS_DRAGON) {
      PICTURE = XINFO_GAUGE_DRAGON;
    }
    draw_plain_picture(10.0f + X, 47.0f + Y, PICTURE);
    PART = (f32)(s8)UnitGetGauge(WINDOW->UNIT) / 20.0f;
    GAUGE_X = 43.0f + (10.0f + X);
    GAUGE_Y = 15.0f + (47.0f + Y);
    PICTURES = xinfo_pictures();
    move_depth(-1.0f);
    use_picture(PICTURES, XINFO_GAUGE_FILL);
    HEADER = picture_header(lbl_803757BC, XINFO_GAUGE_FILL);
    WIDTH = HEADER->width;
    HEIGHT = HEADER->height;
    Gfx2DBeginDraw(1);
    Gfx2DSetCorner1(GAUGE_X, GAUGE_Y, 0.0f, 0.0f);
    Gfx2DSetCorner2(GAUGE_X + (f32)WIDTH * PART, GAUGE_Y + (f32)HEIGHT, (f32)WIDTH * PART, (f32)HEIGHT);
    Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
    move_depth(1.0f);
    use_text();
    TextQueueStyled(179.0f + X, 10.0f + Y, TEXT_WHITE, 1, 0, "%2d", 1.0f, 0.0f, (s8)UnitGetGauge(WINDOW->UNIT));
    TextQueueStyled(203.0f + X, 10.0f + Y, TEXT_GREEN, 1, 0, "/%2d", 1.0f, 0.0f, TRANSFORM_FULL);
  }
  move_depth(1.0f);
}
