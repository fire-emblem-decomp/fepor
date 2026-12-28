#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_transform.h"

// a unit that has lost the item that keeps it transformed has changed back, now in its values too
void TradeUpdateTransformed(void) {
  if ((lbl_802F99A8.UNIT->FLAGS & UNIT_BEAST_ACCESSORY) && !(u8)UnitHasBeastAccessory(lbl_802F99A8.UNIT)) {
    UnitTransform(lbl_802F99A8.UNIT);
  }
  if ((lbl_802F99A8.TARGET->FLAGS & UNIT_BEAST_ACCESSORY) && !(u8)UnitHasBeastAccessory(lbl_802F99A8.TARGET)) {
    UnitTransform(lbl_802F99A8.TARGET);
  }
}
