// the stream classes of rt_stream.c for code compiled as c++
#include "m2c/m2c_prelude.h"
#include "game/save/stream_classes.h"
#include "game/save/stream_inlines.h"
#include "game/proto/arena.h"

u8 *V8028E1BC::v0() {
  return static_cast<u8 *>(BEGIN);
}

s32 V8028E1BC::v1() {
  return SIZE;
}

V8028EBB8::V8028EBB8(s32 LENGTH) {
  VT = STREAM_8028EBB8_VTABLE;
  char LABEL[] = "";
  if (LENGTH > 0) {
    BEGIN = ArenaAlloc(LENGTH, LABEL, 0);
    CUR = static_cast<u8 *>(BEGIN);
    SIZE = BEGIN != NULL ? LENGTH : 0;
    OWNED = BEGIN != NULL;
  }
}
