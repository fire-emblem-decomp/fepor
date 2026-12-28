#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"

// the copy constructor of a point
void *WindowPointCopy(void *DEST, const void *SOURCE) {
    *(u32 *)DEST = *(const u32 *)SOURCE;
    return DEST;
}
