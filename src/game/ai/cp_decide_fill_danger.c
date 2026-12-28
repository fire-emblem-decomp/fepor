#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/proc.h"
#include "game/map/mind_record.h"

u8 AiFillUnitDanger(void *u, u8 n);

// fills the danger grid for the unit, two enemies per frame
void CpDecideFillDanger(void *PROC) {
  if (AiFillUnitDanger(lbl_802F99A8.UNIT, 2)) {
    ProcWake(PROC);
  }
}
