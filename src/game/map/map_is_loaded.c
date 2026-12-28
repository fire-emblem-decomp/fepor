#include "m2c/m2c_prelude.h"
#include "game/proto/map_is_loaded.h"

#include "game/map/map_look.h"
#include "game/map/map_record.h"

// whether a map is loaded
u8 MapIsLoaded(void *PROC) {
    if (lbl_8037554C == NULL) {
        return 0;
    }
    return (u32)((Obj8037554C *)lbl_8037554C)->FLAGS >> 30 & 1;
}
