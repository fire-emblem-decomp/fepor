#include "m2c/m2c_prelude.h"
#include "game/menu/full_bag_unit.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/unit_transform.h"

// the unit that gave up its beast accessory changes its form
void FullBagUpdateTransformed(void) {
    if ((lbl_80375730->FLAGS & UNIT_BEAST_ACCESSORY) && ((u8)UnitHasBeastAccessory(lbl_80375730) == 0)) {
        UnitTransform(lbl_80375730);
    }
}
