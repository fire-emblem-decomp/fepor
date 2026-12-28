#include "m2c/m2c_prelude.h"
#include "game/item/item_record.h"
#include "game/proto/script_functions.h"
#include "game/proto/system_functions.h"

// script call ItemGetIndex
u16 vm_ItemGetIndex(const char *IID) {
    const ItemRec *ITEM = (const ItemRec *)ItemGetByIID(IID);
    if (ITEM == NULL) {
        return 0U;
    }
    return ITEM->uidx;
}
