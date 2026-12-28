#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/proto/map_functions_apart.h"

// the picture of a map goes, for the base. MapPictureFree finds it itself
void MapPictureFreeCurrent(void) {
  MapGetCurrent();
  MapPictureFree();
}
