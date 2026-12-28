#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/unit_motion.h"

// after a trade: a unit that has lost the item that keeps it transformed changes back
void TradeTransformBack(sptr PARENT) {
  if ((lbl_802F99A8.UNIT->FLAGS & UNIT_BEAST_ACCESSORY) && !(u8)UnitHasBeastAccessory(lbl_802F99A8.UNIT)) {
    MuTransformOpenHurried(lbl_802F99A8.UNIT, (void *)PARENT);
  }
  if ((lbl_802F99A8.TARGET->FLAGS & UNIT_BEAST_ACCESSORY) && !(u8)UnitHasBeastAccessory(lbl_802F99A8.TARGET)) {
    MuTransformOpenHurried(lbl_802F99A8.TARGET, (void *)PARENT);
  }
}
