#include "m2c/m2c_prelude.h"
#include "game/save/stream_record.h"
#include "game/game_new.h"
#include "game/proto/arena.h"

#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);
#endif

// the destructor of a stream. it frees its memory when that belongs to it
Stream8028E1BC *StreamDestroy(Stream8028E1BC *STREAM, s16 FLAGS) {
  if (STREAM != NULL) {
    STREAM->VT = STREAM_BASE_VTABLE;
    if (STREAM->OWNED != 0) {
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
