// the stream classes of the game for code compiled as c: their tables, and a stream over a buffer
#include "m2c/m2c_prelude.h"
#include "game/save/stream_record.h"
#include "game/proto/arena.h"

void __dl__FPv(void *OBJECT);

static void *stream_begin(const Stream8028E1BC *STREAM) {
  return STREAM->BEGIN;
}

static s32 stream_size(const Stream8028E1BC *STREAM) {
  return STREAM->SIZE;
}

static Stream8028E1BC *stream_destroy(Stream8028E1BC *STREAM, s16 FLAGS);

const PortStreamVTable PORT_STREAM_BASE_VTABLE = {{NULL, NULL}, stream_begin, stream_size, stream_destroy};
const PortMemoryStreamVTable PORT_STREAM_MEMORY_VTABLE = {
  {{NULL, NULL}, stream_begin, stream_size, port_destroy_memory_stream}, NULL
};
const PortStreamVTable PORT_STREAM_8028EBB8_VTABLE = {
  {NULL, NULL}, stream_begin, OutputStreamGetSize, OutputStreamDestroy
};

static Stream8028E1BC *stream_destroy(Stream8028E1BC *STREAM, s16 FLAGS) {
  if (STREAM != NULL) {
    STREAM->VT = STREAM_BASE_VTABLE;
    if (STREAM->OWNED) {
      ArenaFree(STREAM->BEGIN);
      STREAM->BEGIN = NULL;
      STREAM->OWNED = 0;
    }
    if (FLAGS > 0) {
      __dl__FPv(STREAM);
    }
  }
  return STREAM;
}

Stream8028E1BC *port_destroy_memory_stream(Stream8028E1BC *STREAM, s16 FLAGS) {
  if (STREAM != NULL) {
    STREAM->VT = STREAM_MEMORY_VTABLE;
  }
  return stream_destroy(STREAM, FLAGS);
}

Stream8028E1BC *port_open_memory_stream(Stream8028E1BC *STREAM, void *BUFFER) {
  *STREAM = (Stream8028E1BC){BUFFER, BUFFER, 0, 0, STREAM_MEMORY_VTABLE};
  return STREAM;
}
