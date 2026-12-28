#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_picture_view.h"

// how many pixels of the picture a tile is wide
f32 MapPictureGetTileSize(void) {
    return lbl_80375548->texW / lbl_80375548->w;
}
