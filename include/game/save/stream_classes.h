#ifndef GAME_STREAM_CLASSES_H
#define GAME_STREAM_CLASSES_H

#ifdef __MWERKS__
// ArenaFree frees OWNED memory, the unit declares it
struct V8028EBB8;
extern "C" void StreamPutTag(V8028EBB8 *ARG0, char *ARG1);

struct V8028E1BC {
  void *BEGIN;
  void *CUR;
  s32 SIZE;
  u8 OWNED;
  virtual u8 *v0();
  virtual s32 v1();
  virtual ~V8028E1BC();
  V8028E1BC() {
    CUR = 0;
    BEGIN = 0;
    SIZE = 0;
    OWNED = 0;
  }
};

struct V8028EBB8 : V8028E1BC {
  virtual u8 *v0();
  virtual s32 v1();
  virtual ~V8028EBB8();
  virtual void v3();
  V8028EBB8(s32 LEN);
  V8028EBB8(void *P, s32 LENGTH) {
    OWNED = 0;
    BEGIN = P;
    CUR = P;
    SIZE = LENGTH;
  }
  V8028EBB8(void *P, s32 LENGTH, char *TAG) {
    OWNED = 0;
    BEGIN = P;
    CUR = P;
    SIZE = LENGTH;
    StreamPutTag(this, TAG);
  }
};
#else
#include "game/save/stream_record.h"

PORT_C_BEGIN
void StreamPutTag(Stream8028E1BC *STREAM, const char *TAG);
PORT_C_END

struct V8028E1BC : Stream8028E1BC {
  u8 *v0();
  s32 v1();
  ~V8028E1BC();
  V8028E1BC() {
    port_open_memory_stream(this, NULL);
  }
};

struct V8028EBB8 : V8028E1BC {
  V8028EBB8(s32 LENGTH);
  V8028EBB8(void *BUFFER, s32 LENGTH) {
    port_open_memory_stream(this, BUFFER);
    VT = STREAM_8028EBB8_VTABLE;
    SIZE = LENGTH;
  }
  V8028EBB8(void *BUFFER, s32 LENGTH, char *TAG) {
    port_open_memory_stream(this, BUFFER);
    VT = STREAM_8028EBB8_VTABLE;
    SIZE = LENGTH;
    StreamPutTag(this, TAG);
  }
};
#endif

#endif
