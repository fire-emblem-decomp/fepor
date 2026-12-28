#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/unit/unit_ids.h"
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_def.h"
#include "game/proto/unit_get_luck.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_quick.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/menu_functions.h"
#pragma force_active off
#pragma pool_strings on

#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif
/* earlier strings of the real tu: only reproduces the pool offsets */
void DrawStats_pad(void) {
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
  strcpy(0, "MD_WLV_E");
  strcpy(0, "MD_TRANS_E");
  strcpy(0, "MD_TYPE_E");
  strcpy(0, "MSFX_HUM");
  strcpy(0, "MSFX_ANI");
  strcpy(0, "MSFX_KNI");
  strcpy(0, "MSFX_ARM");
  strcpy(0, "MSFX_BEAST");
  strcpy(0, "MSFX_BIRD");
  strcpy(0, "MSFX_FLY");
  strcpy(0, "MSFX_DRA");
  strcpy(0, "MD_BUILD_E");
  strcpy(0, "\201|\201|");
  strcpy(0, "MP_RNG");
  strcpy(0, "%3d");
  strcpy(0, "MP_ATK");
  strcpy(0, "MP_HIT");
  strcpy(0, "MP_AVO");
  strcpy(0, "MP_CRIT");
  strcpy(0, "MP_CAVO");
  strcpy(0, "MP_SFX");
}

// one stat: its label, the plain value, green when the class doesn't let it grow any more, and behind it what weapons, items and
// skills add or take away now. SHOWN gets the plain value
static inline void draw_stat(f32 X, f32 Y, char *KEY, s8 PLAIN, s8 VALUE, s32 LIMIT, s32 *SHOWN) {
  u8 COLOR;

  move_depth(-2.0f);
  use_text();
  TextQueueStyled(X, Y, TEXT_YELLOW, 1, 0, MessageGet(KEY), 1.0f, 0.0f);
  COLOR = TEXT_WHITE;
  if (PLAIN >= LIMIT) {
    COLOR = TEXT_DARK_GREEN_PULSING;
  }
  TextQueueStyled(47.0f + X, Y, COLOR, 1, 0, "%2d", 1.0f, 0.0f, *SHOWN = PLAIN);
  DrawBonusDigits(VALUE - *SHOWN, 70.0f + X, 5.0f + Y);
  move_depth(2.0f);
}

// the panel with the seven stats of a unit
void DrawStats(Unit802BB9C4 *UNIT, f32 X, f32 Y) {
  s32 SHOWN;

  DrawPanel(PANEL_ALPHA, 0, X, Y, 274.0f, 130.0f);
  move_depth(-1.0f);
  draw_title(4.0f + X, 10.0f + Y, 134.0f, TEXT_STEEL_BLUE, MessageGet("MD_PERSONAL_E"));
  use_text();
  draw_stat(17.0f + X, 40.0f + Y, "MP_STR", UnitGetBaseStr(UNIT), UnitGetStr(UNIT), UNIT->CLASS->CAPS[STAT_STRENGTH], &SHOWN);
  draw_stat(17.0f + X, 65.0f + Y, "MP_MPOW", UnitGetBaseMpow(UNIT), UnitGetMpow(UNIT), UNIT->CLASS->CAPS[STAT_MAGIC], &SHOWN);
  draw_stat(17.0f + X, 90.0f + Y, "MP_TECH", UnitGetBaseTech(UNIT), UnitGetTech(UNIT), UNIT->CLASS->CAPS[STAT_SKILL], &SHOWN);
  draw_stat(147.0f + X, 15.0f + Y, "MP_QUICK", UnitGetBaseQuick(UNIT), UnitGetQuick(UNIT), UNIT->CLASS->CAPS[STAT_SPEED], &SHOWN);
  draw_stat(147.0f + X, 40.0f + Y, "MP_LUCK", UnitGetBaseLuck(UNIT), UnitGetLuck(UNIT), LUCK_CAP, &SHOWN);
  draw_stat(147.0f + X, 65.0f + Y, "MP_DEF", UnitGetBaseDef(UNIT), UnitGetDef(UNIT), UNIT->CLASS->CAPS[STAT_DEFENSE], &SHOWN);
  draw_stat(147.0f + X, 90.0f + Y, "MP_MDEF", UnitGetBaseMdef(UNIT), UnitGetMdef(UNIT), UNIT->CLASS->CAPS[STAT_RESISTANCE], &SHOWN);
  move_depth(1.0f);
}
