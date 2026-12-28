#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/map/mind_record.h"
#include "game/map/map_look.h"

// a torch is only of use in fog
s32 TorchIsUseful(void) {
  u8 FOG = lbl_80375529 == 1 || lbl_80375529 == 2;
  if (!FOG) {
    return 0;
  }
  return UnitStatesAllowTorch(&lbl_802F99A8.UNIT->ST);
}
