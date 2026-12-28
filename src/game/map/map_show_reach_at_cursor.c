#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/move_limit_view.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/system/pad_record.h"

// the unit whose reach is shown, and whether that was set up
extern Unit802BB9C4 *lbl_80375AB0;
extern s8 lbl_80375AB4;

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

// shows how far an enemy or an ally can go and strike while the cursor is on it, once the cursor stands still. a lesson can turn that
// off (FLAG6)
void MapShowReachAtCursor(void) {
  Unit802BB9C4 *UNIT;

  if (!lbl_80375AB4) {
    lbl_80375AB0 = NULL;
    lbl_80375AB4 = 1;
  }
  UNIT = unit_by_id(*(lbl_802D49F8.units + (s8)lbl_8033A708.GRID_X + (s8)lbl_8033A708.GRID_Y * 64));
  if (lbl_80375AB0 == UNIT) {
    return;
  }
  if ((PLAYER_PAD->held & (PAD_KEY_LEFT | PAD_KEY_RIGHT | PAD_KEY_DOWN | PAD_KEY_UP)) || PLAYER_PAD->status->stickX ||
      PLAYER_PAD->status->stickY) {
    if (UNIT == NULL) {
      MoveLimitViewClose();
      lbl_80375AB0 = NULL;
    }
  } else if (lbl_8033A708.OPT.F.REACH_AT_CURSOR_OFF != 1) {
    lbl_80375AB0 = UNIT;
    if (UNIT == NULL || UNIT->GROUP->FACTION == FACTION_PLAYER) {
      MoveLimitViewClose();
    } else {
      UnitMarkReach(UNIT);
      MoveLimitViewOpen();
    }
  }
}
