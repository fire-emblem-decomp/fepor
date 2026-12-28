#include "m2c/m2c_prelude.h"
#include "game/menu/unit_status_strings.h"
#include "game/menu/unit_status_work.h"
#include "game/proto/menu_functions.h"
#include "game/proto/sound_manager.h"
#include "game/menu/unit_help_places.h"
#include "game/system/pad_record.h"
#include "game/menu/help_window_record.h"
#include "game/proto/unit_stats.h"
#include "game/proto/help_window.h"
#include "game/menu/unit_status_display.h"

void UnitStatusShowHelp(Disp8008A00C *WINDOW, Ent80293038 *PLACE);

static inline s16 state_icon(Disp8008A00C *WINDOW, s32 i) { return WINDOW->STATE_ICONS[i]; }
static inline Tbl80375488 *skill(Disp8008A00C *WINDOW, s32 i) { return WINDOW->SKILLS[i]; }
// 0 for the place of an item, a state or a skill the unit doesn't have
static inline s32 has_help(Disp8008A00C *WINDOW, u32 KIND) {
  if (KIND >= XINFO_HELP_STATE && KIND <= XINFO_HELP_STATE + XINFO_STATES - 1) {
    if (state_icon(WINDOW, KIND - XINFO_HELP_STATE) == -1) return 0;
    return 1;
  }
  if (KIND >= XINFO_HELP_ITEM && KIND <= XINFO_HELP_ITEM + XINFO_ITEMS - 1) {
    if (UnitGetItemChecked(WINDOW->UNIT, KIND - XINFO_HELP_ITEM)->ITEM != NULL) return 1;
    return 0;
  }
  if (KIND >= XINFO_HELP_SKILL && KIND <= XINFO_HELP_SKILL + XINFO_SKILLS - 1) {
    if (skill(WINDOW, KIND - XINFO_HELP_SKILL) == 0) return 0;
    return 1;
  }
  return 1;
}

static inline s8 neighbour(Disp8008A00C *WINDOW, s32 PLACE, s32 WAY) { return lbl_80293038[WINDOW->SPAGE].PLACES[PLACE].NEIGHBOURS[WAY]; }
// the hand goes on in one direction to the next place that has something, and shows its help
static inline void move_hand(Disp8008A00C *WINDOW, s32 WAY) {
  s32 PLACE = WINDOW->PLACE;
  do {
    PLACE = neighbour(WINDOW, PLACE, WAY);
    if (PLACE == -1) return;
  } while (!has_help(WINDOW, lbl_80293038[WINDOW->SPAGE].PLACES[PLACE].KIND));
  WINDOW->PLACE = PLACE;
  UnitStatusShowHelp(WINDOW, &lbl_80293038[WINDOW->SPAGE].PLACES[WINDOW->PLACE]);
  SFXPlay(XINFO_STR_SOUND_INFO_WINDOW_MOVE1, 100);
}

// the buttons while the unit window shows its help. b or y ends it
void UnitStatusHelpInput(ProcDisp8008A00C *PROC) {
  Disp8008A00C *WINDOW = ((UnitStatusProc *)PROC)->W.DISPLAY;
  Pad802F9918 *BUTTONS = PLAYER_PAD;
  u32 PRESSED = BUTTONS->held & (BUTTONS->prev ^ BUTTONS->held);
  u32 REPEATED = BUTTONS->trig;

  if ((PRESSED & PAD_KEY_B) || (PRESSED & PAD_KEY_Y)) {
    WINDOW->MODE = 0;
    HelpClose(&lbl_8033AD68);
    return;
  }
  if (REPEATED & PAD_ANY_UP) {
    move_hand(WINDOW, XINFO_UP);
    return;
  }
  if (REPEATED & PAD_ANY_DOWN) {
    move_hand(WINDOW, XINFO_DOWN);
    return;
  }
  if (REPEATED & PAD_ANY_LEFT) {
    move_hand(WINDOW, XINFO_LEFT);
    return;
  }
  if (REPEATED & PAD_ANY_RIGHT) {
    move_hand(WINDOW, XINFO_RIGHT);
  }
}
