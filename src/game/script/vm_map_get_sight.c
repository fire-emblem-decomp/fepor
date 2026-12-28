#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/map/map_grids.h"

// script call MapGetSight
u8 vm_MapGetSight(s32 X, s32 Y) {
  return (lbl_802D49F8.SIGHT + (s8)X)[((s8)Y * 64)];
}
