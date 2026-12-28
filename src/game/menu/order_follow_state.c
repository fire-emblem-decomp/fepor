#include "m2c/m2c_prelude.h"
#include "game/menu/order_menu_mode.h"
#include "game/menu/menu_item_work.h"
#include "game/map/mind_ids.h"

s32 OrderFollowState(void) {
  if (lbl_803764A0 == MIND_ORDER) {
    return MENU_ITEM_NORMAL;
  }
  return MENU_ITEM_HIDDEN;
}
