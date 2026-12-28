#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"
#include "game/save/stream_name.h"

s32 StreamGetU16(Stream8017C2A4 *STREAM) {
  u8 HIGH = *STREAM->CUR++;
  u8 LOW = *STREAM->CUR++;
  return (HIGH << 8) + LOW;
}
