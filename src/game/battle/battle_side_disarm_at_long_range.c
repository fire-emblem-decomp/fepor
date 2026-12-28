#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"
#include "game/battle/battle_record.h"
#include "game/battle/empty_weapon_slot.h"

static inline void *weapon_of(Battle8033AEACSide *u) { return u->USES_LEFT <= 0 ? (void *)&lbl_803754B8 : (void *)&u->WEAPON; }

// takes the defender's weapon when the attack comes from very far, or when its own weapon is one for very far and the attacker's
// isn't
void BattleSideDisarmAtLongRange(Battle8033AEACSide *DEFENDER, Battle8033AEACSide *ATTACKER) {
    if (*ItemGetFlags(weapon_of(ATTACKER)) & ITEM_LONGFAR) {
        ItemSlotClear(&DEFENDER->WEAPON);
    }
    if (*ItemGetFlags(weapon_of(DEFENDER)) & ITEM_LONGFAR) {
        if (!(*ItemGetFlags(weapon_of(ATTACKER)) & ITEM_LONGFAR)) {
            ItemSlotClear(&DEFENDER->WEAPON);
        }
    }
}
