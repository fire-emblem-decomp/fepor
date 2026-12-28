#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

// 1 for the kinds that strike against resistance: flame, thunder, wind and staves
u8 ItemKindIsMagic(u8 KIND) {
    if ((KIND >= ITEM_KIND_FLAME) && (KIND <= ITEM_KIND_ROD)) {
        return 1;
    }
    return 0;
}
