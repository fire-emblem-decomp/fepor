#include "m2c/m2c_prelude.h"
#include "game/menu/unit_status_literals.h"
#include "game/menu/unit_status_strings.h"
#include "game/menu/unit_status_work.h"
#include "game/proto/menu_functions.h"
#include "game/proto/proc.h"
#include "game/proto/sound_manager.h"
#include "game/menu/unit_help_places.h"
#include "game/map/game_state.h"
#include "game/system/pad_record.h"
#include "game/menu/help_window_record.h"
#include "game/menu/unit_help_first_places.h"
#include "game/menu/unit_status_display.h"
#include "game/proto/help_window.h"
#include "game/proto/unit_stats.h"
#pragma force_active off

void UnitStatusShowHelp(Disp8008A00C *WINDOW, Ent80293038 *PLACE);

// the labels of E_Xinfo for a new page and for another unit
#define XINFO_LABEL_PAGE 1
#define XINFO_LABEL_UNIT 2
#define XINFO_LABEL_CLOSE 3

// 0 for the place of an item, a state or a skill the unit doesn't have
static inline s32 has_help(Disp8008A00C *WINDOW, u8 KIND) {
  if (KIND >= XINFO_HELP_STATE && KIND <= XINFO_HELP_STATE + XINFO_STATES - 1) {
    s32 i = KIND - XINFO_HELP_STATE;
    if (WINDOW->STATE_ICONS[i] == -1) {
      return 0;
    }
    return 1;
  }
  if (KIND >= XINFO_HELP_ITEM && KIND <= XINFO_HELP_ITEM + XINFO_ITEMS - 1) {
    if (UnitGetItemChecked(WINDOW->UNIT, KIND - XINFO_HELP_ITEM)->ITEM != 0) {
      return 1;
    }
    return 0;
  }
  if (KIND >= XINFO_HELP_SKILL && KIND <= XINFO_HELP_SKILL + XINFO_SKILLS - 1) {
    s32 i = KIND - XINFO_HELP_SKILL;
    if (WINDOW->SKILLS[i] == 0) {
      return 0;
    }
    return 1;
  }
  return 1;
}

// the buttons in the unit window: b closes it, left and right turn the page, up and down go to the next unit of the army, a to the
// one it carries or is carried by, and y shows the help
void UnitStatusPageInput(ProcDisp8008A00C *PROC) {
  u32 REPEATED;
  u32 PRESSED;
  Disp8008A00C *WINDOW;
  u32 HELD;

  WINDOW = ((UnitStatusProc *)PROC)->W.DISPLAY;
  HELD = PLAYER_PAD->held;
  REPEATED = PLAYER_PAD->trig;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    return;
  }
  if (PRESSED & PAD_KEY_B) {
    ProcGoto((Proc802B0BB8 *)PROC, XINFO_LABEL_CLOSE);
    SFXPlay(XINFO_STR_SOUND_CANCEL1, 0x64);
    return;
  }
  if (REPEATED & PAD_ANY_RIGHT) {
    ProcGoto((Proc802B0BB8 *)PROC, XINFO_LABEL_PAGE);
    WINDOW->STEP = 1;
    SFXPlay(XINFO_STR_SOUND_INFO_WINDOW_SELECT1, 0x64);
    return;
  }
  if (REPEATED & PAD_ANY_LEFT) {
    ProcGoto((Proc802B0BB8 *)PROC, XINFO_LABEL_PAGE);
    WINDOW->STEP = -1;
    SFXPlay(XINFO_STR_SOUND_INFO_WINDOW_SELECT1, 0x64);
    return;
  }
  if (REPEATED & PAD_ANY_UP) {
    ProcGoto((Proc802B0BB8 *)PROC, XINFO_LABEL_UNIT);
    WINDOW->STEP = -1;
    SFXPlay(XINFO_STR_SOUND_INFO_WINDOW_UNIT_SELECT1, 0x64);
    return;
  }
  if (REPEATED & PAD_ANY_DOWN) {
    ProcGoto((Proc802B0BB8 *)PROC, XINFO_LABEL_UNIT);
    WINDOW->STEP = 1;
    SFXPlay(XINFO_STR_SOUND_INFO_WINDOW_UNIT_SELECT1, 0x64);
    return;
  }
  if ((REPEATED & PAD_KEY_A) && WINDOW->UNIT->LINK) {
    ProcGoto((Proc802B0BB8 *)PROC, XINFO_LABEL_UNIT);
    WINDOW->STEP = 0;
    SFXPlay(XINFO_STR_SOUND_INFO_WINDOW_UNIT_SELECT1, 0x64);
    return;
  }
  if (PRESSED & PAD_KEY_Y) {
    Idx80275650 START = lbl_80275650;
    Ent80293038 *PLACE;
    WINDOW->MODE = 1;
    WINDOW->PLACE = START.FIRST[WINDOW->SPAGE];
    while (!has_help(WINDOW, lbl_80293038[WINDOW->SPAGE].PLACES[WINDOW->PLACE].KIND)) {
      WINDOW->PLACE = lbl_80293038[WINDOW->SPAGE].PLACES[WINDOW->PLACE].INSTEAD;
    }
    PLACE = &lbl_80293038[WINDOW->SPAGE].PLACES[WINDOW->PLACE];
    HelpOpenText(&lbl_8033AD68, (Proc802B0BB8 *)PROC, (u8 *)(XINFO_STR_DUMMY), PLACE->X, PLACE->Y);
    UnitStatusShowHelp(WINDOW, PLACE);
    return;
  }
  // from the second playthrough on the c stick turns the model
  if (lbl_8033A708.PLAYTHROUGH >= 2) {
    WINDOW->TURN -= (s32)(PLAYER_PAD->status->substickX * K_0_0625);
    if (WINDOW->TURN < K_MINUS_360) {
      WINDOW->TURN += K_360;
    }
    if (WINDOW->TURN > K_360) {
      WINDOW->TURN = WINDOW->TURN - K_360;
    }
  }
}
