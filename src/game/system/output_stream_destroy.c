#include "m2c/m2c_prelude.h"
#include "game/save/stream_record.h"
#include "game/game_new.h"
#include "game/proto/arena.h"

#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);
#endif

// the destructor of the stream that is written to, with that of the stream it is made from inside
Stream8028E1BC *OutputStreamDestroy(Stream8028E1BC *STREAM, s16 FLAGS) {
  if (STREAM != NULL) {
    STREAM->VT = STREAM_8028EBB8_VTABLE;
    if (STREAM != NULL) {
      STREAM->VT = STREAM_BASE_VTABLE;
      if (STREAM->OWNED != 0) {
        ArenaFree(STREAM->BEGIN);
        STREAM->BEGIN = NULL;
        STREAM->OWNED = 0;
      }
    }
    if (FLAGS > 0) {
      __dl__FPv(STREAM);
    }
  }
  return STREAM;
}
