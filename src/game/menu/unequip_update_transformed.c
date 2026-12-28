#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_transform.h"

#ifdef __MWERKS__
void PathCutToMove(s8 MODE);
#else
void PathCutToMove(s32 MODE);
#endif

// the unit took off its beast accessory and changes its form. the route the player draws goes on with its new move
void UnequipUpdateTransformed(void) {
  UnitTransform(lbl_802F99A8.UNIT);
  PathCutToMove(UnitGetMove(lbl_802F99A8.UNIT));
}
