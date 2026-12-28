#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"
#include "game/save/stream_name.h"

static inline u8 read_byte(Stream8017C2A4 *STREAM) {
  return *STREAM->CUR++;
}

u64 StreamGetU64(Stream8017C2A4 *STREAM) {
  u64 VALUE = (u64)read_byte(STREAM) << 56;
  VALUE += (u64)read_byte(STREAM) << 48;
  VALUE += (u64)read_byte(STREAM) << 40;
  VALUE += (u64)read_byte(STREAM) << 32;
  VALUE += (u64)read_byte(STREAM) << 24;
  VALUE += (u64)read_byte(STREAM) << 16;
  VALUE += (u64)read_byte(STREAM) << 8;
  VALUE += (u64)read_byte(STREAM);
  return VALUE;
}
