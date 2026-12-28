#include "m2c/m2c_prelude.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
s32 MapGetStepCost(Map802D49F8 *m, s32 x, s32 y);

// lists a free tile that the passenger can stand on
void DropVisitTile(void *COLLECTOR, s32 X, s32 Y) {
  if (lbl_802D49F8.units[(0 << 6) + (s8)X + (s8)Y * 64] == 0 && (s16)MapGetStepCost(&lbl_802D49F8, X, Y) <= 30000) {
    KouhoListAdd(&lbl_802F99C0, X, Y, 0, 0);
  }
}
