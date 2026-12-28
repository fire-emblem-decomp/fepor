#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_functions.h"
#include "game/item/item_slot.h"
#include "game/battle/empty_weapon_slot.h"
#include "game/proto/item_functions.h"
#include "game/battle/battle_record.h"

static inline ItemSlot *weapon_of(Battle8033AEACSide *u) {
    if (u->USES_LEFT <= 0) {
        return &lbl_803754B8;
    }
    return &u->WEAPON;
}

static inline ItemRec *item_of(ItemSlot *h) { return h->ITEM; }
static inline u8 can_use(Battle8033AEACSide *u, ItemSlot *h) { return UnitStateAllowsItem(&u->unit, h->ITEM); }
static inline u8 chk2(ItemSlot *h, Battle8033AEACSide *u) { return UnitStateAllowsItem(&u->unit, h->ITEM); }

// arms a side with any of its eight slots, whatever the distance
void BattleSideTakeItem(Battle8033AEACSide *SIDE, s32 SLOT) {
    ItemSlot *ACCESSORY;

    SIDE->WEAPON_SLOT = SLOT;
    if (SIDE->WEAPON_SLOT < 0) {
        ItemSlotClear(&SIDE->WEAPON);
        ItemSlotClear(&SIDE->HELD);
        return;
    }
    ItemAssign(&SIDE->WEAPON, UnitGetItemChecked(&SIDE->unit, SIDE->WEAPON_SLOT));
    ItemAssign(&SIDE->HELD, UnitGetItemChecked(&SIDE->unit, SIDE->WEAPON_SLOT));
    SIDE->USES_LEFT = SIDE->WEAPON.USES;
    if (weapon_of(SIDE)->ITEM != NULL && !UnitStateAllowsItem(&SIDE->unit, item_of(weapon_of(SIDE)))) {
        ItemSlotClear(&SIDE->WEAPON);
    }
    if (SIDE->HELD.ITEM != NULL) {
        SIDE->EFFECTIVE_AGAINST |= SIDE->HELD.ITEM->KINDS;
    }
    ACCESSORY = UnitGetAccessory(&SIDE->unit);
    if (ACCESSORY != NULL && ACCESSORY->ITEM != NULL) {
        SIDE->EFFECTIVE_AGAINST |= ACCESSORY->ITEM->KINDS;
    }
}
