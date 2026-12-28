#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/save/stream_name.h"
#include "game/proto/stream_write.h"

// writes the same into a save
void UnitCountsSave(Unit802BB9C4F228 *COUNTS, Stream8017C2A4 *SAVE) {
  StreamPutU16(SAVE, COUNTS->URHYTHM);
  StreamPutU16(SAVE, COUNTS->KILLS);
  StreamPutU16(SAVE, COUNTS->UCHAPTER_KILLS);
  StreamPutU16(SAVE, COUNTS->TILES_WALKED);
  StreamPutU16(SAVE, COUNTS->H230);
  StreamPutU16(SAVE, COUNTS->H232);
  StreamPutU8(SAVE, COUNTS->LAST_CHAPTER);
  StreamPutU8(SAVE, COUNTS->B235);
}
