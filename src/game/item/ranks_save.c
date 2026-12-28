#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/stream_write.h"

// writes the weapon ranks of a unit into a save
void RanksSave(sptr RANKS, sptr SAVE) {
  StreamPutBytes((void *)SAVE, 8, (void *)RANKS);
}
