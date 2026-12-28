#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/ai/cp_put_cursor_work.h"
#include "game/map/map_look.h"
#include "game/unit/unit_ids.h"

#ifdef __MWERKS__
void BMSetCursor(void *arg0, f32 arg1, f32 arg2);
#endif

static inline u8 has_fog(void) { return lbl_80375529 == 1 || lbl_80375529 == 2; }
// moves the map to the cursor. skipped when fog hides the tile an enemy aims at
void CpPutCursorPlace(CpPutCursorProc *PROC) {
  u8 FOG = has_fog();
  if (FOG && lbl_8033A708.PHASE == FACTION_ENEMY && lbl_802D49F8.SIGHT[(s8)PROC->W.X + ((s8)PROC->W.Y << 6)] == 0) {
    ProcGoto(PROC_OF(PROC), 0x63);
    return;
  }
  BMSetCursor(&lbl_8033A708, PROC->W.X, PROC->W.Y);
}
