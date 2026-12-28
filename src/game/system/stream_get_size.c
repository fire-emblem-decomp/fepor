#include "m2c/m2c_prelude.h"
#include "game/save/stream_record.h"

// slot 3 of the streams
s32 StreamGetSize(Stream8028E1BC *STREAM) {
  return STREAM->SIZE;
}
