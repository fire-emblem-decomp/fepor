#include "m2c/m2c_prelude.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/unit_motion.h"
#include "game/menu/full_bag_unit.h"

// the same as a scene on the map
void FullBagTransformBack(sptr PARENT) {
    if ((lbl_80375730->FLAGS & UNIT_BEAST_ACCESSORY) && ((u8)UnitHasBeastAccessory(lbl_80375730) == 0)) {
        MuTransformOpenHurried(lbl_80375730, (void *)PARENT);
    }
}
