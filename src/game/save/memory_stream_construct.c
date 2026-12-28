#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/proto/arena.h"
#ifdef __MWERKS__
#pragma cplusplus on
#pragma force_active off
#include "game/save/stream_classes.h"
#include "game/save/stream_inlines.h"

// a stream over a text or a block in memory that belongs to someone else
struct V8028E1D0 : V8028E1BC {
  virtual ~V8028E1D0();
  V8028E1D0(const char *DATA);
};

#pragma push
#pragma force_active on
V8028E1D0::V8028E1D0(const char *DATA) {
  CUR = (void *)DATA;
  BEGIN = (void *)DATA;
  OWNED = 0;
}
#pragma pop
#else
#include "game/save/stream_record.h"

PORT_C_ENTRY Stream8028E1BC *__ct__9V8028E1D0FPCc(Stream8028E1BC *STREAM, const char *DATA) {
  return port_open_memory_stream(STREAM, (void *)DATA);
}
#endif
