#include "m2c/m2c_prelude.h"

#include "game/save/stream_record.h"

// slot 3 of the stream that is written to: how much is in it so far
s32 OutputStreamGetSize(const Stream8028E1BC *STREAM) {
  return (u8 *)STREAM->CUR - (u8 *)STREAM->BEGIN;
}
