#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/save/stream_name.h"
#include "game/proto/save_functions.h"

// reads what a unit counts (its rhythm, its kills) from a save
void UnitCountsLoad(Unit802BB9C4F228 *COUNTS, Stream8017C2A4 *SAVE) {
  COUNTS->RHYTHM = StreamGetU16(SAVE);
  COUNTS->KILLS = StreamGetU16(SAVE);
  COUNTS->CHAPTER_KILLS = StreamGetU16(SAVE);
  COUNTS->TILES_WALKED = StreamGetU16(SAVE);
  COUNTS->H230 = StreamGetU16(SAVE);
  COUNTS->H232 = StreamGetU16(SAVE);
  COUNTS->LAST_CHAPTER = StreamGetU8(SAVE);
  COUNTS->B235 = StreamGetU8(SAVE);
}
