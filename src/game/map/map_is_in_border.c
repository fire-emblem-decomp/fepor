#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/current_map.h"

// whether a tile lies in the border around the part of the map that is played on
u8 MapIsInBorder(void *OBJECT, s32 X, s32 Y) {
    Obj8037554C *MAP = OBJECT;
    u8 BORDER;

    BORDER = MAP->BORDER;
    if (X < (s32) BORDER) {
        return 1U;
    }
    if (Y < (s32) BORDER) {
        return 1U;
    }
    if (X >= (s32) (MAP->W - BORDER)) {
        return 1U;
    }
    return (u8) ((MAP->H - BORDER) <= Y);
}
