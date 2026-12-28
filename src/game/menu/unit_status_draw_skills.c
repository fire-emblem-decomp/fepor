#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/menu/unit_status_strings.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/save/system_record.h"
#include "game/proto/skill_text.h"
#include "game/gfx/icon_sheet_class.h"
#ifdef __MWERKS__
void IconSheetDraw(IconSheet8005A498Native *SHEET, s32 X, s32 Y, u8 ICON);
#else
#include "game/proto/icon_sheet.h"
#endif
#pragma force_active off
#pragma use_lmw_stmw on

s32 SkillSetCapacity(void *SKILLS);

// one skill: its icon and its name
static inline void draw_skill(Tbl80375488 *SKILL, f32 X, f32 Y) {
  IconSheetDraw(lbl_802FA830, (s32)(X - 5.0f), (s32)Y, SKILL->ICON);
  use_text();
  TextQueueStyled(28.0f + X, Y, TEXT_WHITE, 1, 0, SkillGetName(SKILL), 1.0f, 0.0f);
}

// the second page's panel with the skills: how much of the class's capacity they take, the two of the class and up to five of
// the unit's own
void UnitStatusDrawSkills(const Disp8008A00C *WINDOW) {
  f32 X = 249.0f + WINDOW->PAGE_X;
  f32 Y = WINDOW->PAGE_Y;
  Unit802BB9C4 *UNIT = WINDOW->UNIT;
  Unit802BB9C4Class *CLASS;
  Tbl80375488 *SKILL;
  s32 USED;
  Tbl80375488 *OWN_SKILL;
  s32 i;
  f32 LEFT;

  DrawPanel(PANEL_ALPHA, 0, X, Y, 296.0f, 256.0f);
  move_depth(-1.0f);
  draw_title(4.0f + X, 10.0f + Y, 75.0f, TEXT_STEEL_BLUE, MessageGet(XINFO_STR_MD_SKILL_E));
  draw_picture(144.0f + X, 63.0f + Y, XINFO_LINE, 1.0f, TEXT_GREY, 0xFF);
  move_depth(-1.0f);
  use_text();
  CLASS = UNIT->CLASS;
  USED = SkillSetCapacity(UNIT->SKILLS);
  DrawCapacityDial(CLASS->CAPACITY, 8.0f + X, 64.0f + Y, (f32) (USED - SkillSetCapacity(CLASS->SKILL_BYTES)));
  use_text();
  TextQueueStyled(10.0f + X, 30.0f + Y, TEXT_YELLOW, 1, 0, MessageGet(XINFO_STR_MD_JOB), 1.0f, 0.0f);
  for (i = 0; i < 2; i++) {
    if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
      LEFT = 56.0f;
    } else {
      LEFT = 80.0f;
    }
    SKILL = WINDOW->SKILLS[i];
    if (SKILL != NULL) {
      draw_skill(SKILL, X + LEFT + (f32) (i * 119), 30.0f + Y);
    }
  }
  use_text();
  TextQueueStyled(140.0f + X, 65.0f + Y, TEXT_YELLOW, 1, 0, MessageGet(XINFO_STR_MD_PSN), 1.0f, 0.0f);
  for (i = 2; i < 7; i++) {
    OWN_SKILL = WINDOW->SKILLS[i];
    if (OWN_SKILL != NULL) {
      draw_skill(OWN_SKILL, 155.0f + X, 90.0f + Y + (f32) ((i - 2) * 32));
    }
  }
  move_depth(2.0f);
}
