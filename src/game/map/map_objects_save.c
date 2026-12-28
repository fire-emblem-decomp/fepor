#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/stream_write.h"
#include "game/save/save_wire.h"

// writes the objects of the map to a save
void MapObjectsSave(EvList80335B58 *LIST, void *SAVE) {
  save_put_evlist(SAVE, LIST);
}
