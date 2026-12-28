#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_lists.h"

// script call ForceGetCount
s32 vm_ForceGetCount(s32 FACTION) {
  return ForceGetCount(&lbl_802D4744[FACTION]);
}
