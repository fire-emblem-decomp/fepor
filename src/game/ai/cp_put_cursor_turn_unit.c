#include "m2c/m2c_prelude.h"
#include "game/proto/unit_motion.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/map/map_look.h"
#include "game/ai/cp_put_cursor_work.h"

static inline void turn_to_target(void *UNIT, CpPutCursorProc *PROC) {
  u8 FOG = lbl_80375529 == 1 || lbl_80375529 == 2;

  if (FOG && lbl_8033A708.PHASE == FACTION_ENEMY && lbl_802D49F8.SIGHT[lbl_802F99A8.X + (lbl_802F99A8.Y * 64)] == 0) {
    return;
  }
  MuRotationToTile(UNIT, PROC->W.X, PROC->W.Y, 0x10, (uptr)PROC);
}

// turns the unit to its target, unless the fog hides it
void CpPutCursorTurnUnit(CpPutCursorProc *PROC) {
  turn_to_target(lbl_802F99A8.UNIT, PROC);
}
