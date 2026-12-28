#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/save_functions.h"
#include "game/save/save_wire.h"

// reads the objects of the map from a save
void MapObjectsLoad(EvList80335B58 *LIST, void *SAVE) {
  save_get_evlist(SAVE, LIST);
}
