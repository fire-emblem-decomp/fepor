#ifndef GAME_STREAM_INLINES_H
#define GAME_STREAM_INLINES_H

#ifdef __MWERKS__
inline V8028E1BC::~V8028E1BC() {
  if (OWNED) {
    ArenaFree((u8 *)BEGIN);
    BEGIN = 0;
    OWNED = 0;
  }
}
inline V8028EBB8::~V8028EBB8() {}
#else
inline V8028E1BC::~V8028E1BC() {
  port_destroy_memory_stream(this, -1);
}
#endif

#endif
