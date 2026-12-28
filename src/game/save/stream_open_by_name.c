#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"
#include "game/proto/ident_base.h"
#include "game/save/stream_record.h"

// opens a stream on data that is in memory already, by its name
Stream8028E1BC *StreamOpenByName(Stream8028E1BC *STREAM, const char *NAME, s32 UNUSED) {
#ifdef __MWERKS__
  STREAM->VT = STREAM_BASE_VTABLE;
  STREAM->CUR = 0;
  STREAM->BEGIN = 0;
  STREAM->SIZE = 0;
  STREAM->OWNED = 0;
  STREAM->VT = STREAM_MEMORY_VTABLE;
  STREAM->BEGIN = STREAM->CUR = IdentFind2(NAME);
  STREAM->OWNED = 0;
  return STREAM;
#else
  return port_open_memory_stream(STREAM, IdentFind2(NAME));
#endif
}
