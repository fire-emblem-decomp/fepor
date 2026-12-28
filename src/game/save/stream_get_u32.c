#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"
#include "game/save/stream_name.h"

static inline u8 read_byte(Stream8017C2A4 *STREAM) {
  return *STREAM->CUR++;
}

s32 StreamGetU32(Stream8017C2A4 *STREAM) {
  u32 VALUE = (u32)read_byte(STREAM) << 24;
  VALUE += read_byte(STREAM) << 16;
  VALUE += read_byte(STREAM) << 8;
  VALUE += read_byte(STREAM);
  return VALUE;
}
