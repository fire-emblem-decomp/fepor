#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_unload.h"
#include "game/map/map_record.h"

#include "game/map/map_look.h"

// unloads a map, the current one for NULL
void MapFree(Obj8037554C *MAP) {
    uptr TARGET;

    TARGET = (uptr)MAP;
    if (TARGET == 0U) {
        TARGET = (uptr)lbl_8037554C;
    }
    if (TARGET != 0U) {
        MapUnload((Obj8037554C *)TARGET);
        if (TARGET == (uptr)lbl_8037554C) {
            lbl_8037554C = NULL;
        }
    }
}
