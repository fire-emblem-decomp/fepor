#include "m2c/m2c_prelude.h"
#include "game/map/target_list.h"
#include "game/map/visitor_obj.h"
#include "game/map/mind_ids.h"
#include "game/proto/kouho_selector.h"
u8 EventHasPoke(s32, s32, s32);

// lists a door and a chest that the key opens, with the OPENS bit
void LockVisitTile(VisitorFlags8028ECD0 *COLLECTOR, s32 X, s32 Y) {
  if ((COLLECTOR->FLAGS & OPENS_DOORS) && EventHasPoke(MIND_OPEN_DOOR, X, Y)) {
    KouhoListAdd(&lbl_802F99C0, X, Y, 0, OPENS_DOORS);
  }
  if ((COLLECTOR->FLAGS & OPENS_CHESTS) && EventHasPoke(MIND_OPEN_CHEST, X, Y)) {
    KouhoListAdd(&lbl_802F99C0, X, Y, 0, OPENS_CHESTS);
  }
}
